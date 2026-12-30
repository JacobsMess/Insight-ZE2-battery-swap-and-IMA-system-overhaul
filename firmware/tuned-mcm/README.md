# Tuned MCM code

Code and values for [the tuned MCM design](../../docs/tuned-mcm-design.md): Honda's MCM and MPI stay, and battery data comes from the new pack's own BMS.

**PC-tested only. Nothing has run on an MCM, a PCM, a logger board or a car.** Every limit is a starting value.

| Part | File | 34S | 68S |
|---|---|---|---|
| Pack messages | `src/pack_can.c` | Used | Used |
| Battery ECU (BECM) logic: SOC, limits, tapers, lost data, faults, contactor permission, torque clamp | `src/becm_pack.c` | Used | Used |
| Translator for the CAN logger board, Captur 68S BMS | `src/translator.c`, `esp32/` | Needs its own reader for that pack's BMS | Used |
| Motor ECU (DMCM) values | [`dmcm-68s.json`](dmcm-68s.json) | Stock | Used |
| Engine ECU (PCM) values | [`captur-68s.json`](../../tools/pcm-flash/patches/captur-68s.json) | Stock | Used |

The motor and engine ECUs need no new code. Their changes are numbers that Honda's programs already read.

## Not included

- **No loadable MCM file.** The battery logic is not joined to Honda's program, and `dmcm-68s.json` is a list of values. Joining it needs an M32R compiler and the connection points in design section 4.1.
- **The motor ECU's second, start-up voltage scale.** Its source is not traced, so the 68S list is incomplete.
- **Other ECU versions.** The values are for DMCM J040 and PCM 3150/3160. `patch_rwd.py --ref` moves the PCM set to most J-series versions, and refuses J570, J580, J670 and J680, whose efficiency maps differ.

## Test and build

```bash
./build.sh                                                               # PC tests; also the ESP32 program if ESP-IDF 5.4 is active
python3 ../../analysis/firmware-j-series/scripts/tuned_mcm.py --write --ratio 1.384   # remake the 68S values with the measured MPI ratio
```

The tests cover damaged and repeated frames, every taper, each lost message, each fault, random data, and a simulated Captur BMS running through the translator into the battery logic. When that BMS stops answering, the limits reach zero after 0.61 s and the contactors are told to open after 1.11 s.

The battery logic uses 104 bytes of RAM, against 1,372 spare in BECM J060. Its program size on the M32R is not known until it is compiled for it; it is 2.4 KB on a PC.

## Before using the translator

- Bus 0 goes to the BMS, bus 1 to IMA-CAN. Fit no 120 ohm resistor on the IMA-CAN side.
- It sends to the BMS (wake-up frames and read requests) and sends `0x3A0` to `0x3A3` on IMA-CAN.
- The BMS current sign is unconfirmed (`PACK_CURRENT_SIGN` in `firmware/vcu/src/config.h`). The battery logic uses Honda's own current sensor for its decisions.
- Pack voltage is worked out from the lowest and highest cell, because the BMS's own figure is only read every 0.72 s.
