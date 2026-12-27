# ⭐ StarTunes

![StarTunes, rendering of the finished box](docs/img/cover.png)

**Put a figure on the star, and the music starts. Take it off, and it pauses.** That is all a small child has to know.

StarTunes is a home-made music box for little ears: a friendly 13 cm cube with two big buttons for eyes and a loudspeaker smile. No cloud, no account, no subscription. Your songs and stories live on an SD card inside the box, and you fill it from any browser in your own Wi-Fi.

It began as a weekend idea, a cheap ESP32 display board and a drawer full of parts. Now it is yours to build, change and paint in your child's favorite color. Have fun! 🎶

*[Kurzfassung auf Deutsch](README.de.md)*

## What it does

- **Figures start folders.** Each NFC sticker plays one folder, track by track. The same figure continues where it paused.
- **Or a radio station.** Pick one of seven German stations on the web page for a figure. It plays live over Wi-Fi for as long as the figure is on the star.
- **Two buttons.** Short press: quieter or louder. Long press: previous or next track.
- **Web page at `http://startunes.local`.** Drag in MP3s or whole folders, assign them to a figure, set the volume, install updates. The page and the display speak English or German; you choose the language in the settings.
- **Dark by default.** The display turns off after one minute. Only a tap on it turns it on again, for one more minute.
- **Volume limit** in software, plus a resistor that works even if the software fails.
- **Switch off at any time.** Playback never writes to the SD card, and uploads go to a temporary file first.
- **Updates over Wi-Fi**, with a fallback to the old version if the new one does not start properly.
- **Rechargeable** by USB-C.

![The StarTunes web page with sample data](docs/img/web-page.png)

*The web page, shown with sample data. It runs on the box itself and works on phones too.*

## ⚠️ Read this first

This is a **hobby prototype, not a certified toy**. Nobody has tested it against a toy safety standard. You build and use it at your own risk.

- **Magnets:** Two swallowed magnets can injure a child severely. Every magnet must be sealed inside printed plastic. Check the box and the figures for loose parts regularly.
- **Lithium battery:** Use only an undamaged cell with a protection circuit. Never crush, pierce or short it. Charge only while the box is off and you are nearby.
- **Hearing:** The default volume limit is a starting value, not a measured one. Measure in the closed box: we aim for at most 75 dB(A) at 25 cm.
- **Never connect USB at the display board while the battery side is powered.**
- Have someone qualified check the finished box before a child uses it.

**Tested so far:** NFC, playback, buttons, Wi-Fi upload and updates, running from a cell, starting to charge, and waking from short sleep by figure, button and tap.
**Not tested yet:** radio for hours or on weak Wi-Fi, the printed battery bay with its cover, a drop, a complete charge, running time, sleeping for hours, power use during sleep, and loudness.

## What is in here

| Folder | Content |
|---|---|
| [`startunes/`](startunes) | Firmware (Arduino, ESP32) |
| [`hardware/3mf/`](hardware/3mf) | Print files with settings |
| [`hardware/stl/`](hardware/stl), [`hardware/step/`](hardware/step) | The same parts as STL, and the whole box as STEP |
| [`hardware/source/`](hardware/source) | Editable CAD source |
| [`docs/build-guide.pdf`](docs/build-guide.pdf) | **Illustrated build guide** |
| [`docs/PARTS.md`](docs/PARTS.md) | Shopping list with links |
| [`docs/LLM_PROMPT.md`](docs/LLM_PROMPT.md) | Prompt that lets an AI agent install everything |

## Build it in five steps

1. **Buy** the parts in the [shopping list](docs/PARTS.md). Measure them before you print, because modules with the same name differ in size.
2. **Install the software** on the bare board (below), and test it on the table.
3. **Print** the case ([print table](#printing)).
4. **Wire** it: [power](docs/wiring-power.svg), [sound](docs/wiring-audio.svg), [NFC and buttons](docs/wiring-nfc-buttons.svg).
5. **Assemble** it with the [build guide](docs/build-guide.pdf).

## Install the software

**The easy way:** give [this prompt](docs/LLM_PROMPT.md) to an AI coding agent on your computer.

**By hand**, on macOS or Linux:

1. Install [`arduino-cli`](https://arduino.github.io/arduino-cli/latest/installation/) and Git.
2. Disconnect the battery side from the board. Connect only the board by USB.
3. Run:

```bash
git clone https://github.com/mogrikid/startunes.git
cd startunes
./flash.sh
```

`flash.sh` installs the ESP32 core 2.0.17 if it is missing, puts the libraries into this folder, builds the firmware and flashes it. If it does not find the board, name the port: `PORT=/dev/ttyUSB0 ./flash.sh`.

### First start

1. Insert a microSD card formatted as **FAT32**.
2. The display shows a Wi-Fi called **StarTunes-Setup** and its 8-digit password. Join it with your phone.
3. If no page opens, go to `http://192.168.4.1`. Choose your home Wi-Fi and save.
4. Open **`http://startunes.local`**, hold a chip to the box, and drag your MP3s or a folder onto the page. Check the name, choose the chip and upload.

Name tracks `01 - …`, `02 - …` to set their order. To change the Wi-Fi later, hold the louder button while switching on.

### Update over Wi-Fi

Write the 8 digits from the setup screen into a file named `ota-password.txt`. Git ignores it. Then run:

```bash
./flash.sh ota
```

### Settings

They are in [`startunes/config.h`](startunes/config.h): volume limit, sound filter, times. For work on the table, create `startunes/config_local.h` with `#define TESTPHASE 1`. That disables sleep and **raises the volume limit**. It is only for use with the resistor in the speaker wire, and **never for a child's box**.

### Radio stations

The list is in [`startunes/radio.h`](startunes/radio.h). A station needs an MP3 stream of up to 128 kbit/s at an address that starts with `http://`. Stations can change their addresses at any time.

- Radio needs your Wi-Fi and connects to the station's server. Songs from the SD card play without internet.
- Radio has no time limit yet. If the figure stays on the star, it plays until the battery is empty.
- The box cannot filter what a station broadcasts, such as news or ads.

## Wiring

![Power](docs/wiring-power.svg)
![Sound](docs/wiring-audio.svg)
![NFC reader and buttons](docs/wiring-nfc-buttons.svg)

## Printing

PETG is recommended for a box that a child uses. PLA is fine for a test. The 3MF files carry walls and infill, at 0.2 mm layers.

| Part | Count | Note |
|---|---|---|
| body | 1 | the longest print |
| base | 1 | measure the battery first; 91 × 61 mm inside, 7.2 mm high |
| battery-cover | 1 | |
| top-plate-with-star | 1 | two colors, **pause at about 9.4 mm** for one 6 × 2 mm magnet |
| flap | 1 | **pause at about 3.4 mm** for three 10 × 2 mm magnets |
| figure-base | 1 per figure | **pause at about 3.6 mm** for one 6 × 2 mm magnet and the NFC sticker |
| magnet-bar, switch-frame | 1 each | |
| button-ring | 2 | |
| clamp | 6 | |

**Pauses:** set each one just before the first layer that closes the pocket, and check it in the slicer's preview. Turn supports off inside the magnet pockets, or the slicer fills them. Mark one side of every magnet, so that all of them point the same way.

## Known issues

- **Clamps at the charger module:** a clamp tore off the small resistor R2 on our TP4056. Leave it out where it touches parts, and fix the module at its bare edge.
- Only the ST7789 version of the display board (ESP32-2432S028 with USB-C) was tested.
- Some round USB-C sockets do not charge with a C-to-C cable. Use an A-to-C cable.

## Thanks and license

StarTunes uses [ESP8266Audio](https://github.com/earlephilhower/ESP8266Audio) (GPL-3.0), [LovyanGFX](https://github.com/lovyan03/LovyanGFX), [ArduinoJson](https://arduinojson.org) and the [Arduino core for ESP32](https://github.com/espressif/arduino-esp32). `setup.sh` downloads them; they are not part of this repository.

StarTunes is licensed under the [GNU General Public License v3.0](LICENSE): firmware, case files, diagrams and guides. You may build, change and share it. If you pass on a changed version, it must stay under the same license. There is no warranty.
