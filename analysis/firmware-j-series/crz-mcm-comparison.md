# CR-Z MCM software against the Insight's (1 Jan 2027)

The spare bench MCM reports battery ECU (BECM) `1K101-RTW-J140` and motor ECU (DMCM) `1K001-RTW-J120`, the NiMH CR-Z.
This compares those two stock images with the Insight's. It was read from code only; nothing was run on a bench or car.
Loading software into an MCM is not covered.

**Result:** the power limits that matter are the same. Insight software would not give more power or a wider battery voltage range.

Compared against:

- **BECM:** J060 (main reference, labelled), J550 and J630.
- **DMCM:** J040 (main reference, the 1 Dec log fits it best) and J540.
- The versions in J's car have not been read.

Tags: **V** = read in both images. **I** = inferred.

## 1. Battery limits (BECM)

75 labelled calibration values are identical, 3 differ. All three charge power maps are identical.

| Item | Insight J060 | CR-Z J140 | |
|---|---|---|---|
| Pack voltage limits | 84.0 / 134.4 V | same | V |
| Block voltage limits (12 cells) | maps up to 19.00 V | same | V |
| Cells, blocks, temperature sensors | 84, 7, 3 | same | V |
| State of charge scale | 3.25 Ah | same | V |
| Full / empty marks, high-charge forced discharge | 75 / 25 %, 74 to 70 % | same | V |
| Discharge, peak | 13.0 kW | same | V |
| Discharge, second stage | 12.0 kW (J550, J630: 12.2 kW) | **11.6 kW** | V |
| Discharge, continuous, 25-45 °C | 9.5 kW | same | V |
| Discharge, continuous, 0 °C | 3.7 kW | **3.3 kW** | V |
| Discharge, continuous, -20 °C | 0.9 kW | **0.5 kW** | V |
| Charge, peak / second / continuous | -10.7 / -10.0 / -8.7 kW | same | V |
| Overheat floor, discharge peak and second | 7.0 kW | **6.0 kW** | V |
| Overheat floor, charge peak and second / continuous | -7.0 / -4.0 kW | **-6.0 / -3.0 kW** | V |
| Battery power cap while cranking (mode `0x21`) | none found | **4.4 to 7.5 kW, by temperature and discharge limit** | V |
| Battery fan tables | Insight values | CR-Z values | V |

- Power rows are at 40 % charge or more. The overheat floors are where the cut above 45 °C stops.
- The cranking cap is at J140 `0x1E87C`. J630 has the same kind of cap with slightly different cold values.
- J550 cuts harder than both at 50 °C and above: 1.2 kW continuous, against 5.35 kW.

## 2. Motor limits (DMCM)

38 labelled values and 12 maps are identical to J040. One labelled value differs.

| Item | Insight J040 | CR-Z J120 | |
|---|---|---|---|
| Torque limit | ±100 Nm | same | V |
| Assist map | 10 kW peak | same, value for value | V |
| Regen map | -14 kW peak | same, value for value | V |
| Current tables, voltage angle limits | | same | V |
| Undervoltage cut | 73.8 to 50 V | same | V |
| Voltage scaling | 65.0 per count, +10 V | same | V |
| Overspeed: torque starts to fall | 6400 rpm | **6544 rpm** | V |
| Overspeed: trip / release | 6800 / 6700 rpm | **7000 / 6900 rpm** | V |
| Assist also limited by the battery ECU's figure | no | **yes** | V |

- **Battery figure:** J120 (`0x51E78`) limits assist to the BECM's figure times an efficiency map (`0x18BE0`, 29 % at 100 rpm, 92 % at
  2000 rpm). J140 sends 13 kW outside cranking, which is above the 10 kW map, so it only acts while cranking.
- **J540 is different from both:** its assist map has an extra row at 105 V, so it gives up to 10 kW at lower voltage than J040 or J120.
- **Shared code:** CR-Z `1K001-RTW-D520` and Insight `1K001-RBJ-J530` differ by 46 bytes in 442,368. Those are the two overspeed
  settings, option flags and the ID block.

## 3. CAN messages

| Message | Result | |
|---|---|---|
| `0x169`, `0x231`, `0x261`, `0x307`, `0x166` (sent by BECM) | same code and byte layout as J060 | V |
| `0x179` | same layout, one extra flag bit | V |
| `0x111`, `0x141`, `0x143` (from DMCM) | same IDs, lengths and scaling | V |
| `0x19C` (DMCM to BECM only) | same ID, small flag differences | V |
| `0x115` from the PCM | same mode and torque. Byte 5: J140 reads bit 2, J060 reads bit 5. J550 and J630 read it as J140 does | V |
| `0x17D` from the PCM | J140 reads three more flag bits than J060. J550 reads the same ones | V |
| `0x191` (F-CAN) | J140 and J060 read byte 2 bits 5 and 0. J550 and J630 read bits 7 and 6 | V |
| `0x231`, `0x318` | J550 and J630 carry extra flag bits that J140 and J060 do not | V |

The meaning of those flag bits is unknown. On paper the CR-Z MCM speaks the same CAN language as the early Insight one.

## 4. The two processors must match

The private serial link between the two processors is not the same in every version.

| BECM | Bytes 40-44 to the DMCM | |
|---|---|---|
| J060 | flags only, the rest zero | V |
| CR-Z J140 | flags and discharge figure, charge bytes zero | V |
| J550, J630 | flags, discharge and charge figures, plus `0x169` | V |

- CR-Z DMCM with BECM J060: the DMCM would read a discharge figure of zero and probably give no assist (I).
- Insight DMCM J540 with the CR-Z BECM: the charge figure would be zero, so regen is at risk (I).
- So changing only one of the two is a bad idea, and any change has to be a matched pair.

## 5. What it means

- **Swapping CR-Z for Insight software gains almost nothing:** 0.4 kW in one discharge stage, a little more in the cold, and a higher
  overheat floor. Assist, regen, torque and voltage limits do not move.
- **The Captur pack needs the same changes on either.** The 84 / 134.4 V limits, cell count and 3.25 Ah scale are equal.
- **The spare is a fair bench stand-in for the Insight MCM** for reading, CAN and limit work.
- **Not known:** whether it runs in the Insight as it is. That also depends on the PCM's checks and stored values such as the resolver
  offset, which are not in these files.

## 6. Method

- `scripts/mcm/compare_cal.py` pairs calibration values and maps.
- Code was compared function by function, ignoring addresses. J140 against J630: 1454 of 1508 functions identical.
- Not compared by meaning: the DMCM drive-mode and motor-control code, fault-code tables, and the 12 V and fan settings.
- The CR-Z files are from the HondaCalibFiles set and are not in this repo.
