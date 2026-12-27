#pragma once
#if __has_include("config_local.h")
#include "config_local.h"          // eigene Einstellungen, werden nicht veroeffentlicht
#endif
// ---- Pins (CYD mit ST7789, ESP32-2432S028 mit USB-C) ----
#define PIN_BL      21
#define PIN_BUTTONS 35          // Widerstandsleiter
#define PIN_T_CLK   25          // Touch-Controller XPT2046
#define PIN_T_DIN   32
#define PIN_T_CS    33
#define PIN_T_IRQ   36          // LOW = beruehrt
#define PIN_SDA     27
#define PIN_SCL     22
#define PIN_SD_CS   5
#define PIN_I2S_BCLK 4          // MAX98357A an den Pads der RGB-LED
#define PIN_I2S_LRC  16
#define PIN_I2S_DIN  17

// ---- Testphase 1: kein Schlaf, lauter. Nur in config_local.h einschalten, nie fuer die Kinderbox! ----
#ifndef TESTPHASE
#define TESTPHASE   0
#endif

// ---- Lautstaerke: MAX_GAIN ist die harte Obergrenze (1.0 = Vollaussteuerung) ----
#define VOL_STEPS   10
#define VOL_DEFAULT 3
#if TESTPHASE
#define MAX_GAIN    0.80f       // nur zum Testen und NUR mit 10 Ohm in der Lautsprecherleitung (ohne: 0.40)
#else
#define MAX_GAIN    0.25f       // Kinderbox: Startwert, mit Messung festlegen (Ziel hoechstens 75 dB(A) in 25 cm)
#endif

// ---- Sprache beim ersten Start, danach gilt die Einstellung auf der Webseite ----
#ifndef LANG_ENGLISH
#define LANG_ENGLISH 1          // 0 = Deutsch
#endif

// ---- Klang: nur Absenkungen, nach Gehoer im geschlossenen Gehaeuse abstimmen ----
#define EQ_BASS_HZ  150.0       // darunter schafft der kleine Lautsprecher nichts, es verzerrt nur
#define EQ_MID_HZ   3000.0      // blecherner Bereich
#define EQ_MID_DB   -4.0
#define EQ_TOP_HZ   7000.0      // Zischen und Rauschen
#define EQ_TOP_DB   -3.0

// ---- Zeiten in ms ----
#define DISPLAY_OFF_MS  60000UL // nach dem Einschalten oder Antippen
#define SLEEP_MS        600000UL
#define SLEEP_POLL_MS   500UL
#define LONG_PRESS_MS   700UL
#define BL_LEVEL        160     // 0..255
enum Btn { NONE, UP, DOWN, UNKNOWN };   // hier, weil Arduino Prototypen vor die .ino setzt
