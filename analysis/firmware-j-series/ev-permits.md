# ZE2 PCM EV-drive / cylinder-idle permits (SH7058, base 0x8000, 3090 addresses)

Confidence: **V** = read from the code; **I** = inferred; **?** = unresolved.
Scripts are in scripts/ev (dis.sh, cal.py, regsim.py, gbrctx.py, tab.py, storescan.py, episodes.py, exits.py, onset.py, around.py). Intermediate files are in /tmp/in2/work_ev.

## 1. Permit tables

| Flag | Writer | Inputs | Cal thresholds | Interpretation | Conf |
|---|---|---|---|---|---|
| 7136 | 0x585C0–585FC | 71EE, 7153, 71EA (= 71D9 ISC state, 0x5B40C), 723D; timer 7BE4 | DE3A = 400 ticks | Idle-speed-control is not active, or the hold timer has run out. Not demand-related. | V |
| 7137 (master) | 0x5854C | 70D1 & 70D4 (start/run), ECT 45F2, 713E→713F | DE42 = 600 (ECT); DE5C delay table = 0 | Engine is warm and running. 713F clears at once when 713E drops. Forced states: 77AF\|77B3 or 70F4 = 32 → 4; 5686 ∈ {0,1} or 70F4 = 16 → 0 (test modes). | V |
| 7138 | 0x585xx | rpm 4832 | DE3C = 3200 enter / DE3E = 3000 stay | Upper rpm limit | V |
| 7139 | 0x570AA (GBR 7123) | 6CAF == 0x80 (F-CAN 0x161 B4); VSS 48B0 (km/h, writer 0x48B80); 713A; 7888 | DE68–DE72 = 25/22, 18/15, 15/12 (enter/stay, mode-dependent) | Vehicle speed window, with a 0x161 status gate (VSA/body ready) | V logic / I meaning |
| 713A | same | 592C | DE74 = 1 / DE76 = −150 | Hysteresis on the commanded motor torque 592C | V |
| 713B | 0x5BEE0 | 4D92/4D96 base rpm, VSS idle tables 1068C/10698, 70EA tables, 6CC5 | DE7C–DE8E; DE78/DE7A = 1600/1200 when 6CC5 | rpm floor, about 950–1050 at highway speed | V |
| 713C | 0x5885C | rpm vs table DEA0(ECT) (x 760/1050, y 900/2000); 7155; 48BA (= MAP-derived − baro, ≥ 0); 7152 | DE96 = 98; DE98 = 20 (reload); DE9A = 50 ticks qualify | Intake-pressure / load inhibit. Must hold for 50 ticks; drops immediately when the condition fails. | V logic / I scaling |
| 713D | 0x588xx | 4B52 (writer 0x54C40–54E80 = max(model, ECT, 45DC)) | DEAC = 3000; DEAE = 2500 when 715A == 4 | Modelled catalyst/exhaust temperature in 0.1 °C | V / I |
| 7140 | 0x584A0 | 48B2 Δspeed, 483A Δrpm, 714F | DEC0 = −5, DEB8 = −300, DEC4 = 200 (hold) | Hard-deceleration inhibit. 7141 (728A) is disabled. | V |
| 7142 | 0x59438 (GBR 70D4) | counter 4C34, 715A | DED8 = 480; +DEDE = 1 per tick; −DEDC = 8 per tick; clears < DEDA = 1 | Time limit on cylinder idle | V |
| 7143 | 0x5904C | 43-flag list at 0x2160C (via 0x8CB0); APP range faults 6DC6/6DC7 (per 6DC8); 6E4A & 6E4B | – | Fault OR | V |
| 74BE | 0x713E8 | 7144, 713F, 71EE, B0B8, ECT, rpm, flag pairs 7271/7276, 7652/7653, 71A9/71AB, 735A/735F | 15CF0 = 690 (ECT); 16036 = 1200 (rpm) | Valve-pause actuator permit (follows 7144 and 713F) | V |
| 78E7 | 0x88374 (GBR 5780) | 7939 = !(6D78\|78B7\|7892) (0x89DE6); 7948; 7802/78E8; 5842 = sat(58D8 + 594E) | 58D8 = table 1AE3C(rpm), −207…−665; threshold 58DE = baro interpolation (1AD70/72 = 7600/3900) of 1AE60/1AE6C vs rpm; hysteresis 1946E = 375 | The IMA must be available and able to absorb regen/friction torque (lower motor window 594E is negative enough) | V / I |
| 6BCA | **not found** (only the init clear at 0x24784) | read at 0x587FC; packed with 6B46/70CA/6BCB at 0x3A254/0x3A616 | – | Probably a switch input (shift position or similar). 6BCB inhibits regen modes (0x85246). | ? |
| 6CD3 | decoder 0x3C368 (F-CAN 0x1AA B2 bits 1:0) | must equal 1 | – | VSA/brake-system status; also selects the 58B8 floor (1 → 4538, 2 → table 19E38) | V decode / I meaning |
| 6CC5 | decoder 0x3C306 (F-CAN 0x1A4 B3 b6; fail-safe 1) | – | DE78/DE7A | Raises the rpm floor | V |
| 45BA | 0x3B5A8 and others (GBR 44B4) | baro ADC | 4390 (≈ 58.5 kPa) | Barometric pressure in 0.1 mmHg (×101325/760 at 0x4C46E). Altitude limit. | I (strong) |
| 4B52 | 0x54C40–54E80 | model table, ECT, 45DC | – | Catalyst temperature model | I |
| 592C | 0x87AEC | see section 3 | 573A/5738 clamp; step 5826 (rpm tables 19138…) | Final motor torque command, 0.02 Nm | V |

## 2. CAN mapping (V)

- **F-CAN TX:** 136, 13A, 13F, 40C, 6C1, 17C, 320, 324, 384, 385, 3D7, 454, 465, 1CF, 1DC.
- **F-CAN RX:** 1A4, 1AA, 1D0, 21E, 294, 221, 164, 161, 191, 143, 166.
- **0x158 is not sent or received by this PCM.**
- **I-CAN TX:** 115, 17D, 318, 12F, 14B, 14D, 173, 383, 24F.
- Registration routines:
  - F-CAN 0x3901C (r4 = 0 RX, r4 = 2 TX).
  - I-CAN 0x394D0.
  - Checksum 0x3BF4A.

Signal mapping:

- **F-CAN 0x13A** (0x3C9E6):
  - B1 = 4666 × 255 / 10000, where 4666 is the processed pedal in 0.01 %.
  - The pedal is processed at 0x3F5F8. APP-A 44C4 = AN0 >> 6; APP-B 44C6 = AN16 >> 6.
- **F-CAN 0x17C** (~0x3CE0C):
  - B2B3 = min(rpm, 10000).
  - B4 = bits of 7803, 79F9, B04A, 7A6E, 79FA, 79DD, 79E2, and 6B46 (brake switch) at b0.
  - B6: b7 = 7987, b6 = 7988.
- **I-CAN 0x12F** (0x4DB1E; sent when (48C4 & 0xF000) == 0x2000):
  - B0B1 = 58AC.
  - B2B3 = 58B2, the total torque demand. It is sat(58B4 + 58B6) = engine part (58CA) + motor assist (clamp(58F2, 0, 32767) when 78EC is set).
  - B6 = APP-B raw / 4. At rest it reads 24.
- **I-CAN 0x13D RX** (0x3E8E4):
  - B0B1 → 462C (echoes 12F B2B3).
  - B2B3 → 4630.
  - B4: b7 → 6D49, b6 → 6D48, **b5 → 6D46**, b4 → 6D4A, b3 → 6D47, b2 → 6D4D, b1 → 6D4F, b0 → 6D4E.
  - B5B6 → 462E (CVT torque limit; 8750 in the log).
  - B7 b7 → 6D4B.

## 3. How 592C is computed (0x87AEC, V)

1. **Demand:** 58B2 = engine part + motor assist (sent in 0x12F).
2. **58B8** (0x88A26) is 58B2 with three adjustments:
   - limited by the CVT echo 462C when 6D4B is set;
   - floored by 4538 or table 19E38, selected by 6CD3;
   - clamped to 58DE/58DC … 462E.
3. **5904** = sat(58B8 − 58B2).
4. **58F2** (0x88826) = min(max(58E4, 5900, 58F6, 58FC), 58F0). These are the motor assist/regen candidates.
5. **5906** (default path):
   - when 58F2 > 0: clamp(max(58F2 + 5904, 0), 594E, 594C);
   - otherwise: 58F2.
   - Variants: 7902 → clamp(58B8 − 58E2, 5968, 596A); 78E4 → 5942.
6. **592A** = 5906 (or 58F2, depending on mode).
7. **592C** = clamp(rate-limit from 5942 toward 592A with step 5826 (rpm tables 19138…), 573A, 5738).
8. The engine torque target is 58E0 = 58B8 − 5908.

The motor window 594E/594C (0x89760, 0x89944) comes from the MCM 0x169 limits (463E/4640), motor rpm 4628, pack voltage 462A, and 5724/572A.

## 4. CVT image: 0x13D B4 bit5 (V)

- The builder runs under GBR 8AE2 (ldc at 0x2C3BE); the pack code is at 0x2CCCA–0x2CD7E.
- It packs with 0x63040: r4 = 90BE → b7, r5 = 90BA → b6, **r6 = 90B6 → b5**, r7 = 8B7E → b4, then 8B7D, 8CCF, 8CD1, 8CD0.
- The whole byte is forced to 0 when 8BAD | 8BB2 (fault flags).
- 90B6 is bit 3 of byte 8AB3, decoded at 0x4DFF8. 8AB3 is the range-selector code (it is compared with 90C6 and used as a map axis).
- Bit5 is therefore a **range-position flag (most likely D range)** [I].
- It is **not** a demand-driven request. In the log, B4 = 0x20 during all driving, so 6D46 = 1 throughout.

## 5. Log cross-check (/tmp/ana/g1.pkl = g1b.pkl, I-CAN, 690 s, 31 fuel-cut episodes; can1.pkl)

- **Ruled out by the log:**
  - 13D B4 is constant at 0x20, so the CVT bit5 does not cause exits.
  - MCM frames 141/169/179/261 do not change at exits, so the motor window (78E7/594E) is not a likely trigger.
  - r115 (5942) stays positive, so 713A holds.
- **rpm** during EV drive is about 1100–1170, above the about 1000 floor (713B). The floor is not the trigger.
- **Exit onset** (0x173 D1 bit6) coincides within 10–20 ms with two things:
  - APP-B raw (0x12F B6) reaching **about 35–36** (0.69–0.71 V; rest is 24);
  - a step in 0x12F B2B3.
- **Torque demand at onset is scattered:** B2B3 = 1254 … 2513. B2B3 = 1912 was held for 4 s with no exit. So the exit is **not a fixed torque-demand threshold**; it behaves like a pedal-position threshold.
- Fuel returns 0.1–0.35 s after the onset.
- One outlier exit at 329.88 s had APP = 33 (possibly the 7140, 7142 or 713C path).

## 6. Conclusions: ranked demand-driven exit candidates

1. **(Most likely, ?) A pedal-position comparison not yet located.** 6BCA (writer not found, read inside the permit chain at 0x587FC) is the prime suspect. Another candidate is a path using 4666 or APP that the GBR/constant-propagation scans missed.
   - The log signature is APP-B ≈ 35–36 counts, about 12 counts (≈ 0.23 V) above rest. In 4666 terms that is roughly 8–10 % pedal [I].
   - None of the verified 7137 terms reads 4666 or 58B2 directly.
2. **78E7 regen-capability window (594E vs 58DE)** through the 58B2 → 58B8 → 5906 chain. This is possible in principle, but the unchanged MCM limits in the log argue against it.
3. **713C (48BA intake pressure ≥ 98, or rpm above table DEA0).** Opening the throttle raises MAP. This is plausible for slower exits, but it needs 50 ticks to qualify while dropping is immediate, so it is consistent only if the drop happens at the pedal step.
4. **6CD3 / 6CC5 (VSA F-CAN 0x1AA / 0x1A4)** – external; not visible in the I-CAN log.
5. **7142 time limit (480 counts)** – this would explain the long-duration outlier, not pedal-step exits.
6. **7140 deceleration** – the opposite direction; not a demand exit.

## 7. Calibration levers (file offsets in the 3090 image)

| Lever | Cal | Current value | Effect |
|---|---|---|---|
| Speed window | DE68–DE72 | 25/22, 18/15, 15/12 | Lower EV entry speed |
| 713A hysteresis | DE74 / DE76 | 1 / −150 | Motor-torque gate |
| rpm ceiling | DE3C / DE3E | 3200 / 3000 | |
| rpm floors | DE7C–DE8E, DE78/DE7A; VSS idle tables 1068C/10698 | ~950–1050 | |
| ECT minimum | DE42 | 600 | Warm-up requirement |
| Catalyst temperature | DEAC / DEAE | 3000 / 2500 | |
| Load / MAP | DE96, DEA0/DE92 table, DE9A | 98; 900/2000; 50 | Most likely demand-related lever after the pedal path |
| Time limit | DED8 / DEDC | 480 / 8 | EV duration |
| Deceleration inhibit | DEC0 / DEB8 / DEC4 | −5 / −300 / 200 | |
| Valve pause | 15CF0 / 16036 | 690 / 1200 | |
| Regen window | 1946E, 1AE3C, 1AE60, 1AE6C, 1AD70/72 | – | |
| ISC hold | DE3A | 400 | |

**Unresolved:**
- The 6BCA writer (it is probably written by an indexed or pointer store not covered by the scans).
- The exact routine that compares pedal position for the about 35-count exit.
- Next step: trace the readers of 4666/44C6 under every GBR context, and log 0x13A B1 (F-CAN) together with 0x12F B6 to convert the exit point to % pedal.
