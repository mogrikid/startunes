# Let an AI agent install StarTunes

Connect only the bare display board by USB, with **the battery side disconnected**. Then paste this into a coding agent that can run commands on your computer, such as Claude Code.

```text
Install the StarTunes firmware on my ESP32 display board, which is connected to this computer by USB.
Repository: https://github.com/mogrikid/startunes

Work in this order and tell me briefly what you are doing:

1. Ask me to confirm that the battery and the boost module are disconnected from the board. USB and the
   boost module must never power it at the same time. Do not go on until I confirm.
2. Clone the repository into a new folder. If the folder exists, do not overwrite it, ask me.
   Read README.md, setup.sh, flash.sh and startunes/config.h before you run anything.
3. Check that git and arduino-cli are installed. If one is missing, tell me the command that you would use
   for my system (for example Homebrew on macOS) and ask me before you install it.
   On Windows, use WSL or Git Bash, or run the arduino-cli commands from flash.sh yourself.
4. Run ./flash.sh build. It installs the ESP32 core 2.0.17 and puts the libraries into the project folder.
   If another ESP32 core version is installed, ask me before you change it. If the build fails, show me the error.
5. Find the board's serial port. If there are several or none, ask me, and do not guess. A missing port
   can mean a charge-only cable or a missing CH340 driver.
6. Run ./flash.sh (or PORT=<port> ./flash.sh). This replaces the program on the board.
7. Check the result: read the serial port at 115200 baud for a few seconds after a reset. The first line
   starts with "#STARTUNES-FW#". Do not say that it worked if you have not seen that line.
8. Then guide me through the first start: FAT32 microSD card, Wi-Fi "StarTunes-Setup" with the password on the
   display, http://192.168.4.1, my home Wi-Fi, and http://startunes.local.

Rules:
- Never ask me for my Wi-Fi password. I enter it myself on the box's own page.
- Never print, commit or upload ota-password.txt or startunes/config_local.h.
- Leave TESTPHASE at 0 and do not raise MAX_GAIN. They protect a child's hearing.
- Do not format or erase an SD card or any other disk.
- Remind me at the end of the safety notes in README.md: magnets, lithium battery, volume.
```
