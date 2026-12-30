# ZE2 PCM (37805-RBJ-3090-M1) – IMA torque request: modes, maps, limits

Tags: **[V]** = validated against the /tmp/ana logs. **[I]** = inferred from disassembly only.
Units:
- Torque is in 0.02 Nm/LSB (5000 = 100 Nm).
- Power is in W.
- SOC is in 0.01 %.
- rpm is engine rpm (5712) unless marked mrpm (motor, 4628).
- Speed is in km/h.

All addresses are for 3090. The 3150 and 3160 images contain the same code.

Map CSVs are in `maps (regenerate with scripts/maps/dump_all.py; not committed)tXXXXX.csv`; the full list of every lookup call is in `maps/index_all_lookups.csv` (208 tables).
- 1D CSVs: `x,y`.
- 2D CSVs: the first row is the x1 axis (r5), the first column is the x2 axis (r6).
- Gain tables: the value -32768 is u16 0x8000 = 1.0.

Scripts are in `scripts/maps`:
- `tables.py`: descriptor decoder.
- `dis2.py`: disassembler.
- `dump_all.py`: CSV dump.
- `validate.py`: log checks.

## 1. Lookup and math primitives [I]
**Lookup helpers**
- `0x8CE0` is the 1D lookup. Descriptor layout: b0 = n, b1 = type, @4 = x pointer, @8 = y pointer.
- `0x90B4` is the 2D lookup. Descriptor layout: n1, t1, n2, t2, data type, then @8 = x1, @12 = x2, @16 = data. The data is row-major, `data[i2*n1+i1]`.
- Type codes: 0x66 = s16, 0x02 = u16, 0x65 = s8, 0x01 = u8.

**Torque and efficiency helpers**
- `0x82F76(P,n,hi,lo)` converts power to torque: T = 477.46·P/n, giving T in 0.02 Nm from P in W and n in rpm. When n = 0 it returns hi or lo.
- `0x82E44(P,V,n)` maps battery power to shaft power through an efficiency map.
  - Voltage axis at 0x17014: 84/111.7/134 V.
  - Maps: 17E98/17EAC/17EC0, each rpm × P. **The battery-power axis (17E48) ends at −13000 and +14000 W and holds the end value beyond**, so raising the power caps alone gives nothing past that.

**The whole IMA loop is power-based.** Every target and limit is a power in W. It is turned into shaft power through the efficiency map, then into torque by P/n, then clamped.

## 2. Torque request modes (0x115 B0 = state 78D0, B1B2 = 5942) [V]
The state machine is at 0x8594A. The TX builder is at 0x4D840.

| 78D0 | Mode | Routine | Output word → 5942 | Log samples |
|---|---|---|---|---|
| 0x21 | engine start / crank | 8629E | 5824 (flag 78D4) = rpm-PI integrator 5814 | 237 |
| 0x22 | idle (engine running, stopped/creep) | 8629E | 57EE (flag 78D2) | 11812 |
| 0x23 | auto-stop | 8629E/86944 | 0, or 57FA when 78E2 (spin-down brake) | 6551 |
| 0x40 | drive (all driving, **including EV / fuel-cut assist and decel regen**) | 87AEC | 592C (flag 78D3) | 50401 |

Selector inputs:
- 78BA = enable.
- 78C0 → 0x21.
- 78C6 → 0x40.
- 78BE → 0x23.

**EV mode has no separate request state.** It is state 0x40, with the assist path active while the fuel is cut. In the logs, positive torque during fuel cut has a median of 22 Nm and a maximum of 56.5 Nm. [V]

The manager is 0x89D86. Its calls in order:
- 8219C: hard limits.
- 848D6.
- 83696: battery power targets and caps.
- 84DA2: mode.
- 89654: torque windows.
- 87AEC: drive.
- 8629E: idle/start/stop.
- 82194, 8959A, 895B4.

### 2.1 0x21 Start [V]
- PI control on 5822 = 5820 − 4628 (motor rpm).
- Target 5820 = T(18BB8, 4A8A target idle):
  - x = 755/850/1050/1500
  - y = 950/1000/1150/1600 rpm
- Gains come from cal 1904C (768, 6554, 768, 0, 4096, 7680, 4096).
- The integrator 5814 is clamped to 580C/580E.
- Log: about 78–80 Nm at crank, decaying to about 15 Nm by 990 rpm.

### 2.2 0x22 Idle [V]
- 57EE = clamp(57EA + rpm-PI 57E0).
- 57EA = 82F76(82E44(57A0 − 57E8)), where 57E8 is the filtered accessory power (572A).
- PI gains: 18CB8/18CA0/18CC4/18CAC, effectively constant 1049/66/131/33.
- 57A0 is the idle charge target, written at 83B0A:
  - SOC-band table at 183C8..: −820/−420/−650/−700/−700/−1000 W.
  - Band thresholds: 3000/2501 and 4200/3900.
  - At standstill it comes from T(183AC, rpm) instead.
- Log: battery power is about 0 W at SOC 30–39 %, about −120 W at 25–30 %, and +470 W at 50–70 %. At high SOC the motor carries the DC-DC load.

### 2.3 0x23 Auto-stop [V]
78E2 = 1 when all of the following hold:
- motor rpm is between 150/200 and 1000/1100 (cal 18B8C+2..+8);
- 6D4E is set (0x13D B4 b0);
- 6D72 is clear (0x169 B6 b1).

The output is then 57FA (written at 86944). Log: −37 Nm spin-down brake below about 630 rpm. The 57FA formula is not fully traced. [I]

### 2.4 0x40 Drive (87AEC, GBR 5738)
Order of calls:
1. 88FA4: friction/pumping torques.
   - 58D8/58DC/58DE vs rpm.
   - Tables 1AE3C, 1AE48/54/60/6C.
   - Baro blend 1AD6C.
2. 88B84: driver demand.
3. 88374: assist candidates.
4. 88A26: 58B2.

**Motor demand 5906** [I, structure; outputs V]:

| Condition | 5906 =
|---|---|
| 7902 (=7909\|790A, VSA/torque-down path, gated on 6CD3) | clamp(58B8 − 58E2, 596A, 5968) |
| else 7906 (decel/brake regen) | clamp(5926 + 5904, 594E, 594C) |
| else !78EC (no assist permitted) | 5984 (power-based charge) |
| else (assist) | clamp(58F2 + 5904, 594E, 594C) |

- Source code 7916: 0x10 = regen, 0x30 = charge, 0x21–0x24 / 0x41–0x44 = assist candidate.
- **Output: 592C = clamp(filter(5942 → 592A, gain 5826/65536, accumulator 43E4), 573A, 5738).** The filter is the ramp/rate limit (§5).

## 3. Driver demand 58B2 and the engine/motor split [I]
- **58B2 = sat(58B4 + 58B6)** is the total crank torque request.
  - When assist (78EC): 58B4 = 58CA, the engine demand, and 58B6 = clamp(58F2, 0, 32767), the motor assist.
  - When regen (7906): 58B4 = 58C8 and 58B6 = 5926.
- **58CA = sat(58D4 + 58C6)**.
  - **58D4** blends 58CC with 58D2 by 4D36.
    - 58CC is the closed-pedal torque, T(1AB58, rpm): +50…−1783, i.e. +1…−36 Nm.
    - 58D2 is the pedal map family by rpm: axis 19E6E (500,700,…), pointer array 242F8, x = pedal 4D1E. With 71B8 the alternate set is used: axis 19E46 / array 242A8.
  - **58C6** = 58C4·58D6 >> 14, where 58C4 = 2D 1AD58 (rpm × 45C8).
- 4D1E = min(f(pedal 4CE0), T(ED0C, speed)).
- 58B8 = min(demand, 462E CVT input-torque limit), clamped between 58DE/58DC and 462E.
- **Engine target 58E0 = 58B8 − 5908.** The engine is asked for the total minus the motor share, so the split is **motor first, engine gets the rest**.

**Assist candidates (88374, GBR 5780).** Names of 2, 3 and 4 corrected 30 Dec 2026 from their enable conditions in 0x86D80; 3 was wrongly called WOT/high-rpm:
- 58F2 = 0 if !78EC.
- Otherwise 58F2 = min(max(enabled candidates), 58F0). The winner is stored in 790D (1..4).
- 58F0 = T(1B2CC, speed) × 594C.

| # | Candidate | Enable | Formula | Tag |
|---|---|---|---|---|
| 1 | 58E8 (cruise/base assist) | 78EE | 58EE·58EC·58EA/2^22, then blended with 5984 by pedal excess 58E4 = (4D50 − 584A)+ (1B250/1B274/1B280), clamped to ≤ 594C | V |
| 2 | 5900 (high load) | 78F9 | from 58FE = T(1B400) = 16000 and 5902 = T(1B40C) = 5000…520, compared with 5880 | I |
| 3 | 58F6 (quick-press burst) | 78F5: pedal rises by more than 200 (cal 198F2, 20000 = full) in one step, then for a time set by SOC (1994C, or 19958 on a steep climb at low SOC) | T(1B334, rpm) × T(1B340, speed); gates: 790E rpm > 700/500, 790F rpm ≥ 5700/5000, 7910 speed ≥ 160/150 | I |
| 4 | 58FC (launch assist) | 78F6: speed below 30 km/h (cal 1996A) and pedal load above T(speed, SOC) 19A00/19A14/19A28 | min(T 1B37C speed, T 1B370) × T(1B364, 4CC8) | I |

Candidate 58E8 inputs:
- 58EA = 2D map 1B2A0 or 1B28C (rpm × 4BC0 intake vacuum). The values are torque equal to about 1.5 kW at light load below 1700 rpm, and about 3 kW otherwise.
- 58EE = T(1B268/1B25C, SOC): 40 %→0, 45 %→.33, 55 %→.55, 70 %→.9, 75 %→1.0.
- 58EC = T(1B244, SOC error 5780), which is 1.0 in practice.
- Log check: 94 % of steady-cruise seconds at SOC > 70 % fall inside the predicted band. Above 2000 rpm the error is 0.2–0.4 Nm (12.56 logged vs 12.79 predicted).

**Assist permit 78EC** (written at 875E8) = !7211 & !71CD & 782E∉{0,1} & (78EE|78F9|78F5|78F6). [I]

## 4. Charge, regen and battery-power targets
**Charge 5984 (89B3E):**
- 5984 = 5988 + 5986.
- 5988 = torque(579C − 572A).
- 5986 = PI on 579C − 5724, with gains T(1BD50) = 1638 and T(1BD44) = 131, active when 78DC. [I]

**Battery power target 579C (83696/83D0A):**
- Filtered with gain 13107, then clamped to [5796, 5792], or to 463E when 7D3C.
- 781B selects the source: 1 → 572A; 3 → 578E; otherwise 0.
- 578E = 57A6 (drive) or 57A0 (idle). [I]

**57A6 cruise/decel charge (83DB0):**
- 57A6 = clamp(2D map × 57AA, T(1868C), 0).
  - Maps: 186C0/18698/186AC, rpm × vacuum, 0…−7300 W.
  - Floor 1868C: 0…−7300 W.
- 57AA = 57AC (0x8000/0x7333/0x4000/0 by flags) × T(186FC, baro) × T(18708, speed). The speed term is 0 below 10 km/h and 1 from 20 km/h.
- Active only below SOC 70/65 %.
- Overrides: 7895 → −2000, 7953 → −4000, 7949 → −2000, 7948 → 0 W. [I]

**Decel/brake regen 5926 (87602, GBR 572C; written at 888EC):**
- Power terms:
  - 590E: coast 1B644 (0 → −5500 W at 90 km/h); brake (6B46) 1B650 (to −8500 W). Both only when 48C4 ≠ 0.
  - 590C = T(1B638, 572C filtered accessory power): 0 to −2500 W at 2500 W of load. [V]
  - 590A = T(1B62C, rpm) when 7907 = 3.
  - 591E = 591A rate-limited to ±500 W. 591A = 2D 1BA58/1BA44/1BA6C/1BA30 (speed × 5722 brake pressure), down to −8200 W, plus the steep-descent table 1BA18, which needs no brake (see [torque-power-rpm-full-system.md](torque-power-rpm-full-system.md) §2.4.1).
- 5910 = sum of the terms.
- 5914 = 82F76(5910, rpm).
- 5916 = clamp(5914, max(594E, 1B704), 32767).
- 5926 = pedal blend (4D50/58A2) of 5916 and 58A6, clamped [594E, 594C].
- Log, fuel cut with pedal released: shaft power median −2.85 kW (p10 −6.3 kW); minimum −83.9 Nm. [V]

**Regen enable 7906** = drive & ((4D50 ≤ 58A2 & 71F1) | fuel cut 713F = 4 | 7907∈{3,4} | 7D76 | brake & !7802). [I]

## 5. Limits, windows and ramp on 0x115
**Hard torque ceiling/floor (8219C)** [V]:
- 575C = P/n of T(18250, mrpm), capped at 5000 (+100 Nm).
  - Table 18250: 4974/9215/10000/10000/8939/6996/6763/0 W at 500/1000/1500/3000/3500/6000/6200/6300 rpm.
- 5738 = 5758 = min(575C, 464A [0x261 B0B1], 4634 [0x141 max]).
- Floor:
  - 575E = P/n of T(1825C, mrpm), floor −5000. Table 1825C: −5236/−9215/−14000/−14000/−13118/−6996/−6471/0 W.
  - 575A = max(575E, 464C [0x261 B2B3], 4636 [0x141 min]).
  - In drive, 573A = max(573E low-rpm regen fade (18030–18084, 1809C, 180A8), 574C, 5750, 5756), floored at 5742.
- The ±5000 code cap (cal 1824C/1824E) is ±100 Nm.
- Log: the 0x141 max matches 575C, e.g. 89.7/89.8, 80.6/81.6, 69.3/69.6, 52.5/52.9, 45.1/46.0 Nm by rpm band.

**Battery power caps (83696)** [V for inputs, I for SOC fractions]:
- **Assist 5792** = min(13000 × f(SOC, speed), min(0x179 B2B3, 13000) [the 13000 cap at 0x83770], 0x169 B4B5).
  - f(SOC, speed) uses 18354 above 30 km/h (0 → 1.0 between 40 and 45 % SOC) and 18360 below 20 km/h (0 below 23 %, .385, then 1.0 at 30 %), interpolated over 20–30 km/h.
  - 783D = 5792 > 5800/5300 W.
- **Regen 5796** = max(−10700 × T(18380, SOC) filtered, −10700, 0x179 B0B1, 0x169 B2B3).
  - T(18380) is 1.0 up to 75 % SOC and 0 at 80 %.
  - The 0x179 B0B1 (4644) term is read at 0x83826. This corrects ev_permits.md.

**Torque windows (89654/89944)** [I]:
- 594C/594E = torque of (5792 or 5796 − 572A) through the efficiency map and P/n, plus a PI correction clamped to ±5000.
- 5968/596A use the same construction from 0x169 B4B5/B2B3 (463E/4640).

**Feedback words** [V]:
- 5724 = filtered 463C (0x169 B0B1, measured battery power).
- 572A = filtered 4648 (0x231 B4B5, DC-DC/accessory power, 0..2000 W).
- Validation: torque predicted from (0x169 B0B1 − 0x231 B4B5) through the efficiency map and P/n, compared with 0x115 over 2342 points:

  | Case | Mean error | Median abs error | Correlation |
  |---|---|---|---|
  | With the 0x231 term | 0.24 Nm | 0.56 Nm | 0.990 |
  | Without the 0x231 term | +4.6 Nm offset | — | — |

**Flags at 0x8A0C4 (GBR 7892)** [V logic, I units]:
- 794B = 0x179 B2B3 > 2000 W to enter, > 1500 W to stay (cal 1BCAE/1BCB0).
- 794C = speed above 5 km/h, or 3 km/h once set (cal 1BCB2/1BCB4).
- 7947 = 794B, pedal released and 794C clear. It forces the torque request to zero (0x895B4), so it acts only near standstill.
- 7953 is cleared when @(4,r12) ≥ r6. 7953 also forces 57A6 = −4000 W charge.
- An allowance below 2 kW does not block assist or EV. It only caps the power (0x83770).

**Ramp, gain 5826 per mode/rpm** [I; tables dumped]:

| Condition | Table | Values |
|---|---|---|
| 7907 = 1/2 | 19180 | 13763…31262 |
| 7907 = 4 | 1912C | 20..6 |
| 7D76 timer | 19138 | |
| 4836 | 1918C | |
| assist (78EC, 592C ≥ 0) | 19144 | 904/1638/4587/7628/10649 at 500/1000/3000/5000/7000 rpm, i.e. 1.4–16 % per step |
| assist (78EC, 592C < 0) | 19150 | |
| otherwise | 1915C/19168 | |

**Summary of how the CAN inputs feed in:**
- 0x169 gives the measured battery power and the battery's own caps.
- 0x179 gives the MCM's available assist and regen power.
- 0x231 gives the accessory load, which is subtracted.
- 0x141 and 0x261 are torque caps from the MCM.

## 6. Calibration levers
| Goal | PCM addresses | MCM side that must also rise |
|---|---|---|
| More assist torque | 18250 (W vs mrpm), ±5000 cap 1824C/1824E (needed above 100 Nm), 13000 W at 18338 (0x83770 cap), SOC fractions 18354/18360, cruise assist 1B2A0/1B28C, SOC gain 1B268/1B25C, 1B40C, 1B334/1B340, 58F0 1B2CC, efficiency maps 17E98.. | 0x141 B0B1 max, 0x261 B0B1, 0x169 B4B5, 0x179 B2B3 (>2000 W for permit 8A0C4) |
| More regen | 1825C, −10700 W at 18372, 18380 (SOC fade), 1B644/1B650, 1BA58/1BA6C/1BA44/1BA30, floor 1B704, low-rpm fade 18078/18084.., 186C0 family + 1868C | 0x141 min, 0x261 B2B3, 0x169 B2B3, 0x179 B0B1 |
| Earlier/faster assist response | 19144/19150 ramp gains | – |

The 0x261 cap is a constant ±100 Nm in the logs. The 0x169 and 0x179 values in the logs are 8.1–11.5 kW and −7.0…−8.6 kW. The current assist limit is therefore the power caps, not the PCM's 13000 W. [V]

## 7. Open items
- The unit of 5722/4608. It is the brake pressure word from F-CAN 0x1AA [V source, I meaning]; 5722 is 4608 less a zero learned while driving off the brake.
- The 6CD3 → 7902 VSA path.
- Units of 4D50/584A.
- The exact mapping of idle SOC bands to 57A2.
- The 57FA formula.
- Candidates 5900 (high load) and 58FC (launch) were never the winner in the logs, so neither is checked against the car.
- The logs contain no vehicle speed or pedal channel; APP is approximated from 0x12F B6.
