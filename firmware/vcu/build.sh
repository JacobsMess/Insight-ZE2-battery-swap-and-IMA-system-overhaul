#!/usr/bin/env bash
# Run the PC tests and build the STM32 firmware. Needs gcc, python3, git and gcc-arm-none-eabi. Flashes nothing.
#   ./build.sh              everything, for board v0.2 and the dual-mode board (-DBOARD_DUAL)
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
    gcc $warn -O2 -DBOARD_DUAL -o build/soak_dual test/soak.c $src -lm
    n=$(nproc)
    each=$(python3 -c "print(${2:-24} / $n)")
    for run in "soak {}" "soak_dual {}" "soak_dual {} mpi" "soak_dual {} nimh"; do
        echo "$run"
        seq 1 "$n" | xargs -P "$n" -I{} build/${run/ */} "$each" ${run#* }
    done
    exit ;;
replay)
    gcc $warn -O2 -o build/replay test/replay.c $src -lm
    exec build/replay "$2" ;;
esac

check="-O1 -g -fsanitize=address,undefined -fno-sanitize-recover=undefined"
gcc $warn $check -o build/test test/test_main.c $src -lm
gcc $warn $check -DBOARD_DUAL -o build/test_dual test/test_main.c $src -lm
echo "board v0.2:"; build/test
echo "dual-mode board, Yaris inverter:"; build/test_dual
echo "dual-mode board, OI mini and MPI:"; build/test_dual mpi
echo "dual-mode board, OI mini, MPI and the stock NiMH pack:"; build/test_dual nimh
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
fetch cmsis-device-g0 STMicroelectronics/cmsis-device-g0 7c77b7cbcee497dfbb5cc08f9562a80515e78013
fetch CMSIS_6 ARM-software/CMSIS_6 840f74e17d601d0e3836faf2f054accddcd9c855

arm() {    # name, processor flags, device folder, linker script, start-up file, sources
    local name=$1 cpu=$2 device=$3 ld=$4 startup=$5; shift 5
    arm-none-eabi-gcc -mthumb $cpu $warn -Os -g -ffunction-sections -fdata-sections -fno-math-errno \
        -isystem "build/$device/Include" -isystem build/CMSIS_6/CMSIS/Core/Include \
        -T "$ld" -nostartfiles --specs=nano.specs --specs=nosys.specs -Wl,--gc-sections -Wl,--no-warn-rwx-segments \
        -o "build/$name.elf" "build/$device/Source/Templates/gcc/$startup" "$@" -lm
    arm-none-eabi-objcopy -O binary "build/$name.elf" "build/$name.bin"
    arm-none-eabi-size "build/$name.elf"
}
g4="-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -DSTM32G474xx"
arm vcu "$g4" cmsis-device-g4 stm32/stm32g474.ld startup_stm32g474xx.s stm32/main.c src/*.c
arm vcu_dual "$g4 -DBOARD_DUAL" cmsis-device-g4 stm32/stm32g474.ld startup_stm32g474xx.s stm32/main.c src/*.c
arm blockmon "-mcpu=cortex-m0plus -DSTM32G030xx" cmsis-device-g0 blockmon/stm32g030.ld startup_stm32g030xx.s blockmon/main.c src/serial.c
