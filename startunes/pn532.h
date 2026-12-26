#pragma once
#include <Arduino.h>
// PN532 ueber Software-I2C. Der Leser haelt SCL laenger fest (Clock-Stretching), als die I2C-Hardware
// des ESP32 vertraegt. Mit Wire und der Adafruit-Bibliothek blockierte der Bus schon bei der ersten Chipsuche.
class Pn532 {
  int pinSda, pinScl; bool stuck = false;
  void sda(bool v) { digitalWrite(pinSda, v); delayMicroseconds(5); }
  void scl(bool v) {
    digitalWrite(pinScl, v);
    if (v && !stuck) { uint32_t t = micros(); while (!digitalRead(pinScl)) if (micros() - t > 200000) { stuck = true; break; } }
    delayMicroseconds(5);
  }
  void start() { sda(1); scl(1); sda(0); scl(0); }
  void stop() { sda(0); scl(1); sda(1); }
  bool put(uint8_t b) { for (int i = 7; i >= 0; i--) { sda(b >> i & 1); scl(1); scl(0); } sda(1); scl(1); bool ack = !digitalRead(pinSda); scl(0); return ack; }
  uint8_t get(bool ack) { uint8_t b = 0; sda(1); for (int i = 0; i < 8; i++) { scl(1); b = b << 1 | digitalRead(pinSda); scl(0); } sda(!ack); scl(1); scl(0); sda(1); return b; }
  bool read(uint8_t *r, int n) { start(); bool ok = put(0x49); if (ok) for (int i = 0; i < n; i++) r[i] = get(i < n - 1); stop(); return ok && !stuck; }
  bool waitReady(uint32_t ms) { uint32_t t = millis(); uint8_t q = 0; do { delay(3); if (read(&q, 1) && (q & 1)) return true; } while (!stuck && millis() - t < ms); return false; }

  // Antwort ab r[0] = Antwortcode (Befehl + 1); false bei Fehler
  bool cmd(const uint8_t *c, int len, uint8_t *r, int n, uint32_t ms) {
    uint8_t b[32], s = 0xD4, l = len + 1; stuck = false;
    const uint8_t head[] = {0, 0, 0xFF, l, (uint8_t)(~l + 1), 0xD4};
    start(); bool ok = put(0x48);
    if (ok) { for (uint8_t x : head) ok &= put(x); for (int i = 0; i < len; i++) { ok &= put(c[i]); s += c[i]; } ok &= put(~s + 1); ok &= put(0); }
    stop();
    if (!ok || stuck || n + 8 > (int)sizeof b) return false;
    if (!waitReady(50) || !read(b, 7) || b[4] != 0 || b[5] != 0xFF) return false;             // ACK
    if (!waitReady(ms) || !read(b, n + 7)) return false;                                      // b[0] = Bereit-Byte
    if (b[1] || b[2] || b[3] != 0xFF || b[6] != 0xD5 || b[7] != (uint8_t)(c[0] + 1)) return false;
    memcpy(r, b + 7, n); return true;
  }

public:
  Pn532(int sdaPin, int sclPin) : pinSda(sdaPin), pinScl(sclPin) {}
  bool begin() {
    digitalWrite(pinSda, 1); digitalWrite(pinScl, 1);
    pinMode(pinSda, INPUT_PULLUP | OUTPUT_OPEN_DRAIN); pinMode(pinScl, INPUT_PULLUP | OUTPUT_OPEN_DRAIN);
    stuck = false;
    for (int i = 0; i < 9 && !stuck; i++) { scl(0); scl(1); }                                 // nach Reset mitten in einer Uebertragung
    if (stuck) return false;
    stop();
    uint8_t r[8];
    const uint8_t fw[] = {0x02}, sam[] = {0x14, 1, 0x14, 1}, rf[] = {0x32, 5, 0xFF, 1, 3};
    if (!cmd(fw, 1, r, 5, 100) && !cmd(fw, 1, r, 5, 100)) return false;                       // der erste Befehl weckt ihn nur
    return r[1] == 0x32 && cmd(sam, 4, r, 1, 100) && cmd(rf, 5, r, 1, 100);
  }
  // 1 = Chip gelesen, 0 = kein Chip, -1 = Leser antwortet nicht
  int readUid(uint8_t *uid, uint8_t *len) {
    const uint8_t c[] = {0x4A, 1, 0}; uint8_t r[14];
    if (!cmd(c, 3, r, 14, 300)) return -1;
    if (r[1] != 1) return 0;
    *len = r[6]; if (!*len || *len > 7) return 0;
    memcpy(uid, r + 7, *len); return 1;
  }
  // Sparmodus: Funkfeld aus, die naechste I2C-Anfrage weckt ihn
  bool powerDown() { const uint8_t c[] = {0x16, 0x80}; uint8_t r[2]; return cmd(c, 2, r, 2, 100) && !(r[1] & 0x3F); }
  bool wake() {
    const uint8_t sam[] = {0x14, 1, 0x14, 1}; uint8_t r[1];
    stuck = false; start(); put(0x48); stop(); delay(2);
    return cmd(sam, 4, r, 1, 100) || begin();
  }
};
