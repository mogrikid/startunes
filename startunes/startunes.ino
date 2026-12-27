// StarTunes: Chip auflegen -> Ordner von SD spielen, Verwaltung unter http://startunes.local
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <SD.h>
#include <Update.h>
#include <esp_ota_ops.h>
#include <vector>
#include <algorithm>
#include <nvs.h>
#include <esp_sleep.h>
#include <driver/gpio.h>
#include <ArduinoJson.h>
#include "pn532.h"
#include <AudioFileSourceSD.h>
#include <AudioGeneratorMP3.h>
#include <LovyanGFX.hpp>
#include "config.h"
#include "ausgabe.h"
#include "radio.h"
#include "page.h"
#include "icon.h"

// Kennung im Programm: Updates ohne sie werden abgelehnt (fremde .bin-Dateien)
const char FW_MARK[] = "#STARTUNES-FW#";
const char FW_VERSION[] = __DATE__ " " __TIME__;
// Neues Programm gilt erst als gut, wenn WLAN und Webseite laufen, sonst startet beim naechsten Einschalten das alte
extern "C" bool verifyRollbackLater() { return true; }

// ===================== Zustand =====================
Preferences settings, chips, wifiCfg;
WebServer web(80);
DNSServer dns;
bool sdOk = false, nfcOk = false, portal = false, mdnsOn = false, uploading = false;
String chipNow, chipLast;             // aktuell aufgelegt / zuletzt gesehen
uint32_t chipLastMs = 0, lastActive = 0, lastVisible = 0, volChanged = 0;
int volume = VOL_DEFAULT;
bool volDirty = false, screenOn = true, redraw = true;
String errorText, apName, apPass;
bool english = LANG_ENGLISH;                           // Sprache von Display, Webseite und Meldungen
const char *tr(const char *de, const char *en) { return english ? en : de; }

// Chips, Tasten und Uploads halten die Box wach, das Display geht nur beim Einschalten und durch Antippen an
void activity() { lastActive = millis(); redraw = true; }
void wakeScreen() {
  lastActive = lastVisible = millis();
  if (!screenOn) { screenOn = true; ledcWrite(0, BL_LEVEL); }
  redraw = true;
}

// ===================== Audio (eigener Task) =====================
SemaphoreHandle_t audioLock;
struct Lock { Lock() { xSemaphoreTakeRecursive(audioLock, portMAX_DELAY); } ~Lock() { xSemaphoreGiveRecursive(audioLock); } };
Ausgabe *out;
AudioGeneratorMP3 *mp3 = nullptr;
AudioFileSource *src = nullptr;
std::vector<String> tracks;
String curFolder, curChip;
int curTrack = 0;
volatile bool playing = false, paused = false, audioChanged = false;
volatile int radio = -1;                               // laufender Sender, -1 = Lieder von SD
volatile uint32_t radioGen = 0;                        // aendert sich bei jedem Start und Stopp
volatile RadioState radioState = R_CONNECT;
volatile uint32_t radioBytes = 0, radioConnects = 0, radioLowHeap = 0;   // zum Messen
volatile uint32_t radioDrops = 0;                      // wie oft der Vorrat leer war

bool isMp3(const String &n) { String l = n; l.toLowerCase(); return l.endsWith(".mp3") && !n.startsWith("."); }

bool naturalLess(const String &a, const String &b) {   // "2.mp3" vor "10.mp3"
  size_t i = 0, j = 0;
  while (i < a.length() && j < b.length()) {
    if (isDigit(a[i]) && isDigit(b[j])) {
      unsigned long x = 0, y = 0;
      while (i < a.length() && isDigit(a[i])) x = x * 10 + (a[i++] - '0');
      while (j < b.length() && isDigit(b[j])) y = y * 10 + (b[j++] - '0');
      if (x != y) return x < y;
    } else {
      int x = tolower((uint8_t)a[i++]), y = tolower((uint8_t)b[j++]);
      if (x != y) return x < y;
    }
  }
  return a.length() - i < b.length() - j;
}

std::vector<String> listDir(const String &path, bool dirs) {
  std::vector<String> v;
  File d = SD.open(path);
  if (!d || !d.isDirectory()) return v;
  while (File f = d.openNextFile()) {
    String n = f.name();
    if (f.isDirectory() == dirs && !n.startsWith(".") && (dirs || isMp3(n))) v.push_back(n);
  }
  std::sort(v.begin(), v.end(), naturalLess);
  return v;
}

void closeTrack() {
  Lock l;
  if (mp3) { if (mp3->isRunning()) mp3->stop(); delete mp3; mp3 = nullptr; }
  if (src) { delete src; src = nullptr; }
}

bool openTrack(int i) {
  Lock l;
  closeTrack();
  if (i < 0 || i >= (int)tracks.size()) return false;
  curTrack = i;
  src = new AudioFileSourceSD(("/audio/" + curFolder + "/" + tracks[i]).c_str());
  if (!src->isOpen()) { closeTrack(); return false; }
  uint8_t h[10];                                       // ID3-Block (Cover) ueberspringen
  uint32_t skip = 0;
  if (src->read(h, 10) == 10 && !memcmp(h, "ID3", 3))
    skip = 10 + ((uint32_t)(h[6] & 127) << 21 | (uint32_t)(h[7] & 127) << 14 | (h[8] & 127) << 7 | (h[9] & 127));
  src->seek(skip, SEEK_SET);
  mp3 = new AudioGeneratorMP3();
  if (!mp3->begin(src, out)) { closeTrack(); return false; }
  playing = true; paused = false; audioChanged = true;
  return true;
}

void stopPlayback() { Lock l; closeTrack(); if (radio >= 0) { radio = -1; radioGen++; ring.release(); } playing = paused = false; curChip = ""; curFolder = ""; tracks.clear(); audioChanged = true; }

bool startFolder(const String &folder, const String &chip) {
  Lock l;
  stopPlayback();
  auto t = listDir("/audio/" + folder, false);
  if (t.empty()) return false;
  tracks = t; curFolder = folder; curChip = chip;
  for (size_t i = 0; i < tracks.size(); i++) if (openTrack(i)) return true;
  stopPlayback();
  return false;
}

void setRadioState(RadioState s) { if (radioState != s) { radioState = s; audioChanged = true; } }

// Holt den Sender in den Vorrat. Eigener Task, damit Tasten, Chip und Webseite nie auf das Internet warten.
void radioTask(void *) {
  static uint8_t buf[1024];
  for (;;) {
    uint32_t gen; int st;
    { Lock l; gen = radioGen; st = radio; }
    if (st < 0) { vTaskDelay(50); continue; }
    uint32_t start = millis();
    auto alive = [&] { return radioGen == gen; };
    bool save = true;                                  // WLAN spart nur Strom, solange der Vorrat reicht
    auto saving = [&](bool on) { if (on != save && !uploading) { save = on; WiFi.setSleep(on); } };
    while (alive()) {
      if (WiFi.status() != WL_CONNECTED) { if (millis() - start > 10000) setRadioState(R_NOWIFI); vTaskDelay(200); continue; }
      WiFiClient client; HTTPClient http;
      http.useHTTP10(true); http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
      http.setConnectTimeout(5000); http.setTimeout(5000);
      int code = http.begin(client, STATIONS[st].url) ? http.GET() : 0;
      if (code == HTTP_CODE_OK) {
        radioConnects++;
        uint32_t last = millis();
        while (alive() && millis() - last < 8000) {
          size_t room, size; { Lock l; room = alive() ? ring.room() : 0; size = ring.size; }
          if (alive()) saving(room < size / 2 && (save || room < sizeof buf));   // erst wieder sparen, wenn er voll ist
          if (room < sizeof buf) { last = millis(); vTaskDelay(20); continue; }
          int n = client.available() ? client.read(buf, sizeof buf) : 0;
          if (ESP.getFreeHeap() < radioLowHeap) radioLowHeap = ESP.getFreeHeap();
          if (n > 0) { last = millis(); radioBytes += n; Lock l; if (alive()) ring.put(buf, n); }
          else if (!client.connected()) break;
          else vTaskDelay(10);
        }
        start = millis();
      }
      http.end();
      if (!alive()) break;
      Serial.printf("radio: %s code=%d\n", STATIONS[st].id, code);
      if (code != HTTP_CODE_OK) { bool empty; { Lock l; empty = ring.fill < 4096; } if (empty) setRadioState(R_FAIL); }
      for (int i = 0; i < 20 && alive(); i++) vTaskDelay(100);
    }
    saving(true);
  }
}

bool startRadio(int st, const String &chip) {
  static bool task = false;
  Lock l;
  stopPlayback();
  if (!ring.alloc()) return false;
  if (!task) task = xTaskCreatePinnedToCore(radioTask, "radio", 6144, nullptr, 2, nullptr, 0) == pdPASS;
  if (!task) { ring.release(); return false; }
  curFolder = STATIONS[st].name; curChip = chip; curTrack = 0;
  radioBytes = radioConnects = radioDrops = 0; radioLowHeap = ESP.getFreeHeap();
  radioState = R_CONNECT; radio = st; radioGen++; playing = true; paused = false; audioChanged = true;
  return true;
}

void radioLoop() {                                     // im Audio-Task, mit audioLock
  const size_t LOW_FILL = 4096;                        // darunter bekaeme der MP3-Teil halbe Stuecke
  if (radioState != R_PLAY) {
    if (ring.fill < ring.size * 3 / 4) return;         // erst etwa 1,5 s sammeln
    setRadioState(R_PLAY);
  }
  if (ring.fill < LOW_FILL) { radioDrops++; setRadioState(R_CONNECT); return; }
  if (!mp3) {
    src = new RadioSource(); mp3 = new AudioGeneratorMP3();
    if (!mp3->begin(src, out)) { stopPlayback(); errorText = tr("Zu wenig Speicher, bitte neu starten", "Not enough memory, please restart"); return; }
  }
  if (!mp3->loop()) closeTrack();
}

void skipTrack(int dir) {                              // im Kreis, wie beim Original
  Lock l;
  if (!playing || paused || tracks.empty()) return;
  int n = tracks.size();
  for (int k = 1; k <= n; k++) if (openTrack(((curTrack + dir * k) % n + n) % n)) return;
  stopPlayback();
}

void audioTask(void *) {
  for (;;) {
    {
      Lock l;
      if (radio >= 0) radioLoop();
      else if (playing && !paused && mp3 && !mp3->loop()) {
        int next = curTrack + 1;
        while (next < (int)tracks.size() && !openTrack(next)) next++;
        if (next >= (int)tracks.size()) stopPlayback();
      }
    }
    vTaskDelay(1);
  }
}

void setVolume(int v) {
  volume = constrain(v, 0, VOL_STEPS);
  float x = (float)volume / VOL_STEPS;
  { Lock l; out->SetGain(x * x * MAX_GAIN); }
  volDirty = true; volChanged = millis();
}

// ===================== Chips =====================
Pn532 nfc(PIN_SDA, PIN_SCL);

String folderFor(const String &uid) { return chips.isKey(uid.c_str()) ? chips.getString(uid.c_str()) : String(); }

bool folderExists(const String &f) { return f.length() && SD.exists("/audio/" + f); }

void chipPlaced(const String &uid) {
  chipNow = chipLast = uid; chipLastMs = millis();
  activity(); errorText = "";
  if (uploading) return;
  String f = folderFor(uid);
  if (!f.length()) { errorText = tr("Neuer Chip: auf startunes.local zuordnen", "New chip: assign it on startunes.local"); return; }
  if (uid == curChip && playing) { paused = false; return; }
  if (f.startsWith(RADIO_PREFIX)) {
    int st = stationFor(f);
    if (st < 0) errorText = tr("Sender gibt es nicht mehr", "Station no longer available");
    else if (!startRadio(st, uid)) errorText = tr("Zu wenig Speicher, bitte neu starten", "Not enough memory, please restart");
    return;
  }
  if (!sdOk) { errorText = tr("SD-Karte fehlt", "SD card missing"); return; }
  if (!startFolder(f, uid)) errorText = String(tr("Kann nicht abspielen: ", "Cannot play: ")) + f;
}

void chipRemoved() { chipNow = ""; if (radio >= 0) stopPlayback(); else paused = true; activity(); }

void nfcInit() {
  nfcOk = nfc.begin(); redraw = true;
  Serial.printf("nfc=%d\n", nfcOk);
}

bool simulated = false;                                // Testhilfe ueber die serielle Konsole

void pollNfc() {
  static uint32_t last = 0, retry = 0; static int miss = 0;
  if (simulated || millis() - last < 150) return;
  last = millis();
  if (!nfcOk) { if (millis() - retry > 5000) { retry = millis(); nfcInit(); } return; }
  uint8_t u[7], n = 0; static int fail = 0;
  int got = nfc.readUid(u, &n);
  if (got < 0) { if (++fail >= 3) { fail = 0; nfcOk = false; redraw = true; Serial.println("nfc=0"); } }
  else fail = 0;
  if (got > 0) {
    char b[15] = ""; for (int i = 0; i < n; i++) sprintf(b + 2 * i, "%02X", u[i]);
    miss = 0;
    if (chipNow != b) { if (chipNow.length()) chipRemoved(); chipPlaced(b); Serial.printf("chip=%s\n", b); }
  } else if (chipNow.length() && ++miss >= 3) { miss = 0; chipRemoved(); Serial.println("chip weg"); }
}

// ===================== Taster =====================

Btn readBtn() {
  int v = 0; for (int i = 0; i < 4; i++) v += analogRead(PIN_BUTTONS); v /= 4;
  if (v > 3200) return NONE;
  if (v > 1200 && v < 2700) return UP;
  if (v < 400) return DOWN;
  return UNKNOWN;
}

void pollButtons() {
  static bool armed = false, fired = false; static Btn stable = NONE, cand = NONE;
  static uint32_t t = 0, down = 0;
  Btn b = readBtn();
  if (b == UNKNOWN) return;
  if (b != cand) { cand = b; t = millis(); return; }
  if (millis() - t < 30) return;
  if (!armed) { if (b == NONE && millis() - t > 200) armed = true; return; }   // ohne Taster liegt der Pin auf 0
  if (b != stable) {
    if (stable == NONE) { down = millis(); fired = false; activity(); }
    else if (!fired) { setVolume(volume + (stable == UP ? 1 : -1)); activity(); }
    stable = b;
  } else if (b != NONE && !fired && millis() - down > LONG_PRESS_MS) { fired = true; skipTrack(b == UP ? 1 : -1); activity(); }
}

// ===================== Antippen (XPT2046, nur die Leitung "beruehrt") =====================
uint32_t taps = 0;

void touchInit() {                                     // ein Befehl mit PD=00 schaltet die Leitung frei
  pinMode(PIN_T_IRQ, INPUT); pinMode(PIN_T_CS, OUTPUT); pinMode(PIN_T_CLK, OUTPUT); pinMode(PIN_T_DIN, OUTPUT);
  digitalWrite(PIN_T_CLK, LOW); digitalWrite(PIN_T_CS, LOW);
  for (int i = 0; i < 24; i++) {
    digitalWrite(PIN_T_DIN, i < 8 && (0xD0 >> (7 - i) & 1)); delayMicroseconds(1);
    digitalWrite(PIN_T_CLK, HIGH); delayMicroseconds(1); digitalWrite(PIN_T_CLK, LOW);
  }
  digitalWrite(PIN_T_CS, HIGH);
}

bool touched() {                                       // IO36 kann kurz zucken, wenn WLAN oder ADC anlaufen
  for (int i = 0; i < 10; i++) { if (digitalRead(PIN_T_IRQ)) return false; delayMicroseconds(500); }
  return true;
}

void pollTouch() {
  static bool was = true;                              // dauerhaft "beruehrt" beim Start zaehlt nicht
  bool t = touched();
  if (t && !was) { taps++; Serial.println("tap"); wakeScreen(); }
  was = t;
}

// ===================== Display =====================
class Lcd : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 panel; lgfx::Bus_SPI bus;
public:
  Lcd() {
    auto b = bus.config();
    b.spi_host = HSPI_HOST; b.freq_write = 40000000; b.freq_read = 16000000; b.dma_channel = SPI_DMA_CH_AUTO;
    b.pin_sclk = 14; b.pin_mosi = 13; b.pin_miso = 12; b.pin_dc = 2;
    bus.config(b); panel.setBus(&bus);
    auto p = panel.config();
    p.pin_cs = 15; p.pin_rst = -1; p.panel_width = 240; p.panel_height = 320; p.bus_shared = false;
    panel.config(p); setPanel(&panel);
  }
} lcd;

String ascii(String s) {                               // Displayschrift kennt keine Umlaute
  const char *m[][2] = {{"ä","ae"},{"ö","oe"},{"ü","ue"},{"Ä","Ae"},{"Ö","Oe"},{"Ü","Ue"},{"ß","ss"},{"é","e"},{"è","e"}};
  for (auto &r : m) s.replace(r[0], r[1]);
  return s;
}

void textFit(const String &t, int x, int y, int w) {
  String s = ascii(t);
  if (lcd.textWidth(s) > w) { while (s.length() && lcd.textWidth(s + "...") > w) s.remove(s.length() - 1); s += "..."; }
  lcd.drawString(s, x, y);
}

void draw() {
  redraw = false;
  lcd.startWrite();
  lcd.fillScreen(TFT_BLACK);
  lcd.setFont(&fonts::FreeSans9pt7b); lcd.setTextColor(TFT_LIGHTGREY);
  lcd.drawString(portal ? tr("WLAN einrichten", "Set up Wi-Fi") : WiFi.status() == WL_CONNECTED ? "startunes.local" : tr("kein WLAN", "no Wi-Fi"), 10, 8);
  if (portal) {
    lcd.setTextColor(TFT_WHITE);
    lcd.drawString(tr("1. Mit diesem WLAN verbinden:", "1. Join this Wi-Fi:"), 10, 50);
    lcd.setFont(&fonts::FreeSansBold12pt7b);
    lcd.drawString(apName, 10, 78); lcd.drawString(String(tr("Passwort: ", "Password: ")) + apPass, 10, 108);
    lcd.setFont(&fonts::FreeSans9pt7b);
    lcd.drawString(tr("2. Heim-WLAN auf der Seite", "2. Choose your home Wi-Fi"), 10, 148); lcd.drawString(tr("   auswaehlen und speichern", "   on the page and save"), 10, 170);
  } else {
    String title = tr("Chip auflegen", "Put a chip on top"), sub;
    { Lock l; if (radio >= 0) {
      title = curFolder;
      sub = radioState == R_PLAY ? "Radio" : radioState == R_NOWIFI ? tr("Kein WLAN", "No Wi-Fi") : radioState == R_FAIL ? tr("Sender nicht erreichbar", "Station not reachable") : tr("Verbinde ...", "Connecting ...");
    } else if (playing) { title = curFolder; sub = String(paused ? "Pause  " : "") + String(curTrack + 1) + "/" + String(tracks.size()) + "  " + tracks[curTrack]; } }
    lcd.setTextColor(TFT_WHITE); lcd.setFont(&fonts::FreeSansBold18pt7b); textFit(title, 10, 60, 300);
    lcd.setFont(&fonts::FreeSans9pt7b); lcd.setTextColor(TFT_LIGHTGREY); textFit(sub, 10, 110, 300);
    lcd.drawString(tr("Lautstaerke", "Volume"), 10, 150);
    for (int i = 0; i < VOL_STEPS; i++) lcd.fillRect(120 + i * 19, 148, 15, 18, i < volume ? TFT_GREEN : 0x3186);
  }
  String e = !sdOk ? tr("SD-Karte fehlt", "SD card missing") : errorText.length() ? errorText : !nfcOk && !portal ? tr("NFC-Leser nicht gefunden", "NFC reader not found") : "";
  lcd.setTextColor(TFT_ORANGE); textFit(e, 10, 210, 300);
  lcd.endWrite();
}

// ===================== WLAN =====================
void loadPassword() {                                  // fuer Einrichtungs-WLAN und Updates
  apPass = settings.getString("appass", "");
  if (apPass.length() != 8) { apPass = ""; for (int i = 0; i < 8; i++) apPass += (char)('0' + esp_random() % 10); settings.putString("appass", apPass); }
}

void startPortal() {
  portal = true;
  apName = "StarTunes-Setup";
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(apName.c_str(), apPass.c_str());
  dns.start(53, "*", WiFi.softAPIP());
}

void connectWifi() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA); WiFi.setHostname("startunes"); WiFi.setAutoReconnect(true);
  WiFi.begin(wifiCfg.getString("ssid").c_str(), wifiCfg.getString("pass").c_str());
}

void pollWifi() {
  static bool was = false;
  if (portal) { dns.processNextRequest(); return; }
  bool on = WiFi.status() == WL_CONNECTED;
  if (on != was) { was = on; redraw = true; Serial.printf("wifi=%d\n", on); }
  if (on && !mdnsOn) { mdnsOn = MDNS.begin("startunes"); if (mdnsOn) MDNS.addService("http", "tcp", 80); }
}

// ===================== Webserver =====================
bool validName(const String &n) {
  if (!n.length() || n.length() > 100 || n[0] == '.' || n[0] == ' ' || n.endsWith(".") || n.endsWith(" ")) return false;
  for (char c : n) if ((uint8_t)c < 32 || strchr("/\\:*?\"<>|", c)) return false;
  return true;
}
void reply(int code, const String &msg) { web.send(code, "text/plain; charset=utf-8", msg); }
void sendJson(JsonDocument &d) { String s; serializeJson(d, s); web.send(200, "application/json", s); }
// Eigener Header: fremde Webseiten koennen so keine Aktionen ausloesen
bool guard() { if (web.header("X-StarTunes") == "1") { lastActive = millis(); return true; } reply(403, tr("Nicht erlaubt", "Not allowed")); return false; }

void apiStatus() {
  JsonDocument d;
  d["sd"] = sdOk; d["nfc"] = nfcOk; d["chip"] = chipNow; d["last"] = chipLast;
  d["lastAge"] = chipLast.length() ? (millis() - chipLastMs) / 1000 : 0;
  d["lastFolder"] = folderFor(chipLast);
  d["version"] = FW_VERSION; d["lang"] = english ? "en" : "de";
  d["volume"] = volume; d["volumeMax"] = VOL_STEPS; d["heap"] = ESP.getFreeHeap();
  d["gaps"] = out->gaps; d["lowMs"] = out->lowMs; d["filter"] = out->filterCycles; d["rssi"] = WiFi.RSSI(); d["screen"] = screenOn; d["taps"] = taps; d["up"] = millis() / 1000;
  { Lock l; d["playing"] = playing; d["paused"] = paused; d["folder"] = curFolder; 
    if (radio >= 0) { const char *n[] = {"connect", "play", "nowifi", "fail"}; d["radio"] = n[radioState]; d["buffer"] = ring.fill * 100 / ring.size; }
    else if (playing) d["track"] = tracks[curTrack]; }
  d["drops"] = radioDrops; d["radioBytes"] = radioBytes; d["radioConnects"] = radioConnects; d["radioLowHeap"] = radioLowHeap; d["maxBlock"] = ESP.getMaxAllocHeap();
  sendJson(d);
}

void apiLibrary() {
  lastActive = millis();
  JsonDocument d; JsonArray a = d["folders"].to<JsonArray>();
  for (auto &f : listDir("/audio", true)) {
    JsonObject o = a.add<JsonObject>(); o["name"] = f; JsonArray t = o["tracks"].to<JsonArray>();
    for (auto &n : listDir("/audio/" + f, false)) t.add(n);
  }
  JsonArray r = d["radio"].to<JsonArray>();
  for (auto &s : STATIONS) { JsonObject o = r.add<JsonObject>(); o["id"] = s.id; o["name"] = s.name; }
  JsonObject c = d["chips"].to<JsonObject>();
  for (nvs_iterator_t it = nvs_entry_find("nvs", "chips", NVS_TYPE_STR); it; it = nvs_entry_next(it)) {
    nvs_entry_info_t i; nvs_entry_info(it, &i); c[String(i.key)] = chips.getString(i.key);
  }
  sendJson(d);
}

void apiVolume() {                                     // Stufe 0..VOL_STEPS, die Obergrenze bleibt MAX_GAIN
  if (!guard()) return;
  String v = web.arg("v");
  if (!v.length() || v.length() > 2 || !isDigit(v[0]) || !isDigit(v[v.length() - 1]) || v.toInt() > VOL_STEPS) return reply(400, tr("Ungültige Lautstärke", "Invalid volume"));
  if (v.toInt() != volume) { setVolume(v.toInt()); redraw = true; }
  reply(200, "ok");
}

void setLanguage(const String &l) {
  if (l != "de" && l != "en") return;
  if (english != (l == "en")) { english = l == "en"; errorText = ""; redraw = true; }
  if (settings.getString("lang", "") != l) settings.putString("lang", l);
}
void apiLang() {
  if (!guard()) return;
  String l = web.arg("l");
  if (l != "de" && l != "en") return reply(400, tr("Unbekannte Sprache", "Unknown language"));
  setLanguage(l); reply(200, "ok");
}

void apiAssign() {
  if (!guard()) return;
  String uid = web.arg("uid"), f = web.arg("folder");
  bool hex = uid.length() >= 8 && uid.length() <= 14;
  for (char c : uid) if (!isxdigit(c)) hex = false;
  if (!hex) return reply(400, tr("Ungültiger Chip", "Invalid chip"));
  if (!f.length()) { chips.remove(uid.c_str()); if (curChip == uid) stopPlayback(); return reply(200, "ok"); }
  if (f.startsWith(RADIO_PREFIX)) { if (stationFor(f) < 0) return reply(404, tr("Sender nicht gefunden", "Station not found")); }
  else if (!validName(f) || !folderExists(f)) return reply(404, tr("Ordner nicht gefunden", "Folder not found"));
  if (!chips.putString(uid.c_str(), f)) return reply(500, tr("Speichern fehlgeschlagen", "Saving failed"));
  if (curChip == uid) stopPlayback();
  errorText = ""; redraw = true;
  if (chipNow == uid) chipPlaced(uid);
  reply(200, "ok");
}

void apiDelete() {
  if (!guard()) return;
  String f = web.arg("folder"), n = web.arg("track");
  if (!validName(f) || (n.length() && !validName(n))) return reply(400, tr("Ungültiger Name", "Invalid name"));
  String dir = "/audio/" + f;
  if (radio < 0 && curFolder == f) stopPlayback();
  if (n.length()) return SD.remove(dir + "/" + n) ? reply(200, "ok") : reply(500, tr("Löschen fehlgeschlagen", "Deleting failed"));
  File d = SD.open(dir);
  if (!d) return reply(404, tr("Ordner nicht gefunden", "Folder not found"));
  std::vector<String> all;
  while (File e = d.openNextFile()) all.push_back(e.name());
  d.close();
  for (auto &e : all) SD.remove(dir + "/" + e);
  if (!SD.rmdir(dir)) return reply(500, tr("Löschen fehlgeschlagen", "Deleting failed"));
  std::vector<String> gone;
  for (nvs_iterator_t it = nvs_entry_find("nvs", "chips", NVS_TYPE_STR); it; it = nvs_entry_next(it)) {
    nvs_entry_info_t i; nvs_entry_info(it, &i); if (chips.getString(i.key) == f) gone.push_back(i.key);
  }
  for (auto &k : gone) chips.remove(k.c_str());
  reply(200, "ok");
}

// Upload: erst in .upload.tmp, nach vollstaendigem Empfang umbenennen
File up; String upFinal, upErr; const char *UP_TMP = "/audio/.upload.tmp";
void onUpload() {
  HTTPUpload &u = web.upload();
  if (u.status == UPLOAD_FILE_START) {
    upErr = ""; upFinal = "";
    String f = web.arg("folder"), n = web.arg("name");
    if (web.header("X-StarTunes") != "1") { upErr = tr("Nicht erlaubt", "Not allowed"); return; }
    if (!sdOk) { upErr = tr("SD-Karte fehlt", "SD card missing"); return; }
    if (!validName(f) || !validName(n) || !isMp3(n)) { upErr = tr("Ungültiger Name oder kein MP3", "Invalid name or not an MP3"); return; }
    stopPlayback(); uploading = true; WiFi.setSleep(false);   // volles WLAN-Tempo
    errorText = String(tr("Empfange ", "Receiving ")) + n; activity(); draw();
    SD.mkdir("/audio"); SD.mkdir("/audio/" + f);
    SD.remove(UP_TMP);
    up = SD.open(UP_TMP, FILE_WRITE);
    if (!up) { upErr = tr("SD-Karte nicht beschreibbar", "Cannot write to the SD card"); return; }
    upFinal = "/audio/" + f + "/" + n;
  } else if (u.status == UPLOAD_FILE_WRITE) {
    lastActive = millis();
    if (up && !upErr.length() && up.write(u.buf, u.currentSize) != u.currentSize) upErr = tr("SD-Karte voll oder defekt", "SD card is full or damaged");
  } else if (u.status == UPLOAD_FILE_END) {
    if (up) up.close();
    if (!upErr.length() && u.totalSize != (size_t)web.arg("size").toInt()) upErr = tr("Datei unvollständig", "File is incomplete");
    if (!upErr.length()) { SD.remove(upFinal); if (!SD.rename(UP_TMP, upFinal)) upErr = tr("Umbenennen fehlgeschlagen", "Renaming failed"); }
    if (upErr.length() && upFinal.length()) SD.remove(UP_TMP);
    uploading = false; WiFi.setSleep(true); errorText = ""; redraw = true;
  } else {
    if (up) up.close();
    SD.remove(UP_TMP); uploading = false; WiFi.setSleep(true); errorText = tr("Upload abgebrochen", "Upload cancelled"); redraw = true;
  }
}

// Update ueber WLAN: schreibt in den freien Programmplatz, das laufende Programm bleibt bis zum Schluss unberuehrt
String fwErr = "Keine Datei"; size_t fwMark = 0;
void fwEnd() { uploading = false; WiFi.setSleep(true); redraw = true; }
void onFirmware() {
  HTTPUpload &u = web.upload();
  if (u.status == UPLOAD_FILE_START) {
    fwErr = ""; fwMark = 0;
    if (web.header("X-StarTunes") != "1" || web.header("X-Pass") != apPass) { delay(1000); fwErr = tr("Passwort falsch", "Wrong password"); return; }
    stopPlayback(); uploading = true; WiFi.setSleep(false);
    errorText = tr("Update laeuft, nicht ausschalten", "Updating, do not switch off"); activity(); draw();
    if (!Update.begin(web.arg("size").toInt() > 0 ? web.arg("size").toInt() : 1)) { fwErr = tr("Datei passt nicht in den Speicher", "File does not fit into memory"); }
  } else if (u.status == UPLOAD_FILE_WRITE) {
    if (fwErr.length()) return;
    lastActive = millis();
    for (size_t i = 0; i < u.currentSize && fwMark < sizeof(FW_MARK) - 1; i++) fwMark = u.buf[i] == FW_MARK[fwMark] ? fwMark + 1 : u.buf[i] == FW_MARK[0];
    if (Update.write(u.buf, u.currentSize) != u.currentSize) fwErr = tr("Keine gültige Programmdatei", "Not a valid firmware file");
  } else if (u.status == UPLOAD_FILE_END) {
    if (!uploading) return;
    if (!fwErr.length() && fwMark < sizeof(FW_MARK) - 1) fwErr = tr("Das ist kein Programm für diese Box", "This firmware is not for this box");
    if (!fwErr.length() && (u.totalSize != (size_t)web.arg("size").toInt() || !Update.end())) fwErr = tr("Datei unvollständig oder beschädigt", "File is incomplete or damaged");
    if (fwErr.length()) Update.abort();
    errorText = fwErr.length() ? tr("Update abgelehnt", "Update rejected") : ""; fwEnd();
  } else { Update.abort(); fwErr = tr("Abgebrochen", "Cancelled"); errorText = tr("Update abgebrochen", "Update cancelled"); fwEnd(); }
}
void apiFirmware() {
  String e = fwErr; fwErr = tr("Keine Datei", "No file");
  if (e.length()) return reply(400, e);
  if (volDirty) settings.putUChar("vol", volume);
  reply(200, "ok"); delay(1000); ESP.restart();
}

void confirmFirmware() {                               // 15 s mit WLAN und Webserver gelaufen -> behalten
  static bool done = false; static uint32_t since = 0;
  if (done) return;
  if (WiFi.status() != WL_CONNECTED) { since = 0; return; }
  if (!since) since = millis();
  if (millis() - since > 15000) { done = true; esp_ota_mark_app_valid_cancel_rollback(); }
}

void apiNetworks() {
  JsonDocument d; JsonArray a = d.to<JsonArray>();
  int n = WiFi.scanNetworks();
  std::vector<String> seen;
  for (int i = 0; i < n; i++) { String s = WiFi.SSID(i); if (s.length() && std::find(seen.begin(), seen.end(), s) == seen.end()) { seen.push_back(s); a.add(s); } }
  WiFi.scanDelete(); sendJson(d);
}

void apiWifi() {
  if (!portal) return reply(403, tr("Nur im Einrichtungsmodus", "Only in setup mode"));
  if (!guard()) return;
  if (!web.arg("ssid").length()) return reply(400, tr("Kein WLAN gewählt", "No Wi-Fi chosen"));
  setLanguage(web.arg("lang"));
  wifiCfg.putString("ssid", web.arg("ssid")); wifiCfg.putString("pass", web.arg("pass"));
  reply(200, "ok"); delay(1000); ESP.restart();
}

#if TESTPHASE
void apiTestChip() {                                   // Testhilfe: Chip vortaeuschen, leer = abnehmen
  if (!guard()) return;
  String u = web.arg("uid");
  if (u.length()) { simulated = true; chipPlaced(u); } else { chipRemoved(); simulated = false; }
  reply(200, "ok");
}
#endif

void setupWeb() {
  const char *h[] = {"X-StarTunes", "X-Pass"}; web.collectHeaders(h, 2);
  web.on("/", HTTP_GET, [] { lastActive = millis(); web.send_P(200, "text/html; charset=utf-8", portal ? PAGE_WIFI : PAGE_MAIN); });
  for (const char *p : {"/favicon.png", "/favicon.ico"}) web.on(p, HTTP_GET, [] { web.sendHeader("Cache-Control", "max-age=604800"); web.send_P(200, "image/png", (PGM_P)ICON_PNG, sizeof ICON_PNG); });
  web.on("/api/status", HTTP_GET, apiStatus);
#if TESTPHASE
  web.on("/api/testchip", HTTP_POST, apiTestChip);
#endif
  web.on("/api/library", HTTP_GET, apiLibrary);
  web.on("/api/assign", HTTP_POST, apiAssign);
  web.on("/api/volume", HTTP_POST, apiVolume);
  web.on("/api/lang", HTTP_POST, apiLang);
  web.on("/api/delete", HTTP_POST, apiDelete);
  web.on("/api/upload", HTTP_POST, [] { upErr.length() ? reply(400, upErr) : reply(200, "ok"); }, onUpload);
  web.on("/api/firmware", HTTP_POST, apiFirmware, onFirmware);
  web.on("/api/networks", HTTP_GET, [] { portal ? apiNetworks() : reply(403, ""); });
  web.on("/api/wifi", HTTP_POST, apiWifi);
  web.onNotFound([] { if (portal) { web.sendHeader("Location", "http://192.168.4.1/"); web.send(302); } else reply(404, tr("Nicht gefunden", "Not found")); });
  web.begin();
}

// ===================== Schlaf =====================
void goToSleep(int testCycles = 0) {                   // testCycles: nur fuer die Testhilfe
  Serial.println("sleep"); Serial.flush();
  if (radio >= 0) stopPlayback();
  web.stop(); MDNS.end(); mdnsOn = false;
  WiFi.disconnect(true); WiFi.mode(WIFI_OFF);
  ledcWrite(0, 0); delay(10); ledcDetachPin(PIN_BL); pinMode(PIN_BL, OUTPUT); digitalWrite(PIN_BL, LOW); lcd.sleep();
  bool tap = false, tapArmed = !touched();
  if (tapArmed) { gpio_wakeup_enable((gpio_num_t)PIN_T_IRQ, GPIO_INTR_LOW_LEVEL); esp_sleep_enable_gpio_wakeup(); }
  bool armed = readBtn() == NONE;                      // ohne angeschlossene Taster nicht reagieren
  String before = chipNow; int miss = 0;
  if (nfcOk) nfc.powerDown();                          // Funkfeld nur kurz zum Nachsehen an
  esp_sleep_enable_timer_wakeup(SLEEP_POLL_MS * 1000ULL);
  for (;;) {
    esp_light_sleep_start();
    if (tapArmed && (tap = touched())) break;
    Btn b = readBtn();
    if (armed && (b == UP || b == DOWN)) break;
    if (testCycles && --testCycles == 0) break;
    if (nfcOk) {
      uint8_t u[7], n = 0;
      int got = nfc.wake() ? nfc.readUid(u, &n) : -1;
      if (got > 0) {
        char s[15] = ""; for (int i = 0; i < n; i++) sprintf(s + 2 * i, "%02X", u[i]);
        miss = 0; if (before != s) break;
      } else if (got == 0 && before.length() && ++miss >= 3) { before = ""; chipNow = ""; }
      nfc.powerDown();
    }
  }
  if (nfcOk && !nfc.wake()) nfcOk = false;             // pollNfc startet ihn dann neu
  Serial.println("wake");
  lcd.wakeup(); ledcAttachPin(PIN_BL, 0); screenOn = false; activity();
  gpio_wakeup_disable((gpio_num_t)PIN_T_IRQ); esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_ALL);
  if (tap) { taps++; wakeScreen(); }
  connectWifi(); web.begin();
}

// Testhilfe: "chip 04A1B2C3", "off", "sleep", "status"
void pollSerial() {
  if (!Serial.available()) return;
  String s = Serial.readStringUntil('\n'); s.trim();
  if (s.startsWith("chip ")) { simulated = true; chipPlaced(s.substring(5)); }
  else if (s == "off") { chipRemoved(); simulated = false; }
  else if (s == "vol+") setVolume(volume + 1);
  else if (s == "sleep") goToSleep(6);
  else if (s == "pass") Serial.println("pass=" + apPass);
  Lock l;
  Serial.printf("chip=%s play=%d pause=%d folder=%s track=%d/%d vol=%d sd=%d nfc=%d wifi=%d portal=%d heap=%u min=%u err=%s\n", chipNow.c_str(), playing, paused,
    curFolder.c_str(), curTrack + 1, (int)tracks.size(), volume, sdOk, nfcOk, WiFi.status() == WL_CONNECTED, portal, ESP.getFreeHeap(), ESP.getMinFreeHeap(), errorText.c_str());
}

// ===================== Start =====================
void setup() {
  Serial.begin(115200); Serial.setTimeout(50);
  Serial.printf("%s %s %s\n", FW_MARK, FW_VERSION, esp_ota_get_running_partition()->label);
#ifdef TEST_KAPUTT
  delay(500); abort();                                 // nur zum Testen des Rueckfalls
#endif
  settings.begin("settings"); chips.begin("chips"); wifiCfg.begin("wifi");
  english = settings.getString("lang", english ? "en" : "de") == "en";
  audioLock = xSemaphoreCreateRecursiveMutex();
  ledcSetup(0, 5000, 8); ledcAttachPin(PIN_BL, 0); ledcWrite(0, 0);
  touchInit(); lcd.init(); lcd.setRotation(1);
  SPI.begin(18, 19, 23, PIN_SD_CS);
  sdOk = SD.begin(PIN_SD_CS, SPI, 20000000);
  nfcInit();
  out = new Ausgabe();
  out->SetPinout(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DIN);
  setVolume(settings.getUChar("vol", VOL_DEFAULT)); volDirty = false;
  xTaskCreatePinnedToCore(audioTask, "audio", 8192, nullptr, 3, nullptr, 1);
  loadPassword();
  bool hold = true;                                    // "lauter" beim Einschalten halten -> WLAN neu einrichten
  for (int i = 0; i < 20 && hold; i++) { hold = readBtn() == UP; delay(100); }
  if (hold || !wifiCfg.isKey("ssid")) startPortal(); else connectWifi();
  setupWeb();
  wakeScreen(); draw(); ledcWrite(0, BL_LEVEL);
}

void loop() {
  web.handleClient();
  confirmFirmware(); pollWifi(); pollNfc(); pollButtons(); pollTouch(); pollSerial();
  uint32_t now = millis();
  static uint32_t sdTry = 0;
  if (!sdOk && now - sdTry > 5000) { sdTry = now; SD.end(); if ((sdOk = SD.begin(PIN_SD_CS, SPI, 20000000))) redraw = true; }
  if (volDirty && now - volChanged > 3000) { settings.putUChar("vol", volume); volDirty = false; }
  if (audioChanged) { audioChanged = false; redraw = true; }
  if (playing && !paused && (radio < 0 || radioState == R_PLAY)) lastActive = now;   // ohne Empfang darf die Box einschlafen
  if (screenOn && !portal && now - lastVisible > DISPLAY_OFF_MS) { screenOn = false; ledcWrite(0, 0); }
  if (redraw && screenOn) draw();
  if (!TESTPHASE && !portal && !uploading && now - lastActive > SLEEP_MS) goToSleep();
  delay(2);
}
