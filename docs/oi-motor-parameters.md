# OpenInverter motor settings from Honda's firmware

Starting values for the Yaris inverter (`stm32-sine` FOC), taken from the MCM motor program 1K001-RBJ-J040.
Reproduce with [`oi_params.py`](../analysis/firmware-j-series/scripts/oi_params.py). **Nothing here has been run on the motor.**

**[V]** read from code or data. **[I]** calculated or judged. **[?]** unknown.

## Settings to enter

| Parameter | Value | Where it comes from |
|---|---|---|
| `polepairs` | 6 | speed gain `0x1A2A8` [V] |
| `respolepairs` | 3 | The code counts two electrical turns per 4,096 resolver counts (`0x1A29C` = 8) [V]. 3 assumes the resolver chip gives 4,096 counts per resolver cycle, its normal output [I] |
| `lqminusld` | 0.139 mH | Lq 0.464 − Ld 0.326 mH [I] |
| `fluxlinkage` | 37.6 mWb | Best fit to Honda's current table. The stored constant converts to 37.3 mWb [I, strong] |
| `idkp` | 27 | Honda 0.0994 V/A (`0x195EC`), at 240 V [I] |
| `iqkp` | 49 | Honda 0.1794 V/A (`0x195F8`), at 240 V [I] |
| `curki` | 4,000 | Honda 14.9 V/(A·s) (`0x195E0`, 200 µs period), at 240 V [I] |
| `fwcurmax` | −50 A | Zero-torque need is up to about 48 A at 6,300 rpm with the pack sagging to 200 V [I]. Don't go past −125 A, the most Honda's 100 Nm point uses |
| `fmax` | 640 Hz | Honda fades torque from 6,400 rpm (`0x1A038`) [V] |
| `pwmfrq` | 8.8 kHz | Choice for the Yaris inverter. Honda's control period is 200 µs |
| `syncadv` | 10 (default) | Depends on OpenInverter's own delay. Tune in the car |
| `throtcur` | 0.2 A/% first | 20 A peak, about 8 Nm. 100 Nm needs 2.55 A/% |

With these two motor values, OpenInverter's current split matches Honda's table closely (peak phase amps):

| Torque | Total | Honda Id / Iq | OpenInverter Id / Iq |
|---|---|---|---|
| 20 Nm | 49 | −13 / 47 | −8 / 48 |
| 50 Nm | 117 | −40 / 110 | −39 / 110 |
| 80 Nm | 191 | −82 / 173 | −84 / 172 |
| 100 Nm | 255 | −125 / 222 | −125 / 222 |

**Units:** Honda's figures are power-invariant dq. OpenInverter uses peak phase amps, which are 0.816 times as large.
The gains scale with 1 ÷ pack voltage. Honda's loop also uses speed feed-forward, which stock OpenInverter doesn't, so expect to raise them.

## Resolver offset

HDS shows the offset Honda learned, but **it can't be typed straight into `syncofs`:**

- Honda adds a fixed 216° electrical to it (`0x1A2C8` = 9830 of 16,384) [V]. The value is held as 16,384 counts per electrical turn. The unit
  HDS displays isn't known [?].
- Honda's zero comes from its resolver chip. OpenInverter reads the windings directly, so the wiring can move it by 180° electrical or reverse it.
- The phase order on the new inverter can move it by 120° steps.

Candidate, if HDS shows raw counts: `syncofs = (HDS + 9830) × 4`, modulo 65,536. Record the HDS value as a cross-check.

**Find the real value with the engine turning the motor.** This needs no torque:

1. Meet the safety and insulation checks in T1 to T4 of the [test plan](vcu-yaris-project.md#15-in-car-test-plan) first.
2. In Park at a steady idle, wheels chocked, with a low current trip and zero current requested, run the inverter.
3. Adjust `syncofs` until `ud` is close to 0 with `uq` positive. `ud` near 0 with `uq` negative means it's 180° out.
4. If no value holds steady, stop. The resolver direction or phase order is wrong.
5. Check that `uq` rises in proportion to rpm. This also measures the magnet strength.
6. Repeat at 2,000 rpm to set `syncadv`, then request 5 A and check the direction.

## Not in the MCM firmware

These belong to the Yaris inverter, so take them from its documentation and check them against a meter: `il1gain`, `il2gain`, `udcgain`, `udcofs`,
`deadtime`, `pwmpol`, `pinswap`, `snshs` and `ocurlim`.

No motor winding temperature input was found in the program, so `snsm` and `tmpmmax` depend on the sensor you add.

## Code evidence

| Item | Address |
|---|---|
| Current loop | `0x5DC9C` |
| Rotor angle: counts × 8 + learned offset + 9830 | `0x5D244` |
| Gain selection (the same values above and below 10,000 rpm, so one set applies) | `0x5288C` |
| Learned offset, saved copy | RAM `0x3FF52F0`, `0x3FF9006` |
| Id and Iq tables, 0–100 Nm | `0x1A088`, `0x1A130` |
