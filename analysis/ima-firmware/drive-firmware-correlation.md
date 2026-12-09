# ZE2 drive logs compared with IMA firmware

The two 1 December 2026 drives show different constraints. On the strongest acceleration, requested motor torque approaches the reported available torque and battery draw stays near 10 kW. During the recorded electric-only cruise exits, requested torque stays below the advertised maximum while the engine resumes fuelling.

For the subsequent voltage-and-RPM table comparison, see [latest drive and bench evidence](README.md#latest-drive-and-bench-evidence).

## What the car did

I reviewed both raw CAN logs, the native-rate HDS diagnostic decode, the 10 Hz overlays, the spoken transcripts and selected frames from both original videos. Times below are phone-video elapsed times. IMA-CAN aligns at log time +91.0 s and F-CAN at log time −14.4 s, approximately. The two recordings are separate drives. F-CAN/HDS replies are asynchronous, so small negative torque margins near the ceiling can reflect sample timing.

| Capture and time | Observed | Interpretation |
|---|---|---|
| IMA 03:00–03:09 | The spoken notes distinguish light downhill regen from stronger braking. Torque and electrical power both move farther into regen. | Fuel cut alone cannot identify electric propulsion. |
| F-CAN 03:36.91 | SOC jumps from 45% to 75%. The charge/discharge delta candidate changes from +20 to 0, with about 122 V, very little pack current and approximately 80 Nm of advertised positive torque either side. | An SOC/reference correction with no corresponding jump in torque allowance and no immediate switch to electric cruise. |
| F-CAN 03:41.61 | First poll showing pending P0A7F after that jump. | The timestamp is the first observation of the fault. Honda bulletin 14-064 documents related symptoms for applicable US cars. |
| F-CAN 05:14–06:32 | Spoken ECON cue agrees with the CAN switch transition. At 05:50 the spoken notes report engine-only with a full battery display, near 74% indicated SOC. | ECON and a high displayed SOC did not guarantee electric cruising. |
| F-CAN 06:58.5–07:00.85 | Battery draw 9.80–10.15 kW. Median request 23.26 Nm, median reported allowance 23.43 Nm. Measured current reaches 108.27 A and pack voltage reaches 90.84 V shortly afterwards at 07:01.18. | Real torque-limiting signature in this pull. The data cannot isolate a fixed power clamp, current clamp, motor-speed envelope or voltage-dependent protection rule. |
| IMA 10:23.30–10:37.35 | About 14 seconds of motor-driven fuel cut, with positive actual torque and the cylinder-idle candidate set. At 10:27.80 raw CAN shows 20.0 Nm actual and 77.0 Nm allowed, with 63.02% SOC. At 10:37.30 the request is 54.52 Nm against 66.70 Nm allowed, with 8.40 kW draw. Fuel cut is clear by 10:37.40. SOC stays at 58.37% while the inverter bus sags into the low 80s. | Closest recorded electric-only exit to the assist envelope. It retains torque headroom, although a separate voltage or load criterion remains plausible. |
| F-CAN 10:30.89–10:30.92 | Fuel cut clears after a last cut sample with 16.76 Nm requested and 63.51 Nm allowed at 73% SOC. Accelerator proxy holds near the same value and road speed rises. | The PCM resumed fuel with roughly 47 Nm spare immediately beforehand. |
| F-CAN 10:54.09–10:54.13 | Fuel cut clears near 31 km/h at 71% SOC. Last cut sample has 10.04 Nm requested against 73.30 Nm allowed. | Another combustion transition far below the motor limit. |
| F-CAN 11:02.78–11:02.81 | Fuel cut clears near 16 km/h at about 71% SOC as accelerator proxy and demand fall. Last cut sample has 10.16 Nm requested versus 77.85 Nm allowed. | These exits do not support a single speed threshold or a common torque ceiling. All three F-CAN electric cruise episodes occurred with ECON off. |
| IMA 12:02.62–12:08.62 | SOC falls from 53.08% to 40%, then to 25%. The narration marks Auto Stop, restart, then “battery’s empty” and “engine’s charging battery.” At 12:24 actual torque is about −22 Nm with fuel active. | Battery-state and charge-management change. The corrected 25% is not an established universal electric-cruise threshold. |

The 108.27 A value is repeated in ten HDS replies at 07:00.09–07:01.05 while voltage falls from roughly 92.9 V to 91.1 V and reported battery watts change. This may be a real current clamp or measurement/encoding ceiling. It gives no verified pack-current setpoint. The current inferred from inverter voltage and battery watts in the separate IMA-CAN drive is not independent current measurement.

The IMA capture adds a cylinder-idle flag candidate. F-CAN candidate episodes use actual fuel cut, positive measured motor torque, moving vehicle and turning crank. The HDS lamp labelled Fuel Cut Request can stay off during actual fuel cut. Use the actual signal or injector duration for this comparison.

## The exact programme on the car

The video 2 HDS header around 06:59 reads `1K101-RBJ-J040`. This is the battery programme. The video header does not identify the separate IMA Motor programme. I extracted public copies of J040 and J060 and verified the payload checksums. The J060 container explicitly lists J040 as a predecessor. The J550 version in the earlier comparison belongs to a separate J5xx branch. A Japanese-market workshop documented J040 to J060 and separate engine/CVT updates on another early ZE2. On your car, the reprogramming software should determine eligibility from the installed IDs.

| Image | Raw bytes | Verified payload checksum |
|---|---:|---|
| `1K101-RBJ-J040` | 327,680 | `ACB658C0` |
| `1K101-RBJ-J060` | 327,680 | `509E65A0` |

J060 differs by only **14 bytes** from the decoded US A060 image. Honda names A060 in the US 2010 Insight battery-software action in bulletin 14-064. This supports a close software relationship. The US bulletin itself does not establish applicability to a JDM car.

### The map comparison

Six corresponding 16×8 tables and both their axes are byte-for-byte identical between J040 and J060, although the maps move by 0xA4.

| Descriptor | J040 map address | J060 map address |
|---|---|---|
| `0x102B0` | `0x10D4C` | `0x10DF0` |
| `0x102C4` | `0x10E4C` | `0x10EF0` |
| `0x102D8` | `0x10F4C` | `0x10FF0` |
| `0x102EC` | `0x110E2` | `0x11186` |
| `0x10300` | `0x111E2` | `0x11286` |
| `0x10314` | `0x112E2` | `0x11386` |

The three positive tables have identical rows at 4000 and 8000 on the second axis. If that is SOC, their output is flat between 40% and 80% at a given temperature. The negative tables taper towards zero on the high end of that axis, consistent with reducing allowed charging near full. These are provisional physical labels. Temperature was not verified in these logs, and the tables' output units and selection at the observed events remain open. The three positive tables give no mechanism for a higher table output from 45% to 75% alone. Other routines and the PCM can still use SOC for eligibility. The shared maps also give no evidence that updating to J060 would directly raise the normal assist ceiling.

## Priorities

1. **Baseline battery software and condition.** Verify J060 availability for the actual car and assess the pending P0A7F and loaded voltage sag. Then repeat the same pulls. Improvement would mean more repeatable assist or reduced voltage sag and fewer SOC corrections before any claim of higher programmed output.
2. **Trace the PCM transition for electric cruising.** Replicate the 10:30 and 10:54 cases. Compare actual fuel cut or injector pulse width, cylinder idle if available, pedal, road and crank speed, gear/CVT ratio, battery temperature and requested/actual/available torque. Keep SOC, slope and warm-up comparable. Those events are better starting points for mapping PCM cruise logic than the strongest acceleration.
3. **Find the active clamp for peak assist.** Use matched accelerations at several motor speeds and loaded voltages. The 10 kW event shows a ceiling was reached. It does not establish which limit generated it or whether the hardware can safely exceed it.

## Sources

- [Earlier CAN review and signal map](../drive-logs-2026-12-01/)
- [Earlier firmware comparison](firmware-comparison.md)
- [Honda bulletin 14-064](https://static.nhtsa.gov/odi/tsbs/2014/MC-10118170-9999.pdf)
- [Japanese-market workshop update including J040 to J060](https://auto56.pro/blog/obnovlenie-po-honda-pgm-fi-cvt-ima/)
- [Public Honda calibration archive used for J040 and J060](https://github.com/bouletmarc/HondaCalibFiles)
