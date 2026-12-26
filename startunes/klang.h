#pragma once
// Klangfilter und feine Lautstaerke. Ohne Arduino-Teile, damit es sich am Rechner pruefen laesst.
// Es wird nur abgesenkt, nie angehoben: MAX_GAIN bleibt damit die Obergrenze.
#include <math.h>
#include <stdint.h>

struct Biquad {                                        // Formeln: RBJ Audio EQ Cookbook
  float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0, z1 = 0, z2 = 0;
  void set(double nb0, double nb1, double nb2, double na0, double na1, double na2) {
    b0 = nb0 / na0; b1 = nb1 / na0; b2 = nb2 / na0; a1 = na1 / na0; a2 = na2 / na0;
  }
  void highpass(double fs, double f, double q) {
    double w = 2 * M_PI * f / fs, c = cos(w), al = sin(w) / (2 * q);
    set((1 + c) / 2, -(1 + c), (1 + c) / 2, 1 + al, -2 * c, 1 - al);
  }
  void peak(double fs, double f, double q, double db) {
    double A = pow(10, db / 40), w = 2 * M_PI * f / fs, c = cos(w), al = sin(w) / (2 * q);
    set(1 + al * A, -2 * c, 1 - al * A, 1 + al / A, -2 * c, 1 - al / A);
  }
  void highshelf(double fs, double f, double db) {
    double A = pow(10, db / 40), w = 2 * M_PI * f / fs, c = cos(w), al = sin(w) / 2 * sqrt(2.0), s = 2 * sqrt(A) * al;
    set(A * ((A + 1) + (A - 1) * c + s), -2 * A * ((A - 1) + (A + 1) * c), A * ((A + 1) + (A - 1) * c - s),
        (A + 1) - (A - 1) * c + s, 2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - s);
  }
  void reset() { z1 = z2 = 0; }
  float run(float x) { float y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; }
};

struct Klang {
  Biquad hp, mid, top;
  float target = 0, gain = 0;
  void setup(int fs) {
    hp.highpass(fs, EQ_BASS_HZ, 0.707);
    mid.peak(fs, EQ_MID_HZ, 0.8, EQ_MID_DB);
    double f = EQ_TOP_HZ < fs * 0.4 ? EQ_TOP_HZ : fs * 0.4;   // auch bei niedriger Abtastrate stabil
    top.highshelf(fs, f, EQ_TOP_DB);
    reset();
  }
  void reset() { hp.reset(); mid.reset(); top.reset(); }
  int32_t run(int l, int r) {                          // Ergebnis mit 32 Bit, damit leise Stufen sauber bleiben
    gain += (target - gain) * 0.002f;                  // weicher Uebergang, kein Knacken beim Verstellen
    float y = top.run(mid.run(hp.run((l + r) * 0.5f))) * gain;
    if (target == 0 && gain < 1e-5f) return 0;         // Stufe 0 ist wirklich still
    if (y > 32767) y = 32767; else if (y < -32767) y = -32767;
    return (int32_t)(y * 65536.0f);
  }
};
