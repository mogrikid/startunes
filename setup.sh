#!/bin/sh
# Installs everything needed to build StarTunes, inside this folder only (./.arduino).
set -e
cd "$(dirname "$0")"
command -v arduino-cli >/dev/null || { echo "arduino-cli is missing. macOS: brew install arduino-cli   Linux/Windows: https://arduino.github.io/arduino-cli/latest/installation/"; exit 1; }
export ARDUINO_DIRECTORIES_USER="$PWD/.arduino"
URL=https://espressif.github.io/arduino-esp32/package_esp32_index.json
if ! arduino-cli core list | grep -q '^esp32:esp32 *2\.0\.17'; then
  arduino-cli core list | grep -q '^esp32:esp32 ' && { echo "Another version of the esp32 core is installed. StarTunes needs 2.0.17:"; echo "  arduino-cli core install esp32:esp32@2.0.17 --additional-urls $URL"; exit 1; }
  arduino-cli core update-index --additional-urls "$URL"
  arduino-cli core install esp32:esp32@2.0.17 --additional-urls "$URL"
fi
[ -d .arduino/libraries/ESP8266Audio ] && [ -d .arduino/libraries/LovyanGFX ] && [ -d .arduino/libraries/ArduinoJson ] ||
  arduino-cli lib install ESP8266Audio@1.9.9 LovyanGFX@1.3.0 ArduinoJson@7.2.0
echo "Ready. Next: ./flash.sh"
