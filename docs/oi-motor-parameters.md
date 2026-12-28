# OpenInverter motor settings from Honda's firmware

Starting values for the Yaris inverter (`stm32-sine` FOC), taken from the MCM motor program 1K001-RBJ-J040.
Reproduce with [`oi_params.py`](../analysis/firmware-j-series/scripts/oi_params.py). **Nothing here has been run on the motor.**

**[V]** read from code or data. **[I]** calculated or judged. **[?]** unknown.

## Settings to enter

| Parameter | Value | Where it comes from |
|---|---|---|
| `polepairs` | 6 | speed gain `0x1A2A8` [V] |
| `respolepairs` | 3 | The code counts two electrical turns per 4,096 resolver counts (`0x1A29C` = 8) [V]. 3 assumes the resolver chip gives 4,096 counts per resolver cycle, its normal output [I] |
| `lqminusld` | 0.125 mH | Lq 0.464 − Ld 0.326 = 0.139 mH [I], but settings are stored in steps of 1/32, so 0.139 becomes 0.125 [V] |
| `fluxlinkage` | 33.8 mWb | The best fit to Honda's current table is 37.6 mWb with 0.139 mH; the stored constant converts to 37.3 mWb [I, strong]. Only the ratio of these two settings is used [V], so 33.8 with 0.125 gives the same current split |
| `idkp` | 27 | Honda 0.0994 V/A (`0x195EC`), at 240 V [I] |
| `iqkp` | 49 | Honda 0.1794 V/A (`0x195F8`), at 240 V [I] |
| `curki` | 4,000 | Honda 14.9 V/(A·s) (`0x195E0`, 200 µs period), at 240 V [I] |
| `fwcurmax` | −100 A | Holding zero torque at 6,300 rpm with the pack at 200 V needs about 55 A with the stronger magnet estimate [I]. −50 A isn't enough. Don't go past −125 A, the most Honda's 100 Nm point uses |
| `fmax` | 640 Hz | Honda fades torque from 6,400 rpm (`0x1A038`) [V] |
| `pwmfrq` | 8.8 kHz | Choice for the Yaris inverter. Honda's control period is 200 µs |
| `syncadv` | 10 (default) | Depends on OpenInverter's own delay. Tune in the car |
| `throtcur` | 0.2 A/% first | Stored as 0.1875, so 19 A peak, about 8 Nm. 100 Nm needs 2.55 A/% |
| `udcsw`, `udcmin` | about 190 V | The defaults, 330 and 450 V, stop a 250 V pack from starting or assisting [V] |
| `udcmax`, `udclim` | about 290 and 300 V | The defaults are 520 and 540 V [V]. Regen fades out near `udcmax`; `udclim` trips |

The mode and CAN settings are in [`firmware/inverter`](../firmware/inverter).

With `lqminusld` and `fluxlinkage` in that ratio, OpenInverter's current split matches Honda's table closely (peak phase amps):

| Torque | Total | Honda Id / Iq | OpenInverter Id / Iq |
|---|---|---|---|
| 20 Nm | 49 | −13 / 47 | −8 / 48 |
| 50 Nm | 117 | −40 / 110 | −39 / 110 |
| 80 Nm | 191 | −82 / 173 | −84 / 172 |
| 100 Nm | 255 | −125 / 222 | −125 / 222 |

**Units:** Honda's figures are power-invariant dq. OpenInverter uses peak phase amps, which are 0.816 times as large.
The gains scale with 1 ÷ pack voltage. Honda's loop also uses speed feed-forward, which stock OpenInverter doesn't, so they need raising.

**The gains above are for low speed only [I, simulated].** Against a simulated motor they take over 0.5 s to reach zero torque at 3,000 rpm and get
stuck at 5,000 rpm. 300 / 180 / 60,000 worked at every speed in the simulation, but that ignores sensor noise and dead time. Raise them in steps, and
stay below 3,000 rpm until it's done. Figures: [`firmware/inverter`](../firmware/inverter).

## Resolver offset

HDS shows the offset Honda learned, but **it can't be typed straight into `syncofs`:**

- Honda adds a fixed 216° electrical to it (`0x1A2C8` = 9830 of 16,384) [V]. The value is held as 16,384 counts per electrical turn. The unit
  HDS displays isn't known [?].
- Honda's zero comes from its resolver chip. OpenInverter reads the windings directly, so the wiring can move it by 180° electrical or reverse it.
- The phase order on the new inverter can move it by 120° steps.

Candidate, if HDS shows raw counts: `syncofs = (HDS + 9830) × 4`, modulo 65,536. Record the HDS value as a cross-check.

**Find the real value with the engine turning the motor.** This needs no torque:

1. Meet the safety and insulation checks in T1 to T4 of the [test plan](vcu-yaris-project.md#15-in-car-test-plan) first.
2. In Park at a steady idle, wheels chocked, with a low current trip, run the inverter at 0 A in `potmode` 8.
   Stock firmware isn't suitable for this: zero throttle asks for 30 % regen by default, and neutral switches off the `syncadv` correction [V].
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
