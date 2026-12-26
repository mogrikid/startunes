#pragma once
#include <AudioOutputI2S.h>
#include <driver/i2s.h>
#include "klang.h"

// I2S-Ausgabe mit Klangfilter. Ist der Puffer voll, schickt der MP3-Teil denselben Ton noch einmal:
// dann nur das Senden wiederholen, nicht noch einmal filtern.
class Ausgabe : public AudioOutputI2S {
  Klang k;
  int rate = 0;
  bool pending = false;
  int32_t frame[2] = {0, 0};
  uint32_t t0 = 0, sent = 0;                           // seit der Puffer zuletzt voll war
public:
  volatile uint32_t gaps = 0, lowMs = 999, filterCycles = 0;   // Aussetzer, kleinster Vorrat, Rechenzeit je Ton
  static const uint32_t FRAMES = 32 * 128;
  Ausgabe() : AudioOutputI2S(0, EXTERNAL_I2S, 32) {}
  bool SetGain(float f) override { k.target = f < 0 ? 0 : f > 1 ? 1 : f; return true; }
  bool SetRate(int hz) override {
    if (hz != rate && hz > 0) { rate = hz; k.setup(hz); }
    hertz = hz;
    return !i2sOn || i2s_set_clk((i2s_port_t)portNo, hz, I2S_BITS_PER_SAMPLE_32BIT, I2S_CHANNEL_STEREO) == ESP_OK;
  }
  bool begin() override { pending = false; k.reset(); t0 = 0; return AudioOutputI2S::begin(); }
  bool ConsumeSample(int16_t s[2]) override {
    if (!i2sOn) return false;
    if (!pending) {
      int16_t ms[2] = {s[0], s[1]};
      MakeSampleStereo16(ms);
      uint32_t c = ESP.getCycleCount();
      frame[0] = frame[1] = k.run(ms[LEFTCHANNEL], ms[RIGHTCHANNEL]);
      filterCycles = ESP.getCycleCount() - c;
      pending = true;
    }
    size_t n = 0;
    i2s_write((i2s_port_t)portNo, frame, sizeof frame, &n, 0);
    if (n) {
      pending = false;
      if (t0 && !(++sent & 31)) {
        int32_t left = (int32_t)FRAMES + (int32_t)sent - (int32_t)((uint64_t)(micros() - t0) * rate / 1000000);
        if (left < 0) { gaps++; t0 = 0; lowMs = 0; }
        else if (left * 1000 / rate < lowMs) lowMs = left * 1000 / rate;
      }
    } else { t0 = micros() | 1; sent = 0; }
    return n;
  }
};
