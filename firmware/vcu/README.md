# VCU firmware

The parts of the VCU firmware that don't depend on the key-on capture, from
[design section 14](../../docs/vcu-yaris-project.md#14-vcu-firmware). C for the STM32G474, no HAL, no heap.

**Tested on a PC only. It has never run on a processor, and nothing has been flashed.**

It builds for two boards: [v0.2](../../boards/vcu) and the [dual-mode board](../../boards/vcu-dual) (`-DBOARD_DUAL`). **Never put one board's
file on the other: the pins differ.**

    ./build.sh               # PC tests, then build/vcu.bin (v0.2), vcu_dual.bin and blockmon.bin
    ./build.sh test          # PC tests only
    ./build.sh soak 24       # hours of simulated driving with random faults
    ./build.sh replay LOG    # replay a SavvyCAN IMA-CAN log
    ./params.py --stage 1 params.bin

| Where | What |
|---|---|
| `src/` | All behaviour. No hardware access, so the PC tests run the same code as the car |
| `src/config.h` | Every limit and timing. "Start" marks a guess to be confirmed |
| `src/nimh.[ch]`, `nimh_tables.h` | The stock pack: measurements, charge state and limits. Dual-mode board only |
| `src/serial.[ch]` | Honda DC-DC, MPI and block monitor frames. Dual-mode board only |
| `stm32/pins.h`, `pins_dual.h` | Every pin and analogue scale, one file per board |
| `blockmon/` | The dual-mode board's block monitor (U19) |
| `stm32/main.c` | Drivers, main loop, watchdogs |
| `esp32/` | The Wi-Fi module's program |
| `test/` | Unit tests, log replay, random faults, and the car model they share |
| `params.py` | Makes the settings block. A bad or missing block gives stage 0, a fixed 36 % SOC and no torque above 3,000 rpm |

## Test results, 30 December 2026

| Design test | Result |
|---|---|
| Rebuild every MCM frame in the can1 log | 317,496 of 317,496 identical. `0x179` byte 6 is `0F` in 12,890 of them and is compared as `07`; its meaning is unknown |
| Replay can1 requests | 62,197 control passes with torque: none over the request or limits, none in the wrong direction |
| Contactor faults; lost, late and corrupt messages | 50 tests pass on v0.2 and the dual-mode board passes its own set in each of its three modes (Yaris, MPI, MPI with the stock pack), with the address and undefined-behaviour checkers on |
| Serial link to the Wi-Fi module, with about 1 byte in 330 lost, changed or added | 94 % of frames recovered, 19 of 200,000 wrong. With no damage, all are right |
| 24 hours with random faults, for v0.2 and for the dual-mode board in each mode | 23,500 faults in all, no broken rule, no IMA-CAN gap |
| Stock pack tables | Identical to `1K101-RBJ-J060` |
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
`L` = frames lost, `M` = the links of the dual-mode board. Text never contains `F1`, the byte every CAN frame starts with. When the link is full, whole frames are dropped and counted.
The link carries about 10,000 frames a second.

## Dual-mode board

`params.py --dual` picks the mode. The default is the Yaris inverter, which behaves as on v0.2. `--mpi 1` is an OI mini driving Honda's MPI:

- **Power:** the OI mini's 12 V replaces the Yaris board's, and relay 2 stays on because it feeds the MPI.
- **MPI (C20):** bus voltage, temperature and faults. The contactors won't close without it. Silent for 0.5 s: zero torque. 31 fault frames: gates off until key-off.
- **DC-DC (A25, A26):** a frame every 50 ms with the voltage and run request from the PCM's `0x24F`, or 13.9 V and run if that's lost. Its faults are only warnings.
- **Gates:** on only with main+ closed. They stop in the same pass that opens it.
- **OI mini:** needs the [`firmware/inverter`](../inverter) command, as on the Yaris board. It gets bus voltage and temperature as filtered PWM. If C20 is lost,
  the pack's own voltage stands in. If the mini reads back a voltage more than 5 % out for a second, torque goes to zero.
- Text line `M`, ten times a second, has all of this and the block voltages.

Calibrate before any high voltage:

| What | How |
|---|---|
| C20 baud rate | Measure one bit. 96 us is 10,417 baud, 48 us means changing `MPI_BAUD` to 20833 |
| C20 scale | `--mpi-v-scale`: metered bus volts x 10, divided by `mpi_dV`. 1 for a stock MPI, about 1.38 with 33 k across its 13 k |
| Mini bus voltage | Start with `udcgain` 10.2, `udcofs` 0. Adjust until `mini_dV` matches `bus_dV` at two voltages |
| Mini temperature | `snshs` 4. Adjust `--mini-tmp-zero` and `--mini-tmp-per-c` until `tmphs` matches `mpi_C` |
| Block monitor | `--tap-open`: `raw0` to `raw8` with plug E out. `--tap-gain`: metered volts from E2 to the tap, divided by (raw - tap-open x 0.9836) |

- **Verified:** `0x24F` layout (1 December log). DC-DC and MPI frame layout (from code, `1K101-RBJ-J060` and `1K001-RBJ-J040`).
- **Inferred:** both baud rates, DC-DC current and "not converting", the MPI's 1.38. No serial frame has been captured on a wire.

A stock MPI trips at about 240 V [reported], so with the Captur pack its divider has to be changed first.

### Stock NiMH pack

`params.py --dual --mpi 1 --nimh 1 --half-volts 0`. The VCU does the battery ECU's job, with the tables of `1K101-RBJ-J060` as the ceiling.
`check_tables.py` compares them with the original file.

| | |
|---|---|
| Power | Honda's continuous tables: up to 9.5 kW out and 8.7 kW in at 25 to 45 °C. Uses the coldest or hottest sensor, whichever allows less |
| Charge state | no discharge at 22 % or less, no charge at 80 % or more |
| Temperature | no charge at 55 °C, no discharge at 60 °C, nothing at -30 °C, contactors open at 65 °C. Pack fan from 30 °C |
| Voltage | power fades to zero at Honda's block limits (temperature and current) and at 84 V and 134.4 V. Contactors open at 10 V or 20 V a block |
| Weak cell | no power while a block is too far below its group, by Honda's rule (about 0.6 V) |
| Missing reading | current, any temperature or block voltages lost: zero torque. At start: contactors stay open |

- **Left out:** Honda's 1 to 5 second peaks (13 kW out, 10.7 kW in), its heat-history cut and its cap for uneven temperatures.
- **Charge state** counts current on Honda's scale (100 % = 3.25 Ah). Nothing is stored over key-off, so it starts from the resting voltage, held to 28 to 72 %. That
  start can be well out, because NiMH voltage is flat. Honda's full and empty marks correct it.
- **Current sensor:** the zero is learned with the contactors open. The scale, 10 and 50 mV per A, is inferred from the ECU's gains. Check it with a known current.
- **Temperature sensors:** assumed 10 k at 25 °C. The shape matches Honda's table [V], the 10 k doesn't have a source yet. Measure one.
- **Field weakening matters here.** The motor's voltage passes a 110 V pack's at about 2,300 rpm. Above that, zero torque depends on the OI mini's field weakening, about
  80 A at 6,000 rpm [calculated]. Tune it below 2,000 rpm first.
- **If the inverter dies at speed, the contactors stay closed** and the pack is charged through the diodes. Lift off and keep the revs under 2,300. No message that lowers
  the revs is known, and there's no dash warning yet.

  | At 6,000 rpm, inverter dead | Contactors closed | Contactors open |
  |---|---|---|
  | Bus voltage | the pack's, up to about 140 V | about 245 to 295 V [calculated] |
  | Honda DC-DC | in range | over its reported 155 V limit. What it survives isn't known |
  | MPI | in range | over its reported 240 V trip, under its 450 V capacitors and 600 V IGBTs |
  | Pack | about 11 to 15 kW in [calculated]. Honda allows 10.7 kW for a few seconds | nothing |

  - Charging 2 kW past the limit for a second gives zero torque and zero limits until key-off. The contactors stay closed at any revs, as revving again with them
    open would lift the bus.
  - They still open if a block reaches 20 V, the pack reaches 65 °C, block voltages or temperatures are lost while it's charging, or it has taken 2,340 A s past the limit
    (about 20 to 25 s at 6,000 rpm) [starting value]. Crash and interlock always open them.
  - Lost block data, a low block and key-off wait until the engine is under 3,000 rpm, where the open bus stays under about 147 V.
- The contactors only close below 1,300 rpm, because above that the motor's voltage could hide a welded contactor.

## Settings

`--vlo-low-pct` sets the DC-DC's output voltage: the share of the time its VLO input is pulled low, at 19.5 Hz. On a Prius Gen3, 52 % gave
14.0 V [reported, but not whether that means low or high]. The default, 0, leaves it alone, which gave 14.6 V. Find the right value on the bench.

`params.bin` goes at `0x0800F000`. Firmware and settings stay in the first 64 KB, because the second half of a 128 KB part isn't contiguous in
dual-bank mode [I, from RM0440, not checked on a chip].
