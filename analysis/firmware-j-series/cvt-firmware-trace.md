# Honda Insight ZE2 CVT firmware trace

22 December 2026 · 2010 Japanese-market Insight ZE2 CVT · Input torque, pulley control and diagnostics

## Findings

- The CVT builds a **signed shaft-torque estimate** from its engine model and one of two motor torque signals. It chooses the signal with the larger magnitude, keeps the sign and applies a speed-indexed margin to the **motor contribution**. The estimate is available before actual motor torque catches up with a larger request.
- The CVT separately broadcasts a **total demand ceiling to PGM-FI**. In the recorded drive, all 414 frames with the lower value, 5250, occurred in reverse. The same value is available through another firmware branch, so its value alone cannot identify the control state.
- The input-torque estimate reaches a bounded control calculation. The trace identifies intermediate words, a gain and offset, lookup tables, and further scaling and filtering. The physical units and assignment of the final outputs to the drive pulley, driven pulley and start-clutch solenoids remain open. The firmware and logs do not establish a maximum belt torque or a pressure-versus-torque curve.
- The code contains **speed-error monitoring apart from the input-torque estimate**. I found a path that selects the `P1890` CVT speed-control code. A slip-specific feedback loop and its response have yet to be identified.

## Scope and evidence

The main image is decoded `37806-RBJ-3150`, CVT diagnostic address `0x1D`, with 491,520 bytes mapped from CPU address `0x8000`. The repository identifies this family as SH7055. The available `3090` comparison differs by 20 bytes, all at CPU addresses below `0x1AE00`. I used its existing SuperH listing, checked the relevant instruction bytes and read the tables from the target image. I also inspected the paired PGM-FI `3150` torque clamp, sampled earlier JDM CVT builds for relocated code and checked the original IMA-CAN and F-CAN CSVs from the 1 December drives. The car’s installed CVT Program ID has yet to be confirmed.

Memory addresses in this report are CPU addresses. RAM words are written as full `0xFFFFxxxx` addresses where practical. B0 is the first CAN payload byte. The two vehicle recordings are separate runs. The F-CAN measurements below are observations from their own run.

| Decoded image | SHA-256 |
|---|---|
| CVT 3150 | `24aeafb69be5d967d15ba6182373dda93e31d253f840a183cac9913dbfa9c7cf` |
| CVT 3090 | `4c7ecc24cfe1ee0bf4f845f7acdcea8ca51da29f7100cbeca3e6fe090db406fb` |
| CVT J540 | `ed2e1044986b20154c54901254e48935f52a994b6cda69081b2964bd81286cee` |

[Repository CVT/PCM analysis](https://github.com/JacobsMess/Insight-ZE2-battery-swap-and-IMA-system-overhaul/blob/main/analysis/firmware-j-series/pcm-cvt.md) · [Drive captures and signal notes](https://github.com/JacobsMess/Insight-ZE2-battery-swap-and-IMA-system-overhaul/tree/main/analysis/drive-logs-2026-12-01)

## 1. Received torque and the input estimate

| IMA-CAN field | CVT RAM | Verified use |
|---|---|---|
| `0x115 B1:B2`, signed BE | `0xFFFF8080` | PCM-requested motor torque. The decoder at `0x27DD4` reads B1 and B2. SavvyCAN’s D2:D3 names those same bytes. |
| `0x141 B4:B5`, signed BE | `0xFFFF808A` | Actual motor torque. The decoder at `0x28086` also stores the positive and negative available torque separately at `0xFFFF808C` and `0xFFFF808E`. |
| `0x12F B2:B3`, signed BE | `0xFFFF8086` | PCM total-demand word. It is used separately in CVT arbitration, including `0x315E0–0x315EC` and the calculation at `0x5B176–0x5B1A6`. |
| `0x179 B0:B1` and `B2:B3` | `0xFFFF80A2` and `0xFFFF80A0` | The decoder stores these two battery-related words. The input-torque estimator traced here consumes neither word. Frame validity is handled separately. |

At `0x5C04C`, the two motor words are converted with signed integer arithmetic to `raw × 100 / 245` and stored at `0xFFFF8A46` and `0xFFFF8A48`. The divisor comes from the unsigned byte value of immediate `−11`, passed to the divide helper at `0x637B0`.

At `0x473AE–0x47438`, the larger-magnitude value wins, with equal magnitudes selecting the PCM request. The selected value is zero when `0xFFFF86C4` is zero. The normal path writes the signed result at `0xFFFF8666` and the margin term at `0xFFFF8668`. The `0x148A8` lookup supplies a gain of 627–5314 divided by 65,536, about 0.96–8.11%. If any of `0xFFFF8CBF`, `0xFFFF8C96` or `0xFFFF8DF8` is set, the code selects a fallback map at `0x14890` or `0x1489C` and zeroes the margin. The physical cause of each flag remains to be traced.

The engine model at `0xBB50` is a 16×16 lookup. At `0x2E700` it takes `0xFFFF86C4` and `0xFFFF8708` as inputs. The axes and call sites are consistent with speed and load. The model’s raw output spans −881 to +2714. Those are internal units. The routine saves the base engine result in `0xFFFF813A`, then computes the branch-dependent sum and saves it in `0xFFFF8138`. It adds the absolute margin for a nonnegative sum and subtracts it for a negative sum. The signed saturated result goes to `0xFFFF8136` at `0x2E796`.

```text
motor = signed value with greater magnitude, using internal units
base = corrected engine model + selected motor contribution
input estimate = saturate_s16(base + sign_for_margin(base) × abs(motor_margin))
```

`sign_for_margin` is +1 at zero. The engine-model correction depends on mode. One branch multiplies the engine model by a byte gain and subtracts `0xFFFF8A34`. The other adds the calibration at `0xB92C`. This explains why adding a fixed percentage to engine torque plus motor torque would give the wrong estimate.

## 2. Downstream control and the pressure question

### Gain, offset and intermediate words

The word at `0xFFFF8466` is a **Q14 multiplier**. The writer at `0x3F11E` selects 16,384 (1.000×) when `0xFFFF9170` is clear and the word at `0x151FA`, 29,262 (1.786×), when it is set. The store at `0x1D49E` belongs to an initialisation block. The value is used arithmetically by several routines. The related offset `0xFFFF8474` is itself calculated through the 8×8 lookup at `0x1060C` and written at `0x3F984`.

At `0x5A2B4`, the four immediate results are calculated by subtracting `0xFFFF8474`, multiplying by the Q14 gain and saturating to signed 16-bit.

| Input word | Destination | Write instruction |
|---|---|---|
| `0xFFFF8136` | `0xFFFF89B2` | `0x5A2F4` |
| `0xFFFF846E` | `0xFFFF89B4` | `0x5A30C` |
| `0xFFFF89D4` | `0xFFFF89B6` | `0x5A324` |
| `0xFFFF89D2` | `0xFFFF89B0` | `0x5A33C` |

`0xFFFF89AE` is the base pointer used in these stores. Its offset-zero word is written separately at `0x5A58E`, `0x5A5C4` and `0x5A5C8` while the routine processes a correction. The word at `0xFFFF89BA` is the output read immediately by the caller. Its calculation has different paths selected by flags and a calibration mode byte. The mode-dependent path at `0x5A530–0x5A5F6` uses lookup outputs, floors and limits. This is a stronger trace than treating the first signed result as the pressure command.

### Which limits can be demonstrated

| Location | Demonstrated bound or transformation |
|---|---|
| `0x5A2F0–0x5A2F4` | `89B2` is saturated to **−32,768…32,767**. This is a representation limit. |
| Lookup descriptor `0x19C40` | The raw input axis runs 0…20,000. The output reaches **400 at raw input 800** and stays at 400 on the rest of that table. This is a plateau in one branch of an intermediate calculation. |
| Lookup descriptors `0x19C4C` and `0x19C58` | Near-identity curves with a 200 minimum over their first points, extending to 20,000 and 21,400 respectively. They are distinct branches from the 400 plateau. |
| `0x4BBBC–0x4BBF4` | Caller reads `89BA`, floors it at **200** from `0x16158`, applies a product of mode-dependent factors, and stores an unsigned-saturated result at `0xFFFF8746`. |
| `0x59EDC` / `0x5A020` | `8746` is copied into `0xFFFF89A0` and enters mode-dependent filtering with separate coefficient blocks. |
| `0x4C914–0x4C92E` | A separate branch clamps `0xFFFFD692` between **1138 and 1770 raw** using `0xFFEE` and `0xFFF0`. Other writers and mode paths exist. |

The single-table plateau, integer saturation and conditional clamp all apply to their own variables. There is no verified conversion from them to kPa, solenoid current or maximum transmissible torque. I could not establish a single torque point at which the pulleys stop increasing clamping pressure. The service description identifies separate pulley-pressure solenoids and a ratio controller that varies the pressure between the drive and driven pulleys. The remaining firmware link is from these computed values to the final commands for the individual outputs. [ZE2 pulley-pressure and shift-control description](https://diagnostdata.com/honda/insight/ze2-2009-2011/remont/continuously-variable-transmission-cvt/pulley-pressure-controlshift-control/pulley-pressure-controlshift-control/)

## 3. Torque ceiling sent to PGM-FI

The TX builder for `0x13D` takes `0xFFFF8140` at `0x2CD80` and packs it into B5:B6. The main branch at `0x31648–0x3165C` selects 8750 from `0xBB64` when `0xFFFF9170` is clear and 5250 from `0xBB66` when it is set. The state writer at `0x51EF6` uses a qualified range/state decision. Its inputs include `0xFFFF90C0`, which comes from selector-derived bit 1 at `0x4DFD6–0x4DFDE`, plus other qualifiers. A separate branch at `0x43422–0x43428` writes 5250 from `0x129A2`.

| Range decoded from `0x13D B4` in the IMA-CAN log | 8750 | 5250 |
|---|---:|---:|
| D | 67,763 | 0 |
| P | 459 | 0 |
| N | 391 | 0 |
| R | 0 | 414 |

The 414 lower-limit samples form two contiguous runs of 240 and 174 frames. The independent `0x147` reverse flag agrees for 412 of 414 samples using the latest frame in capture order. The other two occur at entry boundaries, where the two messages arrive asynchronously. The evidence supports a reverse-range interpretation in this recording. It does not identify the circumstances that bring the separate fallback branch into use on the car.

PGM-FI decodes B5:B6 to `0xFFFF462E` at `0x3E96A` onward and uses it directly at `0x88B36–0x88B64` in the torque-demand clamp. The clamp operates on the PCM’s internal torque scale. Together with the established 0.02 Nm/bit scaling of the torque path, that supports **175 Nm and 105 Nm** as PCM demand ceilings. Those figures are neither a measured mechanical belt capacity nor a standalone motor allowance. With 121 Nm of engine torque at the same instant, there is 54 Nm of arithmetic headroom under the 175 Nm ceiling. The actual motor request is still governed by the other PCM, CVT and IMA bounds.

## 4. Pulley-speed feedback and CAN visibility

### Diagnostic behavior

The routine at `0x53A40` handles enable conditions and compares the absolute difference between words `0xFFFF8944` and `0xFFFF8188` at `0x53AFE–0x53B0C`. It uses counters and branch thresholds from the block at `0x17B34`. The code has separate qualify, reset and completion paths. At `0x53C58–0x53C60` it loads `0x1890` from the ROM DTC table into the diagnostic state when its conditions are satisfied. This gives a concrete firmware entry for the service manual’s drive-pulley speed-control monitor. I have not established its task period or all the physical signal names, so the counter thresholds should stay in ticks and raw units.

The ROM also contains `P1898` and `P1899` at `0x9C80` and `0x9C82`. Honda describes abnormal pulley-ratio tests for the corresponding pulley-pressure valve faults. Taken together, the code and service information establish speed and ratio supervision. They do not identify a continuous estimate of belt slip or demonstrate that a slip event increases the clamping force by a particular amount. [P1890 speed-control monitor](https://charm.li/Honda/2010/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P1890/Advanced%20Diagnostics/) · [P1898 pulley-ratio monitor](https://charm.li/Honda/2010/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P1898/Advanced%20Diagnostics/)

### F-CAN `0x161`

The CVT TX builder at `0x2C948–0x2C9E2` exposes three internal values. This provides new channels to align with HDS without assuming their physical labels.

| Field | Firmware source | Separate F-CAN drive |
|---|---|---|
| B0:B1, unsigned BE | `0xFFFF8736` | Variable. Retain raw. |
| B2:B3, unsigned BE | `0xFFFFD692` | **1260 in all 79,848 frames**. This channel cannot establish a scale from that drive. |
| B6, unsigned byte | `0xFFFF8738 × 16 / 1000`, then unsigned byte saturation | Variable. The conversion is verified. The physical units of `8738` remain open. |

## 5. Applicability to older JDM firmware

Masked instruction signatures locate the same broad control stages in older CVT builds. These are matching regions, so each older branch needs its own dataflow and calibration check. The earlier builds contain the same adjacent raw pair, 8750 and 5250.

| Region | 3150 / 3090 | J540 | 3050 |
|---|---|---|---|
| `0x115` decoder | `0x27DD4` | `0x26DD4` | `0x27918` |
| `0x141` decoder | `0x28086` | `0x27086` | `0x27BCA` |
| Motor magnitude selection | `0x473AE` | `0x45BF8` | Region at `0x46C72–0x46C74` |
| Engine-plus-motor estimate | `0x2E700` | `0x2D580` | `0x2E218` |
| Gain/offset processing | `0x5A2B4` | `0x57F24` | `0x59976` |
| Adjacent 8750 / 5250 constants | `0xBB64` | `0xB884` | `0xBAD0` |

## 6. Measurements that would settle the remaining questions

1. Record the installed **CVT and PGM-FI Program IDs** in HDS. This selects the binary and address map for the car.
2. Capture the HDS **A/T Data List** on the same clock as IMA-CAN and F-CAN. Prioritise **drive pulley rpm, driven pulley rpm and engine rpm**. Take target pulley speed or target ratio, CVT fluid temperature and any separately labelled pulley or start-clutch solenoid command that HDS exposes. Honda’s Insight road-test procedure explicitly lists both pulley speeds.
3. Compare light and moderate torque changes **at matched pulley ratios**, with `0x115`, `0x12F`, `0x13D`, `0x141`, `0x147`, `0x17D`, `0x158` and the three `0x161` fields. Drive/driven speed gives the actual pulley ratio. Engine speed relative to drive-pulley speed, and driven-pulley speed relative to road speed, add independent clues about where a speed discrepancy occurs. Capture target versus actual wherever available.
4. Separate commanded solenoid current or duty from measured oil pressure. Assign physical pressure and the onset of hydraulic saturation using service pressure measurements paired with the commands. CAN torque requests and pulley speeds alone cannot supply this calibration.

[Insight HDS road-test channels](https://charm.li/Honda/2012/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/Powertrain%20Management/Transmission%20Control%20Systems/Testing%20and%20Inspection/Initial%20Inspection%20and%20Diagnostic%20Overview/CVT%20Road%20Test/)
