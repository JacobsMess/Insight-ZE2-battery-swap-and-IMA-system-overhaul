# ZE2 J-series PCM and CVT firmware: IMA torque path, EV cruise and CVT use of MCM frames

Static analysis of the decrypted images in `/tmp/in2/bin`, with `/tmp/fw/bin/37805-RBJ-3090` and `37806-RBJ-3090` as the reference.

- **PCM:** SH7058, base 0x8000.
- **CVT:** SH7055, base 0x8000.
- **RAM words:** written in full, e.g. `FFFF4634`.
- **Units:** "0.02 Nm" means the raw I-CAN torque LSB.

**Confidence tags:**
- **[V] Verified:** read directly from the disassembly. Every address is given.
- **[I] Inferred:** the structure is clear, but what a signal means physically is a judgement.
- **[?] Open.**

---

## 1. Which images match 3090

### 1.1 Byte comparison (whole 1 MB PCM / 480 KB CVT)

| Pair | Differing bytes | Where | Verdict |
|---|---|---|---|
| PCM 3090 vs 3150 | 1300 | All below 0x20000 (calibration area). 89 small regions | **Code identical. Every 3090 code address holds in 3150 and 3160** [V] |
| PCM 3150 vs 3160 | 6 | 0x8400, 0xB3B5, 0xB3D0, 0x1EF2C | Effectively identical |
| PCM 3090 vs J580 / J680 | ~685 000 | Everywhere | Different build (relocated code and RAM). J580 vs J680 differ by 6 bytes |
| PCM J040 (2 MB) | n/a | Combined layout, base 0x10000 | Different code base. Only calibration tables were matched (below) |
| CVT 3090 vs 3150 / 3160 / 3170 | 9–20 | n/a | **Code identical to 3090** [V] |
| CVT 3090 vs J590 / J690 / J780 | ~443 000 | n/a | Different build. J590 vs J690 differ by 4 bytes, J590 vs J780 by 17 |

You have J5x0-family hardware. 3150 supersedes J510–J550, so 3150 is the image that matters, and it is code-identical to 3090. All 3090 addresses in this report apply to 3150/3160 unchanged.

### 1.2 SOC band table (`8000,7500,3000,2501,5000,4500,8000,7000,5500,4500,1000,5500`, 0.01 %)

| Image | Address | Values |
|---|---|---|
| 3090, 3150, 3160 | 0x18286 | identical |
| J580, J680 | 0x1856A | identical |
| J040 (2 MB) | 0x3EA0E | identical |

- **Classifier location:** `0x831E0` in 3090/3150/3160 and `0x96DD2` in J580/J680. Both read the table, and the RAM SOC word is `FFFF4646` (3xxx) or `FFFF43FE` (J580). [V]
- **The thresholds are the same in every image.** EV cruise is allowed only in the 50 % / 45 % band. [V]

### 1.3 Address map (3090 = 3150 = 3160 → J580 = J680), found by masked code-signature search (`sigmap.py`)

| Function | 3090/3150/3160 | J580/J680 |
|---|---|---|
| Decoders: 0x111 / 0x13D / 0x141 | 3E768 / 3E8E4 / 3EB68 | 481E0 / 483A8 / 485CE |
| Decoders: 0x169 / 0x231 / 0x261 / 0x307 | 3EFE8 / 3F28A / 3F33A / 3F39E | 48A16 / 48DC2 / 48FB6 / 49114 |
| Decoders: 0x147 / 0x179 / 0x41B | 3EDCE / 3F18C / 3F554 | 487DE / 48BF0 / 492C4 (code differs; J580 has one extra flag) |
| SOC band classifier | 831E0 | 96DD2 |
| Assist/regen limit function (0x141 clamp) | 8219C | 95CF4 |
| IMA manager task (calls the torque functions) | 89D86 | 9E576 |
| VCM / all-cylinder-idle state (0x173 D2 b7) | 59138 | 69DFC |
| CAN mailbox registration | 394D0 | 3ED08 |
| 0x141 RAM words: actual / max / min | FFFF4632 / 4634 / 4636 | FFFF43EA / 43EC / 43EE |
| 0x261 RAM words: B0B1 / B2B3 | FFFF464A / 464C | FFFF4402 / 4404 |
| SOC (0x231 B2B3) | FFFF4646 | FFFF43FE |
| Fuel-cut / EV rpm calibration block (1600,1200,1000,950,1100,1050) | 0xDE78 | 0xDF24 (J040: 0x46F90). Values identical in all images |

The J580 0x141 clamp was checked by hand at `0x960E0–0x9612E`. It is the same min/max chain as 3090, and J580 then applies one extra rpm-indexed `max()` (table `0x182EC`). [V]

---

## 2. PCM: how the 0x141 and 0x261 limits are used

### 2.1 Decoders (3090/3150) [V]

| Frame | Bytes → RAM | Notes |
|---|---|---|
| 0x111 | B0 bit7 → flag `6D41`; B0[6:0]B1 → `4628` (motor rpm); B2B3 / 5 → `462A` (HV V); B4, B5 → `6D44/45`; B6 b6 → `6D40`; B6 b5:4 → `6D43` | |
| 0x141 | B0B1 s16 → `4634` (**max available**); B2B3 → `4636` (**min available**); B4B5 → `4632` (actual); B6 bits 5..0 → `6D54,6D56,6D55,6D58,6D5A,6D5C`; B7 b5:4 → `6D5E` | **B6 flags are copied as-is, not inverted.** The pattern is `tst #m; movt; xor #1`, which gives 1 when the bit is set. The earlier note calling them "inverted" is wrong |
| 0x169 | B0B1 s16 → `463C`; B2B3 → `4640`; B4B5 s16 → `463E`; B6 bits 0/1/4 → `6D70/6D72/6D71`; B7 b5:4 counter | |
| 0x179 | B0B1 s16 → `4644`; B2B3 s16 → `4642`; B5 → `6D7F`; B6 bits 7,6,4,2,1,0 → flags; B7 b6 → `6D76`; B7 b5:4 counter | |
| 0x231 (DLC 7) | B0 bits 0..6 → `6D80..6D87` flags; B2B3 clamped 0..32767 → `4646` (SOC); B4B5 s16 → `4648`; **B6 b5:4 = counter** | |
| 0x261 (DLC 5) | B0B1 s16 → `464A`; B2B3 s16 → `464C`; **B4 b5:4 = counter** | |
| 0x307 (DLC 5) | B0[6:0] × 100 → `464E` (an integer-% copy of SOC); B1 b7 → `6D8E`; B1[6:0] × 10 − 400 → `4652` (looks like a temperature in 0.1 °C, offset −40); B2B3 clamped 0..32767 → `4650`; B4 b5:4 = counter | |

### 2.2 The clamp chain (function `0x8219C`, GBR = FFFF5708) [V]

```
0x82578: r6 = min( assistMap[575C], FFFF464A (0x261 B0B1) )
0x82586: r6 = min( r6, FFFF4634 (0x141 max available) )          -> FFFF5758  "assist ceiling"
0x82594: r0 = max( regenMap[575E], FFFF464C (0x261 B2B3) )        (0x8B9C = max)
0x825a2: r0 = max( r0, FFFF4636 (0x141 min available) )           -> FFFF575A  "regen floor"
0x82a9a: FFFF5738 = FFFF5758 ;  FFFF573A = FFFF575A (mode-gated by 78D3/78D2/78E2)
```

Helper functions:

| Address | Function |
|---|---|
| `0x8B7E` | clamp(x, lo, hi) |
| `0x8B92` | min |
| `0x8B9C` | max |
| `0x8B26` | clamp 0..32767 |
| `0x8B0A` | saturate s16 |

The ceiling and floor are applied to every IMA torque target through `clamp(x, 573A, 5738)`:

| Clamp site | Target | Meaning [I] |
|---|---|---|
| `0x87E14` | `FFFF592C` | **EV / cylinder-idle motor-drive target**, in `0x87AEC` |
| `0x8671A` | `FFFF57E0 → FFFF57EE` | assist/regen targets, in `0x8629E` |
| `0x865AE` | `FFFF57EA` | as above |

**Final request arbitration** at `0x89DF0` (inside the IMA manager `0x89D86`) selects what goes out in `FFFF5942`. That word is sent as **0x115 B1B2**: the TX builder at `0x4D840` stores it with the BE-u16 helper `0x99E4`. [V] The selection, in priority order:
1. `793C` set → 0.
2. Else `78E2` set → `57FA`.
3. Else `78D3` set → `592C`.
4. Else `78D2` set → `57EE`.
5. Else `78D4` set → `5824`.
6. Else 0.

**Answer to Q2.** The 0x141 max and min, and the 0x261 B0B1 and B2B3, are hard clamps on every torque the PCM asks for, including the EV-drive target `592C`. The PCM never requests more than `min(map, 0x261 B0B1, 0x141 B0B1)`. **To make the PCM ask for more torque, both 0x141 B0B1 and 0x261 B0B1 must be raised, and so must the PCM's own assist map.** [V]

A second power limit sits at `0x83770`: `min(0x169 B4B5 [463E], 0x179 B2B3 [4642], 13000)`, applied to a map output (a power target [I]). The cap of 13000 makes it very likely that **0x179 B2B3 is the discharge-power limit in W (1 W/LSB)**. [I, strong]

Other uses of 0x179 B2B3 and B0B1:
- `0x8A0C4`: 0x179 B2B3 > 2000 W (enter) / 1500 W (stay) sets flag `794B` (cal `0x1BCAE/0x1BCB0`). It is not an EV permit: it only feeds a zero-torque request near standstill with the pedal released (`7947`, `0x895B4`). [V for the logic, I for the unit]
- 0x179 B0B1 (`4644`, the charge limit) has **no reader** in 3090/3150. [V]

Other reads of the actual torque `4632`:
- `0x57A0E`: `|4632 − 5942|` → `FFFF4C78`, a torque-tracking error used in a zone or condition classifier. No DTC call was seen nearby. [I]
- Also read at `0x82538`, `0x8273E`, `0x88354`, `0x916E2`, `0x937F8`, `0x94DCC`. Not traced.

### 2.3 Torque request limits in calibration (Q3)

Fixed in code:
- s16 saturation and 0..32767 clamps.
- The 13000 W power cap at `0x18338`.
- No fixed Nm ceiling was found in code. The ceiling comes from the maps plus the frames above. [V]

Upper and lower bounds `5968 / 596A` are computed in `0x89944` and applied at `0x89806` / `0x89818` to the windows `594C / 594E`. `0x87AEC` then uses those windows to clamp the EV target (`0x87BB4`, `0x87BFA`). [V] This is a separate torque-structure limit, derived from engine and driver torque terms, so it is **not** an MCM limit. [I]

Voltage and SOC dependence:
- **Voltage:** the HV voltage `462A` is read by the torque functions (`0x865A2`, `0x86A20`, `0x89694`, `0x899B4`, `0x89B74`), i.e. as an axis of the assist/regen maps. [V for the reads, I for the meaning]
- **SOC:** `4646` feeds about 50 readers, mostly the band logic at `0x831xx–0x835xx` and `0x87xxx` (map selection). [V]

Not decoded (out of time): the map contents (2D/3D tables at `0x16Fxx–0x182xx`).

---

## 3. PCM: EV cruise (fuel cut while the motor drives)

### 3.1 0x173 bits, from the TX builder at `0x4DDDE–0x4DE8A` [V]

| Byte / bit | Source | Notes |
|---|---|---|
| B0 | packed by `0x39834` from `7888, 714E, 7127, 78E9, 7893, 7905, 7184, 728B` | **714E is a one-shot "fuel-cut state changed" flag**, not a standalone exit decision. It is set at `0x58AA2` whenever `FFFF713F` (fuel-cut state, 4 = cut) differs from its previous value. `714F` = 0x40 (leaving cut) or 0x04 (entering). This matches the logged D1 sequence `0x10 → 0x50 → 0x44` |
| B1 bit7 | `7154` | all-cylinder idle, written in `0x59138` |
| B1 low + B2 | `4A8A` | |
| B3 bit7 | `783C` | |
| B3B4 | `4DA4` | |
| B5B6 | `5912` | |
| B7 b7 / b6 | `6BE8` / `7946` | b5:4 = counter |

### 3.2 Fuel-cut / EV state machine, function `0x5854C` (GBR = FFFF70F4) [V for the logic, I for what the signals mean]

**Fuel cut (713F = 4) is requested when `7137` = 1 and its delay timer has expired** (`0x588D2`, timer `7BE8`). It is dropped (713F → 0) when the conditions fail, unless a hold timer `7BEA` is running.

`7137` (`0x58832`) requires all of the following:

| Group | Condition |
|---|---|
| Inhibits = 0 | `7143`, `7138`, `7142`, `7140`, `74BE` |
| Permits ≠ 0 | `7136`, `713B`, `6D46` (0x13D B4 b5, from the CVT), `7139`, `713D`, `713C`, `78E7`, `6BCA` |
| Values | delay `4C24` = 0; `45BA` ≥ 4390 (cal DE40); `4F52` ≤ 0xFFFF (always true); `6CD3` = 1 |

What the main permits are:

| Flag | Rule | Cal | Meaning [I] |
|---|---|---|---|
| **`713B` rpm floor** (`0x5869A–0x5876C`) | Enter needs rpm (`4832`) ≥ max(base + 100 + 50, 1000). Stay needs rpm ≥ max(base + 100, 950). +100 while timer `7BE6` runs. A second branch uses 1100/1050 | DE7C–DE8E: 1000 / 950 / 1100 / 1050 / 50 / 50 / 100 | `base` = `4D92` / `4D96` / `4DA8`, very likely the **target idle speed**, which would make **the EV floor ≈ target idle + 100 rpm**. That explains the logged exits at 1117–1157 rpm better than "demand". The exit sequence "D1 bit6 → fuel back" is the 713F transition flag. The trigger can be the rpm floor or any condition in the table above |
| `7138` rpm ceiling | rpm > 3200 (enter) / 3000 (stay) inhibits | DE3C / DE3E | |
| `713D` | `4B52` ≥ 3000 / 2500 | DEAC / DEAE | Possibly vehicle speed × 0.01 km/h (30 / 25 km/h), **unverified** |
| `713A` (`0x570B0`) | `592C` (EV motor target) ≥ 1 (enter) / ≥ −150 (stay), i.e. 0.02 / −3 Nm | DE74 / DE76 | Motor-drive-requested flag |
| `714C` (`0x58A2A`) | `592C` ≤ 0, `4BC0` ≥ −4600, `4C5A` ≤ 30, `71EE` ≠ 0 | E0F0 / E0F2 / E0F4 | Used in the 714D "leaving" path |

The all-cylinder-idle flag `7154` (`0x59138`) is driven by `714F` / `714D` / `715A` and `7144`. `7144` (`0x589D6`) = `7643` AND `74AA` = 0 AND `74A5` = 0 AND `70CA` AND (rpm > 1000 enter / > 950 stay, flag `7145`) AND `5686` ∉ {0, 1}. [V]

**Q2 dependence on available torque, speed and demand:**
- **No direct read of `4634` / `4636` in the EV state machine.** Available torque only acts by clamping `592C`. [V]
- If `592C` is clamped to ≤ 0, `713A` and `714C` change state, which can end EV. So a low 0x141 max would end EV through this path. [I]
- **Pedal/demand.** The PCM's demand path comes from its own sensors. The CVT sees **0x12F B0B1 / B2B3** (`8088` / `8086` in the CVT), which look like PCM torque/demand words. **Neither the pedal nor any torque request arrives over I-CAN from outside the PCM.** [V for the I-CAN RX list]
- **SOC:** only the band (§1.2) feeds this function, through other flags. [I]

**Practical implication.** A larger EV window needs PCM calibration changes, not anything on I-CAN:
- the rpm floor (DE7C–DE8E)
- the 3200/3000 ceiling (DE3C)
- the 4B52 thresholds (DEAC/DEAE)
- `45BA` ≥ 4390 (DE40)
- the SOC band table

All of these are the same in 3150 and J580 (J580 block at 0xDF24 / 0xDF58). [V]

---

## 4. CVT: use of 0x141 and 0x179 (Q4)

### 4.1 CVT 3090/3150/3160/3170 (code identical) [V]

**RX handlers and decoders:**

| Frame | Handler | Decoder | RAM |
|---|---|---|---|
| 0x141 | `0x27FA0` (GBR FFFF8ADC) | `0x28086` | B0B1 → `808C` (max), B2B3 → `808E` (min), B4B5 → `808A` (actual), B6 flags → `8B2C..`, B7 b5:4 |
| 0x179 | `0x2C5A8` | `0x285FC` | B0B1 → `80A2`, B2B3 → `80A0`, B5 → `8B5A`, B6 / B7 flags |
| 0x115 (from the PCM) | n/a | `0x27DD4` | B1B2 → `8080` (torque request) |
| 0x12F (from the PCM) | n/a | `0x27ED8` | B0B1 → `8088`, B2B3 → `8086`, B4B5 → `8082`, B6 × 4 → `8084` |

**Consumers of these words:**
- `808C`, `808E` (0x141 max/min) and `80A0`, `80A2` (0x179): **no readers found** by literal, GBR or wide-GBR scans. They are decoded and stored only. [V, as far as a static scan can show]
- `808A` (actual motor torque) **is** used. In `0x5C05C` (GBR FFFF8038) it is scaled ×100 >> 11 into `8A46`. The 0x115 request `8080` goes the same way into `8A48`.
- `0x473AE`: **`8664` = whichever of (`8A46` actual, `8A48` requested) has the larger magnitude** (0 if `86C4` = 0). In the normal (no-fault) path, `8666` = `8664` and `8668` = `8664` × gain (table at `0x148A8`) >> 16. With fault flags `8CBF` / `8C96` / `8DF8` set, `8666` = a calibration default (tables `0x14890` / `0x1489C`) and `8668` = 0.

**Input-torque estimate:** at `0x2E74E–0x2E78C` and `0x380D0–0x38116`:

```
Tin = sat( engine_term − 8A34 (or cal) + 8666 ) ± |8668|
```

`8666` is read at about 20 sites (`0x2E752`, `0x380D4`, `0x3D11A`, `0x3F8DC`, `0x41B2A`, `0x4510x`, `0x4A762`, `0x4C57E…`, `0x528C0`, `0x5A66C`).

**What this means:**
- **The motor torque is added into the CVT's input-torque estimate**, with a margin. This is the term used for pulley clamp / line pressure. The input-torque role is [V]; that it drives line pressure specifically is [I] from usage.
- The CVT takes the **larger of the 0x141 actual torque and the PCM's 0x115 request**.
- A replacement MCM must report its real delivered torque in 0x141 B4B5. If it delivers more than both the reported actual and the PCM's 0x115 request, the CVT under-clamps the belt.

**Plausibility and DTCs:**
- No reasonableness check of 0x141 values against limits was found.
- Link faults are checked:
  - checksum and counter via `0x27340`
  - a counter that does not change → error-budget counter (cal `0x9742` byte = 20)
  - timeout `B3DA` (cal 150 ticks)
- On a fault, latch `8B79` is set. It is **shared by 0x141 and 0x179** (0x179 handler GBR FFFF8AE2 + 151) and **clears only at init** (`0x1DFBE`).
- `8B78` / `8B79` are packed into status bytes at `0x1E9FE` / `0x230D8`, and `0x2D64C` calls `0x2AD30` with index 67. That is very likely a DTC / failure record for "MCM comms". [I]

### 4.2 CVT J590 / J690 / J780 (different build)

| Frame | Decoder | RAM |
|---|---|---|
| 0x141 | `0x30950` | max `895A`, min `895C`, actual `8958` |
| 0x179 | `0x30C20` | B0B1 → `896E`, B2B3 → `896C` |

- `8958` (actual) is read at `0x593E6` (the equivalent of `0x473AE`) and at `0x711F6` (the equivalent of `0x5C05C`). Same usage as above. [V]
- **New in J: 0x179 B2B3 (`896C`) is read** at `0x4A9FA` and `0x4FA9C`. In a priority chain of reason codes, a value below a calibration threshold gives **reason 54**. At `0x4FA98` the threshold is **1500** (cal `0x16CFA`, r11 = 0x16CEE) in J590, J690 and J780 alike. [V for the logic]
- The chain looks like an inhibit or permission decision, possibly auto-stop or a shift-mode inhibit. [?]
- If you run a J-series CVT, **keep 0x179 B2B3 above 1500** (W, 1 W/LSB [I]) to avoid that inhibit.

---

## 5. Requirements for a replacement MCM, from the PCM side (Q5)

**RX handling [V]:**
- **Wrappers.** 0x111, 0x141, 0x169 and 0x179 are handled in `0x3E61E–0x3F20A`. 0x231, 0x261 and 0x307 are handled inside the I-CAN task `0x4CF02` at `0x4D0F0–0x4D430`.
- **Per-frame checks.** Each frame gets a mailbox read (`0x39612`), a checksum/counter check (`0x3BDFE`), a required counter change, an error budget of 20 (cal `0x9DEB`), and a timeout of 150 ticks (cal `0x9DEC`, reloaded on each good frame). The tick period was not resolved; a 10 ms task would give ≈1.5 s. [?]
- **Shared latch.** All seven MCM frames (0x111, 0x141, 0x169, 0x179, 0x231, 0x261, 0x307) set the same **latched fault `FFFF6D9A`**. While it is set, every MCM decoder is called with "invalid", which zeroes its outputs: 0 Nm max/min available, SOC invalid flag `6D83` = 1, and so on. **So no assist or regen.**
- **Latch clears only at init** (`0x28B12`). [I: the other writers only set it]
- CVT frames 0x13D, 0x147 and 0x41B use a separate latch, `FFFF6DB5`.
- **Every one of the seven MCM IDs is mandatory for the PCM**, with valid Honda checksums and an incrementing 2-bit counter. Counter positions:
  - B7 b5:4 for the 8-byte frames
  - B6 b5:4 for 0x231
  - B4 b5:4 for 0x261 and 0x307
- **The CVT needs only 0x141 and 0x179**, with the same rules.

**Status bits:**
- 0x141 B6 bit5..0 / B7 b5:4: copied as-is into `6D54…6D5E`.
  - Readers: `6D56` (`0x96746`), `6D5C` (`0x96780`, `0x99182`), plus the wrapper itself.
  - `6D54` and `6D55` have **no readers** in 3150. Their exact meaning is open, but they are not used as assist inhibits in this build. [V for the readers, ? for the meaning]
- 0x231 B0 flags `6D80..6D87`:
  - `6D80`: `0x8A2D8`, `0x8A438`, also the TX at `0x4D93E`
  - `6D82`: `0x84914`
  - `6D83`: `0x8A412`
  - `6D84`: `0x8A406`
  - `6D85`: `0x8A2CA`
  - `6D86`: `0x822B8`, inside the assist-limit function
  - `6D87`: `0x8A62A`

  Recommendation: copy the stock values seen in logs. Not decoded further.
- 0x261 has no status bits, only two limits plus the counter. **B0B1 caps assist and B2B3 floors regen (0.02 Nm, same as 0x141)**, so it must be sent with sensible values. [V]
- 0x307 has a temperature-like field (`4652`, read by the torque functions at `0x869F2`, `0x8A56C`, `0x8A646…`) and an integer SOC. Send plausible values. [V for the reads, I for the meaning]

---

## 6. Corrections to earlier notes

1. The 0x141 B6 flags are **not inverted** (see §2.1).
2. `0x173` D1 bit6 is the fuel-cut-state **transition** flag (714E). The state itself is `713F`. Firmware shows an **rpm floor tied to idle target + 100 rpm** (cal DE7C–DE8E), plus several other permits. It does not support "demand only".
3. The CVT **does** use motor torque, but only the **actual** (0x141 B4B5), merged with the PCM's 0x115 request. It does **not** use 0x141 max/min or, in 3xxx builds, any 0x179 field. J-series CVTs additionally gate on 0x179 B2B3 ≥ 1500.

---

## Scripts (`scripts/pcm-cvt`)

| Script | Purpose |
|---|---|
| `shdis.py` | SH-2E disassembler (capstone SH2+FPU) with literal and GBR annotation: `shdis.py img base start len [gbr]` |
| `ramref.py` | Literal-base RAM cross-reference (tracks the register through `@(disp,Rn)`) |
| `gbrref.py` | GBR-relative RAM cross-reference (GBR from `mov.l lit; ldc Rn,gbr`) |
| `gbrwide.py` | Wide GBR candidate scan (needs manual confirmation) |
| `sigmap.py` | Maps 3090 code addresses into other builds by masked signature search |
| `canid_refs.py` | Finds `mov.w` literal CAN IDs |
| `find_soc_table.py` | Locates the SOC band table in images |

None of the scripts embed firmware bytes.
