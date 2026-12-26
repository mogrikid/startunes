#!/bin/sh
# ./flash.sh build   build only
# ./flash.sh         build and flash by USB
# ./flash.sh ota     build and update over Wi-Fi (password in ota-password.txt)
set -e
cd "$(dirname "$0")"
./setup.sh
export ARDUINO_DIRECTORIES_USER="$PWD/.arduino"
FQBN=esp32:esp32:esp32:PartitionScheme=min_spiffs,UploadSpeed=460800     # two program slots for updates
BIN=.arduino/build/startunes.ino.bin
arduino-cli compile -b $FQBN --build-path "$PWD/.arduino/build" startunes
case "$1" in
build) echo "Built: $BIN" ;;
ota)
  [ -s ota-password.txt ] || { echo "ota-password.txt is missing. It holds the 8 digits shown on the display during Wi-Fi setup."; exit 1; }
  SIZE=$(wc -c < "$BIN" | tr -d ' ')
  curl -sS --fail-with-body --connect-timeout 10 -H "X-StarTunes: 1" -H "X-Pass: $(cat ota-password.txt)" -F "f=@$BIN" \
    "http://${HOST:-startunes.local}/api/firmware?size=$SIZE" || { echo; echo "Update failed. Is the box asleep? Press a button briefly."; exit 1; }
  echo; echo "Sent, the box is restarting. Leave it on for one more minute." ;;
"")
  PORT=${PORT:-$(ls /dev/cu.usbserial-* /dev/cu.wchusbserial* /dev/ttyUSB* /dev/ttyACM* 2>/dev/null | head -1)}
  [ -n "$PORT" ] || { echo "No board found on USB. Set it by hand: PORT=/dev/... ./flash.sh"; exit 1; }
  arduino-cli upload -b $FQBN -p "$PORT" --input-dir "$PWD/.arduino/build" startunes ;;
*) echo "Usage: ./flash.sh [build|ota]"; exit 1 ;;
esac
