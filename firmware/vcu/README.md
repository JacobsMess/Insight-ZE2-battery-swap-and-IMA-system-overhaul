# VCU firmware

The parts of the VCU firmware that don't depend on the key-on capture, from
[design section 14](../../docs/vcu-yaris-project.md#14-vcu-firmware). C for the STM32G474, no HAL, no heap.

**Tested on a PC only. It has never run on a processor, and nothing has been flashed.**

    ./build.sh               # PC tests, then build/vcu.bin (24 KB). The Wi-Fi module's program is built separately, below
    ./build.sh test          # PC tests only
    ./build.sh soak 24       # hours of simulated driving with random faults
    ./build.sh replay LOG    # replay a SavvyCAN IMA-CAN log
    ./params.py --stage 1 params.bin

| Where | What |
|---|---|
| `src/` | All behaviour. No hardware access, so the PC tests run the same code as the car |
| `src/config.h` | Every limit and timing. "Start" marks a guess to be confirmed |
| `stm32/pins.h` | Every pin and analogue scale |
| `stm32/main.c` | Drivers, main loop, watchdogs |
| `esp32/` | The Wi-Fi module's program |
| `test/` | Unit tests, log replay, random faults, and the car model they share |
| `params.py` | Makes the settings block. A bad or missing block gives stage 0, a fixed 36 % SOC and no torque above 3,000 rpm |

## Test results, 30 December 2026

| Design test | Result |
|---|---|
| Rebuild every MCM frame in the can1 log | 317,496 of 317,496 identical. `0x179` byte 6 is `0F` in 12,890 of them and is compared as `07`; its meaning is unknown |
| Replay can1 requests | 62,197 control passes with torque: none over the request or limits, none in the wrong direction |
| Contactor faults; lost, late and corrupt messages | 50 tests pass, with the address and undefined-behaviour checkers on |
| Serial link to the Wi-Fi module, with about 1 byte in 330 lost, changed or added | 94 % of frames recovered, 19 of 200,000 wrong. With no damage, all are right |
| 24 hours with random faults | 5,680 faults, no broken rule, no IMA-CAN gap |
| Current tables | Match `1K001-RBJ-J040` `0x1A088` and `0x1A130` within 0.005 A |

The car model is simple. It proves the logic, not the timing or strength of anything real.

## Evidence

- **Verified:** Honda message layouts and checksums (1 December log). Id and Iq tables (firmware `1K001-RBJ-J040`, above). Captur frames and
  reading IDs (bench captures of this pack). The command frame's CRC matches [`firmware/inverter`](../inverter).
- **Inferred:** torque from measured current away from Honda's own current path (motor model). Motor voltage per rpm. Which way pack current
  is signed. Pins and analogue scales: they match the v0.2 board's pin map, but no board exists yet.
- **Guesses:** everything marked "Start" in `config.h`.

## Found while testing

Revving the engine during precharge lifts the bus above the pack through the inverter's diodes, and main+ would close onto a difference of
30 V. The VCU now opens, waits for the revs to drop and the bus to bleed down, then tries again. Section 13.2 now says the same.

## Not done

Waiting for the key-on capture:

- The key-on and key-off exchange with the PCM. For now the VCU sends its normal frames from key-on.
- F-CAN `0x143` and `0x166`. The F-CAN controller is listen-only.
- What IGA does.
- **Fault warnings on the dash.** They go over F-CAN, and the board has no lamp or buzzer, so until then the driver gets no warning from the VCU.

Waiting for something else:

- Checking the BMS's SOC by counting current: needs the current sign (T4).
- Motor winding temperature: no sensor yet.
- Limiting torque on an engine flare: logged only, until harder driving has been logged.
- Pump and fan speed signals: neither part is chosen, so their frequency and direction are guesses in `pins.h`.
- The brake switch and the spare inputs and outputs: wired, not used.
- Honda relay 1 (A7): stays off until it's confirmed on the car what it powers. Relay 2 (A6) powers the coolant pump and fan.

## Wi-Fi

`esp32/` runs on the plug-in ESP32-DevKitC V4. It has been built with ESP-IDF 5.4 but never run on one. It uses the SavvyCAN server from
[`tools/insight-can-logger`](../../tools/insight-can-logger). It only listens: nothing sent over Wi-Fi can reach the VCU or the car.

1. Build and flash over its USB port: `cd esp32 && idf.py build flash monitor`. Flash it off the board or with the car's 12 V off.
2. Join the hotspot **InsightVCU**. The password is in the logger's `main/config.h`. It's public, so change it before use in the car.
3. SavvyCAN: Connection > Add New Device Connection > Network Connection (GVRET), `192.168.4.1`. Bus 0 = F-CAN, 1 = IMA-CAN, 2 = private.
4. State and fault text is broadcast on UDP port 2324: `nc -klu 2324`.

Frame times are to 1 ms. The USB console prints frames per second and losses every 10 s.

### Serial link

PB10, 2 Mbaud, 8N1, transmit only. Every frame received on the three CAN buses and every frame the VCU sends goes out in GVRET form,
with the last byte used as a checksum (XOR of the rest). Text lines come between frames: `D` = state ten times a second, `F` = a new fault,
`L` = frames lost. Text never contains `F1`, the byte every CAN frame starts with. When the link is full, whole frames are dropped and counted.
The link carries about 10,000 frames a second.

## Settings

`--vlo-low-pct` sets the DC-DC's output voltage: the share of the time its VLO input is pulled low, at 19.5 Hz. On a Prius Gen3, 52 % gave
14.0 V [reported, but not whether that means low or high]. The default, 0, leaves it alone, which gave 14.6 V. Find the right value on the bench.

`params.bin` goes at `0x0800F000`. Firmware and settings stay in the first 64 KB, because the second half of a 128 KB part isn't contiguous in
dual-bank mode [I, from RM0440, not checked on a chip].
