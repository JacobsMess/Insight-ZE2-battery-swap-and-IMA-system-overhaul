# IMA motor: torque, power and electrical constants from the DMCM firmware

Source: 1K001-RBJ-J040, whose maps match the car's logs. Reproduce with `scripts/motor_model.py`, which reads the committed stock RWD. No motor was measured.

![Motor limit at 130 V against Honda's assist map](motor-envelope-130v.png)

## Results

| rpm | Motor limit at 130 V, 200 A RMS | Honda's assist map |
|---|---|---|
| 1000 | 107 Nm, 11.3 kW | 88 Nm, 9.2 kW |
| 1500 | 88 Nm, 13.8 kW | 64 Nm, 10 kW |
| 2000 | 65 Nm, 13.6 kW | 48 Nm, 10 kW |
| 3000 | 41 Nm, 13.0 kW | 32 Nm, 10 kW |
| 4000 | 30 Nm, 12.7 kW | 20 Nm, 8.6 kW |
| 6000 | 19 Nm, 12.0 kW | 11 Nm, 7.0 kW |

- **Voltage is the limit from about 1200 rpm at 130 V.** More current adds no torque above that.
- **Peak shaft power scales with loaded DC volts:** about 12.5 kW at 120 V, 13.8 at 130, 15 at 140, 16 at 150, 18.6 at 170.
- **Peak needs about 17 kW from the battery at 130 V**: shaft power, 2-3 kW of motor loss and an assumed 0.5 kW in the inverter.
- **100 Nm takes 180 A RMS** (table). 110 / 120 / 130 Nm need about 207 / 237 / 272 A RMS (extrapolated past the table).

## Constants

| Constant | Value | Source |
|---|---|---|
| Pole pairs | 6 | Electrical-to-mechanical speed gain `0x1A2A8` = 60 / (2π × 6). The first Insight's IMA motor is also 12-pole. |
| Current unit | A × 256, dq, √3 × phase RMS | The Park transform's √2 gain, and power computed as Vd·Id + Vq·Iq in W |
| Current sensor | 0.226 A per 12-bit count, so about ±460 A peak full scale | `0x18D88` |
| Ld / Lq | 0.326 / 0.464 mH | `0x19050`, `0x19054`, `0x1A054`; the ratio matches `0x1A05C` / `0x1A060` to 4 figures |
| Magnet flux (dq) | 45.7 mWb fitted by Honda for field weakening; about 55 mWb from the low-torque end of the table | Same constants; `0x1A088`, `0x1A130` |
| Torque per phase A RMS | 0.55-0.6 Nm up to 100 Nm | Id/Iq tables |
| Back-EMF, line to line | 41-49 V peak per 1000 rpm | From the flux range |
| Phase resistance | About 28 mΩ, including AC loss; not a cold DC value | Current-squared term of loss map `0x1A008` at 1000 rpm |
| Voltage limit | 0.76 × DC, 97 % of full six-step | `0x1A058` |

The current controller's decoupling terms use a second set (0.298 / 0.304 mH, 61 mWb). It overpredicts Honda's 84 V map by about 30-50 %, so it isn't used.

Expected at the motor cables: 0.65-0.93 mH phase to phase depending on rotor position, and at most 56 mΩ.

## Checks

- **84 V map row.** Honda runs at the voltage limit there. The model lands within 5 % at every point from 1500 to 6000 rpm, with nothing tuned to fit it.
- **1 Dec drive logs.** Over 3315 steady points, battery power minus shaft power = 450 W + 1.06 × the loss map. The 450 W is a plausible DC-DC and inverter load.
- **Honda's figures.** The [2009 fact book](https://www.honda.co.jp/factbook/auto/INSIGHT/200902/19.html) gives 10 kW at 1500 rpm, 78 Nm at 1000 rpm and 92 Nm at 500 rpm. All are inside the envelope.

## Continuous rating (weak estimate)

The DMCM's thermal counter holds steady at about 32 Nm, less a speed term. At 134 V that is about 6 kW at 2000 rpm and 7 kW at 4000 rpm. Honda uses the counter to cut regen, and what it protects isn't known, so it isn't a proven winding rating. There is no winding temperature input in the counter. Fit a sensor before raising power.

At 200 A RMS the motor loses about 4.5 kW as heat.

## For a replacement controller

- **Back-EMF peak passes 130 V between about 2700 and 3200 rpm**, and reaches 240-290 V at 6000 rpm. With the gates off above that speed, the motor charges the DC side through the diodes. If the contactors are open too, the DC link can rise towards the back-EMF peak, past the ~170 V this inverter is proven to. The fault strategy needs a plan for this, such as shorting the three phases.
- Start field weakening from Id = −140 A as the voltage-ellipse centre, and keep the current angle within Honda's 105° clamp. The magnets' demagnetisation limit isn't known.

## Limits of this estimate

- Honda's 0.76 modulation limit and motor constants are assumed. A controller limited to plain space-vector modulation (0.707) loses about 8 %.
- Above 100 Nm and above 201 A RMS, torque and loss are extrapolated.
- The inverter's own current limit isn't in the firmware.
