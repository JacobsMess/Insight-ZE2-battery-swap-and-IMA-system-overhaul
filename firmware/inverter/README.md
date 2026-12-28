# Inverter firmware: signed current command

A patch for OpenInverter [`stm32-sine`](https://github.com/jsphuebner/stm32-sine) at commit 1dfab855 (v5.41, 10 May 2026). It adds
`potmode` 8, where the VCU sends signed motor amps over CAN. Other modes keep their stock behaviour.

**Tested on a PC only. It has never run on a board, and nothing has been flashed.** Don't flash it without the checks in
[section 15](../../docs/vcu-yaris-project.md#15-in-car-test-plan).

    ./build.sh          # downloads, patches, tests, builds stm32_foc.bin

## Command frame `0x03F` (`controlid`), 8 bytes, every 10 ms

| Byte | Contents |
|---|---|
| 0–1 | signed current, 0.1 A peak per bit, little-endian. Positive = assist, negative = regen |
| 2 | bit 0 = enable, other bits 0 |
| 3 | high half = hex A, low half = counter 0–15 |
| 4–6 | 0 |
| 7 | low byte of the STM32 CRC-32 (polynomial 0x04C11DB7, start 0xFFFFFFFF, no reflection or final XOR) over the two little-endian 32-bit words, with this byte as 0 |

Example, −12.3 A, enabled, counter 5: `85 FF 01 A5 00 00 00 9A`

## Behaviour

- A frame with a wrong CRC, length or layout, or a repeated counter, is ignored and doesn't reset the timeout.
- **Timeout:** 40 ms, counted in the PWM interrupt. The current request goes to zero and the inverter keeps switching, so field weakening
  continues. How fast the real current follows depends on the current-loop gains (below).
- **After a timeout or a start:** 10 good frames in a row asking for 0 A before a command is used.
- **Start:** enable must go from 0 to 1. If the inverter's own checks fail at that moment, go back to 0 and try again. A trip also needs a
  new 0 to 1 change.
- **Stop:** enable 0 means zero current at once. The outputs switch off below 3,000 rpm.
- **Cap:** `throtcur` × 100 A. The stock voltage, DC current, speed and temperature limits still apply.
- `manualiq`, `manualid`, the start input and automatic restart after a trip are ignored in this mode.

Overcurrent and overvoltage trips still switch the outputs off. There's no three-phase short.

**The VCU must:**

- Block starting above 3,000 rpm, using engine rpm from `0x17D`. The inverter reports 0 rpm while it's off.
- Hold 0 A for 1.5 s after "running" appears. The outputs only start about 1 s after it.
- Limit how fast the command rises. The inverter doesn't.

## Reply frames, 10 ms

These use OpenInverter's own CAN map. Enter them once in its terminal, then `save`:

    can clear
    can tx opmode  400  0  8  1 0
    can tx udc     400  8 16 10 0
    can tx speed   400 24 16  1 0
    can tx tmphs   400 40  8  1 40
    can tx tmpm    400 48  8  1 40
    can tx lasterr 400 56  8  1 0
    can tx iq      410  0 16 10 0
    can tx id      410 16 16 10 0
    can tx torqstt 410 32 16  1 0
    can tx status  410 48 16  1 0

| `torqstt` bits | Meaning |
|---|---|
| 0–3 | counter of the last good frame |
| 4 | running |
| 5 | an inverter limit is reducing the command |
| 6 | not ready: timed out, or waiting for the 10 zero-current frames |
| 7 | a good frame has arrived since power-up |

## Settings this mode needs

| Parameter | Value | Why |
|---|---|---|
| `potmode` | 8 | this mode |
| `canperiod` | 1 | replies every 10 ms |
| `throtcur` | 0.2 | about 19 A cap for first tests |
| `udcsw`, `udcmin` | below the lowest working pack voltage, for example 190 V | the defaults, 330 and 450 V, stop a 250 V pack from starting or assisting |
| `udcmax`, `udclim` | about 290 and 300 V | the defaults are 520 and 540 V |

Motor settings are in [oi-motor-parameters.md](../../docs/oi-motor-parameters.md).

## Current-loop gains: tune before going above 3,000 rpm

`test/sim_foc` runs the real control code against a simulated motor. The motor values are calculated from Honda's firmware, and the inverter
is ideal. Time from the last frame until torque stays under 5 Nm, starting at 100 A with 240 V:

| Gains (`iqkp` / `idkp` / `curki`) | 1,000 rpm | 2,000 | 3,000 | 4,000 | 5,000 | 6,000 |
|---|---|---|---|---|---|---|
| 49 / 27 / 4,000 (Honda's, converted) | 117 ms | 286 ms | 576 ms | 1.3 s | never | never |
| 300 / 180 / 60,000 | 44 ms | 45 ms | 52 ms | 65 ms | 66 ms | 91 ms |

The request reaches zero at 40 ms in every case. The rest is the stock current loop, which this patch doesn't change. With the low gains it
gets stuck at high speed with real torque still on the shaft. The higher gains are simulation results, not tuned values: raise them in steps
on the car.

## What the tests cover

`test_sine` runs the stock tests plus every bad-frame type, the exact timeout count, recovery, start and stop rules, the cap, the stock limits
and both signs through zero. `sim_foc` covers the current loop. The start and stop wiring in `stm32_sine.cpp` compiles but has no PC test, so
check it on the desk at 12 V.

## Licence

GPL-3.0-or-later, the same as OpenInverter. See [`LICENSES/GPL-3.0-or-later.txt`](../../LICENSES/GPL-3.0-or-later.txt).
