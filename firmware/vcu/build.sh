#!/usr/bin/env bash
# Run the PC tests and build the STM32 firmware. Needs gcc, python3, git and gcc-arm-none-eabi. Flashes nothing.
#   ./build.sh              everything
#   ./build.sh test         PC tests only
#   ./build.sh soak 24      hours of simulated driving with random faults, split over the processor's cores
#   ./build.sh replay LOG   replay a SavvyCAN IMA-CAN log
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
warn="-std=gnu11 -Wall -Wextra -Wdouble-promotion -Werror"
src="src/*.c test/plant.c"
what=${1:-all}

case $what in
soak)
    gcc $warn -O2 -o build/soak test/soak.c $src -lm
    n=$(nproc)
    seq 1 "$n" | xargs -P "$n" -I{} build/soak "$(python3 -c "print(${2:-24} / $n)")" {}
    exit ;;
replay)
    gcc $warn -O2 -o build/replay test/replay.c $src -lm
    exec build/replay "$2" ;;
esac

gcc $warn -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -o build/test test/test_main.c $src -lm
build/test
logger=../../tools/insight-can-logger/main
gcc $warn -O2 -DGVRET_NUM_BUSES=3 -I esp32/main -I $logger -o build/test_link esp32/test/test_link.c esp32/main/link.c src/stream.c $logger/gvret.c
build/test_link
python3 test/check_tables.py
[ "$what" = test ] && exit

fetch() {   # folder, repository, commit
    [ -d "build/$1" ] && return
    git init -q "build/$1.tmp"
    git -C "build/$1.tmp" fetch -q --depth 1 "https://github.com/$2" "$3"
    git -C "build/$1.tmp" checkout -q FETCH_HEAD
    mv "build/$1.tmp" "build/$1"
}
fetch cmsis-device-g4 STMicroelectronics/cmsis-device-g4 025330caaa70b6c92d62e8a1dc4a83942441abb4
fetch CMSIS_6 ARM-software/CMSIS_6 840f74e17d601d0e3836faf2f054accddcd9c855

arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard $warn -Os -g -ffunction-sections -fdata-sections \
    -fno-math-errno -DSTM32G474xx -isystem build/cmsis-device-g4/Include -isystem build/CMSIS_6/CMSIS/Core/Include \
    -T stm32/stm32g474.ld -nostartfiles --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections -Wl,--no-warn-rwx-segments \
    -o build/vcu.elf build/cmsis-device-g4/Source/Templates/gcc/startup_stm32g474xx.s stm32/main.c src/*.c -lm
arm-none-eabi-objcopy -O binary build/vcu.elf build/vcu.bin
arm-none-eabi-size build/vcu.elf
