#pragma once
#include <WiFi.h>
#include <HTTPClient.h>
#include <AudioFileSource.h>

// ---- Senderliste: hier aendern. Nur MP3 bis 128 kbit/s ueber http:// (ohne s). ----
// Die Kennung (id) wird auf dem Chip-Eintrag gespeichert, also spaeter nicht mehr aendern.
struct Station { const char *id, *name, *url; };
const Station STATIONS[] = {
  {"egofm",          "egoFM",           "http://cast.egofm.de/egofm.mp3"},
  {"antenne-bayern", "Antenne Bayern",  "http://stream.antenne.de/antenne/stream/mp3"},
  {"rock-antenne",   "Rock Antenne",    "http://stream.rockantenne.de/rockantenne/stream/mp3"},
  {"bayern2",        "Bayern 2",        "http://dispatcher.rndfnk.com/br/br2/live/mp3/mid"},
  {"bayern3",        "Bayern 3",        "http://dispatcher.rndfnk.com/br/br3/live/mp3/mid"},
  {"hr3",            "hr3",             "http://dispatcher.rndfnk.com/hr/hr3/live/mp3/high"},
  {"dlf",            "Deutschlandfunk", "http://st01.sslstream.dlf.de/dlf/01/128/mp3/stream.mp3"},
};
const int STATION_COUNT = sizeof STATIONS / sizeof *STATIONS;
#define RADIO_PREFIX "radio:"                          // Doppelpunkt ist in Ordnernamen verboten, also eindeutig

int stationFor(const String &target) {                 // "radio:hr3" -> Nummer, sonst -1
  if (!target.startsWith(RADIO_PREFIX)) return -1;
  String id = target.substring(strlen(RADIO_PREFIX));
  for (int i = 0; i < STATION_COUNT; i++) if (id == STATIONS[i].id) return i;
  return -1;
}

// Vorrat zwischen Internet und MP3-Teil. Zugriff nur mit audioLock.
struct Ring {
  uint8_t *b = nullptr; size_t size = 0, head = 0, fill = 0;
  bool alloc() {                                       // nur waehrend Radio laeuft belegt
    clear();
    const size_t s = 32768;                            // 2 s. Mehr nimmt MP3-Teil und WLAN den Speicher weg (64 KB: Box haengt)
    if (ESP.getFreeHeap() > s + 90000 && (b = (uint8_t *)malloc(s))) size = s;
    return b;
  }
  void release() { free(b); b = nullptr; size = head = fill = 0; }
  void clear() { head = fill = 0; }
  size_t room() const { return size - fill; }
  void put(const uint8_t *d, size_t n) {               // Platz vorher mit room() pruefen
    size_t at = (head + fill) % size, a = min(n, size - at);
    memcpy(b + at, d, a); memcpy(b, d + a, n - a); fill += n;
  }
  size_t get(uint8_t *d, size_t n) {
    n = min(n, fill); if (!n) return 0;
    size_t a = min(n, size - head);
    memcpy(d, b + head, a); memcpy(d + a, b, n - a); head = (head + n) % size; fill -= n;
    return n;
  }
} ring;

class RadioSource : public AudioFileSource {
  uint32_t pos = 0;
public:
  uint32_t read(void *d, uint32_t n) override { n = ring.get((uint8_t *)d, n); pos += n; return n; }
  bool isOpen() override { return true; }
  bool close() override { return true; }
  uint32_t getPos() override { return pos; }
};

enum RadioState { R_CONNECT, R_PLAY, R_NOWIFI, R_FAIL };
