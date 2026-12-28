#!/usr/bin/env bash
# Get the pinned OpenInverter source, apply the patch, run the PC tests and build the FOC firmware.
# Needs git, make, g++ and gcc-arm-none-eabi. Flashes nothing.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
src=${1:-$here/build/stm32-sine}
commit=1dfab855

if [ -e "$src" ]; then
   echo "$src already exists. Delete it or give another folder." >&2
   exit 1
fi
git clone -q https://github.com/jsphuebner/stm32-sine "$src"
cd "$src"
git checkout -q "$commit"
git submodule update -q --init
git apply "$here/torque-command.patch"

make -C test -j"$(nproc)" >/dev/null
(cd test && ./test_sine | grep -v ' passed\.$' && ./sim_foc)

make -C libopencm3 TARGETS=stm32/f1 -j"$(nproc)" >/dev/null
make CONTROL=FOC -j"$(nproc)"
echo "Firmware: $src/stm32_foc.bin"
