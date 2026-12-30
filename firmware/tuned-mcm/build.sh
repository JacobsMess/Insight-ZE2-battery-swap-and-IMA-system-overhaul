#!/usr/bin/env bash
# PC tests, then the ESP32 translator if ESP-IDF 5.4 is active (. export.sh). Flashes nothing.
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
gcc -std=gnu11 -Wall -Wextra -Werror -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined \
    -I src -I ../vcu/src -o build/test test/test.c src/*.c ../vcu/src/captur.c -lm
build/test
[ -z "${IDF_PATH:-}" ] || idf.py -C esp32 -B build/esp32 -D SDKCONFIG=build/sdkconfig build
