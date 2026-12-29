# ZE2 PCM (37805-RBJ-3090, SH7058, base 0x8000): EV cruise, the complete picture

Confidence tags: **V** = read from the code; **I** = inferred (meaning, units or a value that was not traced to the end); **?** = unresolved.
The code applies unchanged to 3150 and 3160 (§5 lists where those two differ). **The calibration does not:** 3150 and 3160 have different values in table 1BE80 (§1.2).
Scripts are in `scripts/ev2`. Disassembly extracts (`d_*.txt`), the access table `acc.tsv` and the episode CSVs are in `/tmp/in2/work_ev2`.
This report builds on `/tmp/in2/out/ev_permits.md` and `pcm_cvt.md` §3.2 and corrects them in places (§7).

---

## 0. Summary

- **Pedal-based exit (new, V for the logic).** The permit `78E7` (0x88374), which is one of the AND terms of the master permit `7137`, contains this term:

  `NOT( 7802 pedal-pressed  AND  78E8 request-above-EV-budget )`

  - `7802` (0x8219C): set when the pedal word `4668` ≥ 40 (cal 16F78). Cleared only when `4668` = 0, i.e. the pedal is fully released.
  - `78E8` (0x86D26): set when `4D1E` > `5830`, and cleared when `4D1E` < `5832`.
    - `4D1E` is the driver's requested engine load. The chain is pedal → map E910/E8FC(pedal, speed) → E7E0 → blend ED18 with the idle-control load.
    - `5830` is the load the engine would need to make the **EV torque budget `598A` plus engine friction `58D8`** at the current rpm. It is read from 20 rpm-banded torque→load tables, 0x1937C…0x19460.
    - `5832` is the same calculation with 500 (10 Nm) less torque. This 10 Nm is the hysteresis.
  - **EV torque budget:** `598A` = min( clamp( P_allow × 9.549 / rpm, 0, `5738` ), `594C` ).
    - P_allow normally comes from **table 1BE80(vehicle speed, SOC)**, in W. In 3090: 2750 W up to 60 km/h and 3000 W from 70 km/h. In 3150/3160: 3500/5000/5300/6000 W at 10–40 km/h, then 3000 W; the 80 % SOC row is 7000 W from 40 km/h.
    - A second table, **1BE6C**, gives 3000 W at SOC ≤ 60 %, 6000 W at 70 % and 8000 W at 80 % at every speed. It is used only when `781C` is set (SOC > 70 %, released at 65 %) and `7823` > 8 (the CVT's slope signal shows a clear downhill). (Corrected 28 Dec 2026: the two were swapped here. Code: 0x89816–0x89840.)
    - `5738` is the motor-command maximum and `594C` is the upper motor window.
  - So **EV ends when the pedal asks for more engine-equivalent torque than the motor's EV power budget can supply at the current rpm.** At a given rpm that amounts to a pedal threshold. It moves with SOC (through the table) and with speed (through the pedal maps, which give more output per pedal above 60–80 km/h). There is **no upper speed limit** anywhere in the EV permits.
- **Entry:**
  - EV starts as a deceleration fuel cut. The pedal is normally at rest, which clears `7802` and therefore `78E8`'s effect.
  - All permits must hold for **45 ticks = 0.45 s** (cal DEB0).
  - After the previous cut there is a **100-tick (1.0 s) re-entry lockout** (cal DEB2).
  - The VCM state machine (0x59138) then puts every cylinder into idle (`715A` = 4, `7154`).
- **Log check:**
  - **Matches the model:** exits happen with the pedal pressed, at a fairly consistent APP-B of 33–38 counts (rest 24). Re-entry happens only after the pedal is released.
  - **SOC:** the exit point does not scale with SOC. That fits 1BE80, the normal table, which does not depend on SOC in 3090 and only above 70 % in 3150.
  - **Exact threshold:** it cannot be computed without the live values of `4CE0`, `594C` and `781C`. See §4.
- **Checksum (V for the property):** every RWD image (all 17 in `/tmp/in2/bin`) has a **byte sum ≡ 0 (mod 256)**. Byte **0x8400** is a per-version balance byte: 0x81 in 3090, 0x74 in 3150, 0x6E in 3160 [I that this is the intended slot]. No checksum routine was found in the application image, so it is probably in the boot block (0x0000–0x7FFF, not in these files) or done by the flasher [I].
- **Still unresolved:**
  - (resolved 29 Dec 2026) `6BCA` = brake booster vacuum OK, written in 0x3A6A0; see §5;
  - the source of `5984`;
  - (resolved 28 Dec 2026) `781C` = high SOC together with a clear downhill, `7823` = slope level from CVT frame 0x41B B1; see [torque-power-rpm-full-system.md](torque-power-rpm-full-system.md) §2.4;
  - (resolved 29 Dec 2026) task periods: the permit timers run at 10 ms and the cylinder idle counter at 1 s; see §5.

---

## 1. The pedal-exit path

### 1.1 Dataflow (all V unless tagged)

```
APP-A 44C4, APP-B 44C6 (AN0/AN16 >> 6)
  └─ 0x3F5F8 (GBR 44C4): 465E = (A − A85A)·20000/(AB72 − A85A) (AB72 = 882); 4664 the same for B (AB76 = 441)
       → 4666 (0.01 %, sent on F-CAN 0x13A B1 = 4666·255/10000), 4668 (pedal for the torque path, 0..20000) [scale I]
  ├─ 0x8219C: 7802 = pedal pressed. Set when 4668 ≥ 40 (16F78); cleared when 4668 == 0.
  │      In cruise (79F9 set and 4CC8 < 5A9A): set when 5A9A ≥ 20 (16F74), cleared when 5A9A < 1 (16F76).
  └─ 0x5AC46: 4CD0 = E910(4668, 4CCC = filtered VSS km/h); 4CD2 = E8FC(4668, 4CCC)   (two pedal maps; choice by 7758/71C8)
       0x5AB84 (GBR 4832): 4CC8 = E7E0(map output, 4CC6 = rpm) ≈ 0.833 × map output (16660 = full load)
       0x5A050: 4D50 = 4CC8, or 5A9A (cruise target) if 79F9 is set and 4CC8 < 5A9A
       0x5AEDA (GBR 4CE0): 4D26 = f(4D50, …); 4D1E = ED18(4D26, 4CE0)   (smooth max with the idle-control load 4CE0)
                            [with 71C0 set: also max'ed with ED0C(VSS) = 2000…5400]

EV budget
  0x89654 (GBR 5792): 598C = clamp( 82F76(P, rpm), 0, 5738 )  where P = 1BE80(VSS 48B0, SOC 4646)
                      (or 1BE6C when 781C && 7823 > 8)
                      82F76: T = 9778·(50·P)/(1024·rpm) = 477.4·P/rpm  → 0.02 Nm per W  (P in W, T in 0.02 Nm) [I units]
                      598A = min(598C, 594C)   (594C = upper motor window; 5984 is used instead when 7836, ECT or 7967 says so)
  0x86ACA (GBR 5830): 583C = sat(598A − 500 (19378)); 5838 = sat(598A + 58D8); 583A = sat(583C + 58D8)
                      58D8 = 1AE3C(rpm) friction: −207 at 500, −230 at 1000, −255 at 1500, −290 at 2000 rpm (0.02 Nm)
                      5830 = load(5838, rpm): either a 3-D interpolation over the 20 tables at 240C8[] (0x1937C … 0x19460;
                             rpm axis 19E6E = 500, 700, 850, 1000, 1092, 1250, 1500 … 6300) or ED18(…, 4CE0)
                             (branch on 598A ≥ 58A6)
                      5832 = the same for 583A (the hysteresis)
  0x86D26: 78E8 = 1 when 4D1E > 5830; it stays 1 while 4D1E ≥ 5832; cleared when 4D1E < 5832
                      (timer 7D78 is reloaded with 1937A = 32767, so in practice only the hysteresis clears it)

Permit
  0x88374 (GBR 5780): 78EA = (5842 = 58D8 + 594E) ≥ 58DE + (78EA ? −375 : 0)   (1946C/1946E)
                      78E7 = !7939 & !7948 & (!7802 | !78E8) & !78EA
  0x5854C: 7137 = AND(… 78E7 …) → 713E → 713F (fuel-cut state)
```

How the torque→load tables work [I]:
- Example rows: 0x193A0 is the 1000 rpm table and 0x193B8 the 1250 rpm table.
- x is engine torque in 0.02 Nm, up to about 5000–5900, which is the engine's maximum.
- y is load, where 16660 means wide-open throttle.
- So `5830` means "the throttle/load that would make the engine produce what the EV budget can replace".

### 1.2 Calibration addresses on this path

| Item | Address | Value | Conf |
|---|---|---|---|
| EV power budget, normal | 1BE80 → axes 1BE42 (VSS 10…100 km/h), 1BE60 (SOC), data 1BDCA | 3090: 2750 W up to 60 km/h, 3000 W from 70 km/h, at every SOC. 3150/3160: 3500/5000/5300/6000 W at 10–40 km/h, then 3000 W; at 80 % SOC 7000 W from 40 km/h | V table, I units |
| EV power budget, second (when `781C` and `7823` > 8) | 1BE6C → 1BE2E, 1BE56 (SOC 40/45/60/70/80 %), data 1BD66 | 3000 W for SOC ≤ 60 %; 6000 W at 70 %; 8000 W at 80 %; the same at every speed | V table, I units |
| Power→torque constant | 17ED4 | 9778 | V |
| Torque cap | `5738` (RAM, the 592C maximum) | – | V |
| Hysteresis torque | 19378 | 500 (= 10 Nm) | V |
| Hold timer 7D78 reload | 1937A | 32767 | V |
| Friction table | 1AE3C | see above | V |
| Torque→load tables | pointer array 240C8 (0x1937C…0x19460), rpm axis 19E6E, upper rpm 19E94 = 6300 | – | V |
| Pedal maps | E910 (normal), E8FC (second map), x = pedal 0…20000, y = VSS 0/20/60/80/120 km/h | 80–120 km/h rows give up to 1.7× more output at small pedal | V |
| Pedal→load | E7E0 (×0.833), ED18 blend, ED0C (VSS floor 2000…5400 when `71C0`) | – | V |
| Pedal-pressed flag | 16F78 = 40 (set), clear at 0; cruise 16F74 = 20 / 16F76 = 1 | – | V |
| SOC hysteresis flag 7967 | 1BD5E/60 = 5000/4500 | – | V |

---

## 2. The EV state machine

### 2.1 Master permit `7137` (0x58832; function 0x5854C, GBR 70F4, called from task 0x803E6) [V]

`7137` = 1 when **all** of the following hold:

- **Inhibits are 0:** `7143` (faults), `7138` (rpm ceiling), `7142` (time limit), `7140` (deceleration), `74BE` (valve monitor).
- **Permits are non-zero:** `7136`, `6D46`, `7139`, `713D`, `713C`, `78E7`, `6BCA`.
- **And also:**
  - `4C24` = 0;
  - `45BA` ≥ DE40 (4390);
  - `4F52` ≤ DE58 (0xFFFF, always true);
  - `6CD3` = 1;
  - the start sequence is not running: `70D1` & `70D4` (from 0x53DA6, crank/start logic) are not both set;
  - ECT `45F2` > DE42 (600).

| Flag | Rule | Cal | Live during EV? |
|---|---|---|---|
| 7136 (0x585BE) | If 71EE \| 7153: hold, and reload 7BE4 = DE3A (400). Else 0 after the timer when 71EA = 0 or 723D | DE3A = 400 | **Frozen** (7153 = 1 in EV) |
| 7138 | rpm > DE3C (3200) to enter / DE3E (3000) to stay → inhibit | DE3C/DE3E | Yes |
| 7139 (0x570AA) | VSS 48B0 ≥ enter/stay threshold; 0 unless 6CAF = 0x80. Thresholds: 7888 → 15/12; 7123\|7127 → 18/15 if 713A, else 25/22; otherwise 25/22 (DE68–DE72) | DE68–DE72 | Yes. **Lower limit only, no maximum speed** |
| 713A | 592C ≥ DE74 (1) to enter / DE76 (−150) to stay | DE74/76 | Yes |
| 713B (0x5869A) | rpm ≥ max(base + DE8x, DE7C/DE7E); base = 4D92/4D96 (idle target, ≥ 1068C(VSS) = 950 rpm above 18 km/h); about 1100 to enter and 1050 to stay | DE7C–DE8E | Yes |
| 713C (0x5885C) | (rpm > DEA0(ECT) = 900…2000) or 48BA ≥ DE96 (98), qualified for DE9A (50); DE98 (20) after 7152 | DE92–DE9A | **Frozen while 7155 = 1 (EV)** |
| 713D | 4B52 ≥ DEAC (3000), or DEAE (2500) when 715A = 4 | DEAC/DEAE | Yes |
| 7140 | Hard-deceleration inhibit | DEB8/DEC0/DEC4 | Yes |
| 7142 (0x59438) | 4C34 += 1 per tick while 715A ≠ 0; set at DED8 (480); while not idling 4C34 −= 8 (DEDC); clears below DEDA (1) | DED8/DEDA/DEDC/DEDE | Yes |
| 7143 | Fault OR (43-flag list 0x2160C; APP faults 6DC6/6DC7; 6E4A/6E4B) | – | Yes |
| 74BE (0x713E8) | Set if 7144 and 713F = 0. If 71EE: set when (B0B8 = 0, ECT > 15CF0 (690), rpm ≥ 16036 (1200)), or 7271 & !7276, or 7652 & !7653, or 71A9 & !71AB, or !735A & 735F. 0 if !71EE | 15CF0/16036 | Yes |
| 78E7 (0x88374) | See §1.1 | 1946C/E, 1AE3C, 1AE60/6C, 1AD70/72 | **Yes. This is the pedal exit** |
| 6D46 | 0x13D B4 b5 (CVT range-position bit) | – | Constant 1 in the logs |
| 6BCA | 0x3A6A0 (3150): set at 0x3AA96/0x3AACE, cleared at 0x3AAAC/0x3AAE4/0x3AAFE/0x3AB02 | sets below −60.0 kPa, clears above −58.7 kPa gauge at sea level (tables 0xA214/0xA1EC) | Brake booster vacuum OK, see §5 | V |
| 6CD3 | F-CAN 0x1AA B2 bits 1:0 = 1 | – | Not logged |

### 2.2 Request, hold and exit (0x588D2–0x589B6) [V]

1. **`713E`** = 4 when `7137` holds and the timer **7BE8** = 0. While `7137` = 0, 7BE8 is reloaded with **DEB0 = 45** ticks. This is the entry delay.
2. **`713F`** (the fuel-cut state) is resolved in this order:
   - Forced to 4 when 77AF \| 77B3 (test flags from 0x803E6), or when 70F4 = 32.
   - Forced to 0 when 5686 ∈ {0, 1} or 70F4 = 16 (test modes from 0x557D2, cylinder test).
   - Held unchanged while `7152` = 1 (a transition is in progress, see 2.3).
   - Otherwise:
     - `713E` ≠ 4 → `713F` = 0 **at once** (exit);
     - `713E` = 4 and `713F` = 4 → stay, and reload **7BEA = DEB2 = 100**;
     - `713E` = 4 and `713F` = 0 → wait for 7BEA = 0, then `713F` = 4. This is the **re-entry lockout of 100 ticks** after the previous cut.
3. **`714E` / `714F`** (0x58A0E):
   - When `713F` changes: `714E` = 1 for one pass; `714F` = 0x40 when leaving the cut, 0x04 when entering.
   - When it does not change, both are 0.
4. **`714C` / `714D`** (the 'leaving' qualifier):
   - With `7153` set and `714D` set: `714C` = (592C ≤ E0F4 (0)) & (4BC0 ≥ E0F2 (−4600)) & (4C5A ≤ E0F0 (30)) & 71EE.
   - When `714F` = 0x40: `714D` = 1 and `714C` is evaluated the same way.
   - Otherwise `714D` = 0.
   - Here 4BC0 = MAP − baro (`45C8` − `45BA`, written at 0x542AC) and 4C5A is a counter.
5. **`7144`** (0x589D6) = 7643 & !74AA & !74A5 & 70CA & (rpm > 1000 to enter / > 950 to stay, flag 7145) & 5686 ∉ {0, 1}. This is "cylinder idle mechanically possible".

### 2.3 Cylinder-idle sequencer (0x59138, GBR 70EE) [V]

- **7143 or 7140 set:** everything is cleared. `7155`/`7156`/`7153`/`7158`/`715A`/`7154` = 0.
- **`714F` = 4 (entering):** 0x57246 runs the per-cylinder transition. Its outputs 715C…7162 are copied to 7153/7155/7156/7158/715A, and `7154` = (715A == 4).
- **`714F` = 0x40 (leaving):** a timed per-cylinder release.
  - Counters 716F/7171/7172 come from rpm tables E158/E164 plus 70EE/70EF and 29A8 mod 6.
  - They count down to 0, and 7170 = 4/0 is copied to `715A`.
  - So the cylinders are re-enabled one after another while `714D`/`7152` hold `713F`.
- **Steady state, no transition:**
  - `715A` = 4: 7155 = 7156 = 7153 = 7158 = 1, `7154` = 1. EV is held.
  - `715A` = 0: 7155 = !!7144, the rest 0.
- **`7152`** = 1 while a transition is pending (`714F` = 0x40, `714D` set, or `714F` = 4 with 7153 \| 7156). It freezes `713F` and makes 713C use its short reload.

### 2.4 Sequence on a pedal exit [V for the order, timings I/log]

1. The pedal rises: `4668` → `4CC8` → `4D1E` > `5830`. `78E8` = 1, and with `7802` = 1 this gives `78E7` = 0.
2. In the same pass, `7137` = 0. 7BE8 is reloaded with 45 ticks, `713E` = 0 and `713F` = 0.
3. 0x173 B0 bit6 (`714E`) is set for one frame and `714F` = 0x40 (logged D1 0x10 → 0x50).
4. Next frame (logged D1 0x44):
   - 0x88908 updates 7907/7908;
   - **`78E9` = (713F == 4) drops**, so 0x173 bit4 clears;
   - **`7905` rises** (bit2).
5. `714D` = 1 and `714C` is evaluated.
6. The 0x59138 release sequencer re-enables the cylinders (`715A` 4 → 0). `7154` drops, which clears 0x173 B1 bit7. `7152` holds `713F` during this.
7. Fuel returns. In the log, 0x17D D3 bit0 clears **0.1–0.35 s** after the 714E edge.
8. Re-entry is blocked for 7BEA = 100 ticks. In practice re-entry needs the pedal back at rest: with `7802` = 0, `78E7` no longer depends on `78E8`.

---

## 3. Log validation

### 3.1 I-CAN (`/tmp/ana/can1.pkl`): every 7154 episode (`evtab.py` → `ev_episodes_can1.csv`)

Column meanings:
- **APP** = 0x12F B6 = APP-B/4. Rest is 24.
- **dem** = 0x12F B2B3 = `58B2`, in 0.02 Nm. In EV it equals the 0x115 motor torque plus friction `58D8` to within ±20.
- **T_allow** = 477.4·P_allow(SOC)/rpm from table 1BE6C. **thr** = T_allow + friction. *These columns used the wrong table: 1BE80 is the normal one.*

| t in–out (s) | dur | APP in / max / exit | dem max held → at exit | rpm | SOC % | T_allow / thr | Exit cause (model) |
|---|---|---|---|---|---|---|---|
| 45.35–45.42 | 0.07 | 24/24/24 | – | 997 | 29.8 | 1436/1206 | rpm < 1000 (7144/713B), decel |
| 86.58–91.85 | 5.3 | 24/25/24 | −927 | 1248 | 30.1 | 1147/905 | Not pedal: decel / long-hold path (APP 24) |
| 117.21–119.61 | 2.4 | 24/29/28 | −866 → −93 | 1096 | 32.0 | 1306/1071 | Pedal touch (APP 28) |
| 122.62–124.24 | 1.6 | 24/24/24 | – | 1097 | 32.1 | 1305/1070 | Not pedal (?) |
| 195.88–197.56 | 1.7 | 24/36/36 | 1534 → 2131 | 1096 | 71.8 | 2770/2535 | **Pedal** |
| 200.16–203.60 | 3.4 | 32/32/24 | 742 | 992 | 71.5 | 3029/2800 | rpm ≈ 990 (D1 0xD0: 7888/7184 set) |
| 314.80–315.58 | 0.8 | 24/33/33 | 668 → 990 | 1219 | 69.9 | 2334/2093 | **Pedal** |
| 321.28–330.18 | 8.9 | 24/35/33 | 1135 → 1254 | 1157 | 69.1 | 2359/2121 | **Pedal** |
| 342.77–353.82 | 11.1 | 24/39/36 | 733 → 2031 | 1205 | 69.6 | 2324/2084 | **Pedal** |
| 364.82–374.47 | 9.7 | 24/35/35 | 1472 → 1774 | 1203 | 69.8 | 2352/2112 | **Pedal** |
| 383.32–390.31 | 7.0 | 25/37/36 | 1909 → 2062 | 1135 | 66.9 | 2127/1890 | **Pedal** |
| 439.48–441.57 | 2.1 | 24/36/36 | 1847 → 2353 | 1143 | 64.9 | 1865/1628 | **Pedal** |
| 444.24–444.99 | 0.75 | 24/36/36 | 1648 → 2260 | 1097 | 64.3 | 1870/1636 | **Pedal** |
| 458.33–474.18 | 15.9 | 24/29/24 | 396 | 1200 | 65.4 | 1843/1603 | Pedal released, demand −2523 (decel side) |
| 529.91–546.36 | 16.5 | 24/40/38 | 1912 → 2766 | 1160 | 58.4 | 1234/996 | **Pedal** |
| 554.23–557.72 | 3.5 | 24/38/37 | 1467 → 2292 | 1157 | 57.0 | 1237/1000 | **Pedal** |
| 569.42–571.65 | 2.2 | 24/38/37 | 1418 → 2260 | 1095 | 56.7 | 1307/1073 | **Pedal** |
| 577.45–578.26 | 0.8 | 33/37/36 | 1380 → 2312 | 1139 | 56.6 | 1257/1020 | **Pedal** |
| 584.37–593.01 | 8.6 | 26/36/35 | 1818 → 1920 | 1160 | 52.4 | 1234/996 | **Pedal** |
| 596.88–599.93 | 3.1 | 32/47/43 | 1003 → 3102 | 1087 | 51.6 | 1317/1083 | **Pedal** (fast press) |
| 613.79–615.20 | 1.4 | 24/41/38 | 1353 → 2659 | 1062 | 52.7 | 1348/1115 | **Pedal** |
| 624.60–630.97 | 6.4 | 24/24/24 | −820 | 1067 | 53.1 | 1342/1108 | Not pedal |
| 668.87–674.55 (3 short) | <0.9 | 24 | – | 1001–1132 | 28 | – | Decel / rpm |

What the log supports:
- **Pedal-exit episodes, 17 of 28:**
  - The exit happens with the pedal pressed (`7802` = 1).
  - APP at the exit is **33–38** (43 on one fast press). The highest APP held without exiting is 29–35 within an episode.
  - In terms of APP alone, the threshold sits at **APP-B/4 ≈ 33–36** (B ≈ 132–147 raw counts, 0.65–0.72 V). That is roughly **10–15 % pedal**, assuming B's full span is 96…441 counts [I].
- **Entries happen at APP 24** (pedal at rest), with three exceptions at APP 32–33. This fits the AND with `7802`: when `7802` = 0, `78E8` does not matter.
- **Not explained:** the SOC scaling.
  - The demand held without exiting (up to 1912 at SOC 58 %) is above `thr` = T_allow + friction computed from 1BE6C (996).
  - Demand at exit does **not** rise with SOC. It is 990–2131 at SOC 70 % and 1920–3102 at SOC 52–58 %.
  - So 0x12F `58B2` is not the quantity compared with `5830`. `4D1E` is a pedal map plus the idle-control blend, and is not logged.
  - The normal budget is 1BE80, not 1BE6C (corrected 28 Dec 2026), which fits the near-constant exit pedal.
  - **Status of the model:** the logic is V; the numeric threshold is not confirmed.

### 3.2 F-CAN/HDS 10 Hz log (can2, repo `synced/can2_fcan_hds_signals_10Hz.csv`; `fcan_ev.py` → `ev_episodes_can2.csv`)

This is a separate drive. It has F-CAN vehicle speed (0x158), pedal (0x13A, where 255 = 100 % = `4666`), throttle (0x136) and the HDS fuel-cut flag. It has no 0x173.

| t in–out | v in → out km/h | 0x13A in / max / out (%) | rpm out | Motor torque max | SOC | Exit |
|---|---|---|---|---|---|---|
| 643.3–645.4 | 16.2 → 24.3 | 53 / 73 / 63 (24.7 %) | 1542 | 17.9 Nm | 73 | Pedal rose to 73 (28.6 %) at 644.7; fuel back 0.7 s later (HDS lag about 0.3–0.5 s) |
| 650.7–651.0 | 37.5 | 50 → 0 | 1343 | 14 Nm | 72 | Decel fuel cut, pedal released |
| 666.1–668.6 | 28.8 → 31.5 | 56 / 56 / 44 (17 %) | 1249 | 13.4 Nm | 71 | Pedal falling, rpm falling. Not a pedal-rise exit |
| 676.0–677.2 | 17 | 30 → 0 | 1147 | 31.7 Nm | 71 | Decel |

What can2 shows:
- EV was **held with 21–22 % pedal** (0x13A = 53–56) at 16–30 km/h with SOC 71–73 %.
- It ended after a rise to about 28 %.
- That is a higher pedal threshold at high SOC and low speed, which is qualitatively in line with the budget model: 6000–6600 W at 71–73 % SOC, and the low-speed pedal maps give less load per pedal.
- **Speed dependence:**
  - Neither log has an exit at 90+ km/h together with speed data.
  - The firmware has **no maximum EV speed**. Speed enters only through:
    - the lower limits 12–25 km/h;
    - the pedal maps E910/E8FC (rows 80/120 km/h give more load per pedal, so a lower pedal threshold at highway speed);
    - 1BE80 (3090: 3000 W above 70 km/h versus 2750 W below; 3150: up to 6000 W at 40 km/h, 3000 W from 50 km/h).
  - At 60 mph the binding factors are therefore the 1BE80 budget (3000 W up to 70 % SOC), rpm (the CVT holds about 1100–1250), and the highway pedal-map row [I].

---

## 4. Calibration levers that would extend EV

| Goal | Address | Current value | Change | Notes |
|---|---|---|---|---|
| **Higher pedal threshold (main lever)** | 1BDCA (data of 1BE80, 10×5 s16) | 3090: 2750 ×6, 3000 ×4 per row. 3150: see §1.2 | Raise, e.g. 6000–8000 W | Raises `598A`; still capped by `5738` and `594C` (MCM window). Watch pack current and SOC drain |
| Same, second table | 1BD66 (data of 1BE6C) | 3000/3000/3000/6000/8000 W by SOC row | Raise | Only used at high SOC on a descent. Edit both so the switch causes no step |
| Remove the pedal exit entirely | `78E7` term: 16F78 (7802 set threshold, 40) | 40 | e.g. 32767 so `7802` never sets | Blunt: EV then ignores pedal demand and is limited only by the motor torque command. **Not recommended**: no protection against requests the motor cannot meet |
| Exit hysteresis | 19378 | 500 (10 Nm) | Larger, so EV holds longer once in | |
| Pedal maps (speed rows) | E910/E8FC data 0xE858/0xE7F4 | – | Lower the 80/120 km/h rows | **Also changes engine response everywhere. Avoid** |
| Lower minimum speed | DE68–DE72 | 25/22, 18/15, 15/12 (enter/stay) | Lower | |
| rpm floor | DE7C–DE8E, 1068C (VSS idle target 1500/1350/950 rpm at 12/16/18 km/h) | ~1050/1100 | Lower | Keep above the CVT minimum |
| rpm ceiling | DE3C/DE3E | 3200/3000 | – | Not limiting at 60 mph |
| Time limit | DED8 (limit), DEDE (+1/tick), DEDC (−8/tick) | 480 / 1 / 8 | DED8 up to 32767 | 1 s counts, so 8 minutes; clears 8 times faster (1 minute) |
| Entry delay | DEB0 | 45 ticks (0.45 s) | Lower | |
| Re-entry lockout | DEB2 | 100 ticks (1.0 s) | Lower | |
| Catalyst model | DEAC/DEAE | 3000/2500 | Lower | |
| Load inhibit | DE96/DE9A, DEA0 | 98, 50, 900/2000 | – | Frozen during EV |
| Regen-capability permit | 1946C/1946E, 1AE60/1AE6C, 1AD70/72 | 0/−375 … | – | |
| ISC hold | DE3A | 400 | – | Frozen during EV |
| Valve monitor | 15CF0/16036 | 690/1200 | – | |

**Checksum.**
- All images satisfy Σbytes ≡ 0 (mod 256) (`romsum.py`).
- After editing, rebalance with **byte 0x8400**, which is the per-version balance byte. Equivalently, set any spare 0xFF byte so the byte sum returns to 0.
- The image's 16-bit word sum is not zero (3090: 0xBEEC; 3150 and 3160: 0x745C). So the RWD/flash check is the 8-bit sum. The boot block, which is not in the file, may carry its own check [I].
- **3150 vs 3160 differ in only 4 places:**
  - 0x8400 (the balance byte);
  - 0xB3B5 and 0xB3D0–D5 (option bytes);
  - 0x1EF2C (the version string "J-3150" / "J-3160").

---

## 5. Unresolved and next steps

1. **`6BCA` (resolved 29 Dec 2026): brake booster vacuum OK.** Addresses are for 37805-RBJ-3150.
   - **Writer [V]:** 0x3A6A0, called from `ican_task` through 0x39CAE. It loads r13 = FFFF6BC9 (0x3A77A) and stores with `mov.b r0,@(1,r13)`, so the address 6BCA never appears as a literal. It sets the flag at 0x3AA96 and 0x3AACE, and clears it at 0x3AAAC, 0x3AAE4, 0x3AAFE and 0x3AB02.
   - **Input [V]:** `44C2` (A/D) scaled to pressure `4518`, minus barometric pressure `4526`, gives gauge pressure `451A`. Units are 0.1 mmHg; the code converts with 101325/7600000.
   - **Thresholds [V]:** by barometric pressure. At sea level it sets below −450 mmHg (−60.0 kPa, table 0xA214) and clears above −440 mmHg (−58.7 kPa, table 0xA1EC). At 390 mmHg barometric both are −390 mmHg. All speed rows are identical.
   - **Faults [V]:** a fault on either sensor (`44C2`, `44C0`) or a mismatch between them forces 0, which blocks electric cruise.
   - **Meaning:** the fault codes stored beside this logic (0xA2F4–0xA2FC) are 0557, 0555, 15C2, 15C1, 15C3. P0557 is brake booster pressure sensor circuit low; Honda lists P15C3 as booster sensor A/B incorrect correlation, which matches the two-sensor check.
   - `6BCB` is the sibling flag from the same pressure with speed-dependent, weaker thresholds below 10 km/h (tables 0xA2E0/0xA2CC).
2. **Live values.** Read `4D1E`, `5830`/`5832`, `598A`/`598C`, `594C`, `781C`/`7823`, `4668`, `78E8`, `7802` and `78E7` (by RAM read or a debug frame) while pressing into the exit. This would confirm the numeric threshold and the table switch.
3. **Task periods (resolved 29 Dec 2026) [V].** 0x5854C runs from 0x803E6 in the 10 ms main cycle; 0x59438 runs from 0x80D1A once a second.
   - Entry delay 0.45 s and re-entry lockout 1.0 s. The logged minimum exit→re-entry gap of 2.4 s fits.
   - The cylinder idle limit is 480 s = **8 minutes** of cylinder idle. The count falls by 8 a second otherwise, so a full count clears in 1 minute.
   - Why Honda chose this limit is still unknown.
4. A log with F-CAN 0x158/0x13A and I-CAN 0x173 together at 90–100 km/h would validate the speed rows.

---

## 6. Scripts (`scripts/ev2`)

| Script | Purpose |
|---|---|
| `lits.py lo hi` | All 32-bit literal loads in a range (and GBR loads) |
| `dfg.py` | Whole-image RAM access table → `acc.tsv` (site, function, R/W, address, size). Constant propagation with GBR inheritance, delay slots, and registers kept across `bra` |
| `taint.py src [depth]` | Coarse forward taint over `acc.tsv` |
| `basescan.py lo hi` | Stores (and call arguments) whose base register/GBR is near a target |
| `gbrsite.py`, `gbrall.py` | GBR in force at given opcodes / every @(disp,GBR) access resolved |
| `tbl.py desc`, `tbl1.py desc` | Dump 2-D (0x90B4) and 1-D (0x8CE0) calibration tables from their descriptors |
| `seq.py` | 0x173 D1/D2 change sequence with APP and demand |
| `prechg.py` | Which I-CAN bytes change just before each exit |
| `evtab.py` | Per-episode I-CAN table with the budget model (`ev_episodes_can1.csv`) |
| `fcan_ev.py` | can2 F-CAN/HDS EV episodes with speed and pedal (`ev_episodes_can2.csv`) |
| `cksum_scan.py`, `romsum.py` | Search for checksum loops; image byte/word sums and the 0x8400 byte |

## 7. Corrections to the earlier reports

- **`78E7`** = !7939 & !7948 & (!7802 | !78E8) & **!78EA**. The regen-capability compare is an inhibit (78EA = 1 blocks). It is not the whole permit, and it also contains the pedal term.
- **7139** has no upper speed limit. The pairs are enter/stay lower limits (with 7888: 15/12).
- **713C and 7136** are frozen during EV (7155/7153 = 1), so they cannot cause a pedal exit.
- **`70D1` & `70D4`** are crank/start-sequence flags (0x53DA6): when both are set, `7137` is forced to 0.
- **`4BC0`** = 45C8 − 45BA (MAP − baro).
- **0x12F B2B3 (`58B2`)** in EV = motor torque (0x115) + friction `58D8`, to within ±20 (0.02 Nm units).
