# Torque / power / rpm control: full-system map + flash patch plan

Date: 2026-12-28. **Corrected the same day** after a check against the stock images; see §10.

> **Not a flashing guide. Do not flash stage 2** (§7). Nothing here has been tested on a car or a bench PCM.

Scope: Honda Insight ZE2 (RBJ) IMA — PCM 37805, CVT 37806, DMCM 1K001, BECM 1K101.
Images analysed: PCM 37805-RBJ-3150 (= 3090/3160 code), 37805-RBJ-J580; CVT 37806-RBJ-3170/590;
DMCM 1K001-RBJ-J540 (J040 in the logged car); BECM 1K101-RBJ-J550 (J060 calibration variant noted).
PCM and CVT images are based at 0x8000, DMCM and BECM images at 0x10000.
**PCM addresses are for 3090/3150/3160 only.** J510–J550, J580 and J680 hold different data at the same addresses.
Values are from 3150; 3090 differs in calibration (for example the EV table 1BE80).

Confidence tags follow the existing project reports: **V** = verified in disassembly (and logs where noted),
**I** = inferred, **?** = open. Sources: `mcm-limits.md`, `pcm-cvt.md`, `ima-control-overview.md`,
`becm-can-map/contributed/CAN_MAP.md`, `FINDINGS.md`.

---

## 1. Signals that carry torque / power / rpm (I-CAN, 500 kbit/s, 11-bit IDs)

| ID | From | Meaning (bytes) | Conf |
|---|---|---|---|
| 0x115 | PCM → MCM | B0 mode (0x21 start, 0x22 idle, 0x23 auto-stop, 0x40 drive); B1B2 torque request (0.02 Nm); enable bits B5 | V/I |
| 0x141 | DMCM (BSW-gatewayed by BECM on NiMH) | B0B1 max available torque, B2B3 min available, B4B5 actual torque (0.02 Nm); B6 flags, B7 b5:4 counter | V |
| 0x169 | BECM | B0B1 battery power (0x806AA8); B2B3 charge limit; B4B5 discharge limit; B6 flags | V/I |
| 0x179 | BECM | B0B1 charge/regen power limit, B2B3 discharge/assist power limit (W, 1 W/LSB, I); B4/B5/B6 status; B7 b6 flag, b5:4 counter | V/I |
| 0x231 | BECM | B0 8 status flags; B2B3 SOC (0.01 %); B4B5 accessory power in W, mostly the DC-DC load (battery power minus inverter power, ±5000); B6 b5:4 counter | V/I |
| 0x261 | BECM | B0B1 torque limit max (assist), B2B3 min (regen), 0.02 Nm; B4 b5:4 counter | V |
| 0x307 | BECM | B0 usable SOC width (%), not SOC; B1 b7 valid flag, b6:0 battery temperature (1 °C per count, −40 offset); B2B3 rescaled SOC (0.01 %); B4 b5:4 counter | V/I |
| 0x13D | CVT | B5B6 total-torque ceiling: 8750 (≈175 Nm), 5250 in a reduced mode | V, unit I |
| 0x41B | CVT | B1 road slope, signed, ≈ 512 × sin(slope), uphill positive (§2.4) | V arithmetic, I meaning |

Every frame: last byte b5:4 = rolling counter, b3:0 = Honda checksum (`sum nibbles + ID nibbles + 8`, negate).
PCM latches **one fault FFFF6D9A** if any of 0x111/0x141/0x169/0x179/0x231/0x261/0x307 is missing or invalid;
while latched all MCM decoders return "invalid" (zero assist/regen). Latch clears only at init.
CVT needs only 0x141 and 0x179 (same checks).

---

## 2. PCM (37805) — request builder and limit gate

### 2.1 Request
- Mode from 0x115 B0 (above) and torque from 0x5942 / `FFFF5942` → sent as 0x115 B1B2.
- Final arbitration `0x89DF0` selects in order: 793C→0; 78E2→57FA; 78D3→592C (EV target); 78D2→57EE; 78D4→5824; else 0. [V]

### 2.2 Clamp chain (`0x8219C`, GBR FFFF5708) [V]
```
assist = min( assistMap[575C], 0x261 B0B1, 0x141 B0B1 )        -> FFFF5758
regen  = max( regenMap[575E], 0x261 B2B3, 0x141 B2B3 )        -> FFFF575A
hard cap: 0x1824C = 5000 (100 Nm), 0x1824E = 0xEC78 (-5000)
```
Applied through `clamp(x, 573A, 5738)` to the drive/EV target 592C and the idle targets 57E0/57EA/57EE.
The start torque 5824 has its own limits (580C/580E).

**Battery power cap** (`0x83770`, `0x18338`):
```
assist = min( 13000 W × f(SOC, speed), 0x179 B2B3, 0x169 B4B5 )
regen  = max( −10700 W × f(SOC), 0x179 B0B1, 0x169 B2B3 )
```
The assist factor matters: above 30 km/h it falls from full at 45 % SOC to **zero at 40 %**. Below 20 km/h it is
full at 30 %, 0.38 at 23–25 % and zero at 22 %. The regen factor is full to 75 % and zero at 80 %. [V]

**Efficiency maps** (17E98/17EAC/17EC0, for 84/112/134 V) turn that battery power into shaft power. Their input axis
runs from −13000 to +14000 W and holds the end value beyond that. The trim added afterwards (0x82D72, limits 0 and
−5000 on the assist side) can only reduce. So battery power above 14 kW gives no extra assist or EV torque. [V]

0x18338 holds 0x32C8 = 13000. Nearby: 0x18330=2300, 0x18332=2500, 0x18334=3000, 0x18336=8000. [V]
[I, strong] ⇒ 0x179 B2B3 is discharge power limit in W, 1 W/LSB.

### 2.3 SOC and EV window
- SOC = 0x231 B2B3 clamped 0..32767 → FFFF4646 (0.01 %). ~50 readers (band logic, map selection). [V]
- **SOC band table 0x18286** (0.01 %, 12 values):
  `8000, 7500, 3000, 2501, 5000, 4500, 8000, 7000, 5500, 4500, 1000, 5500`
  (verified bytes at 0x18286 in 3150: 1F40 1D4C 0BB8 09C5 1388 1194 1F40 1B58 157C 1194 03E8 157C)
  Same table in all images. It does **not** gate EV cruise; it blocks motor assist in the lowest band (SOC under 30 %
  entering, 25 % leaving). [V]
- **EV SOC gate: 0x1BD5E/0x1BD60** = 5000/4500 (50 % to enter, 45 % to stay), read in 0x89654 (flag `7967`). Below it the EV
  torque budget `598A` is replaced by the charge torque. [V]
- **0x179 B2B3 has no EV threshold.** It caps assist and EV power directly (§2.2). The 2000/1500 W check at 0x8A0C4 sets `794B`,
  which only feeds `7947`: pedal released and speed at or below about 5 km/h (3 km/h once above). `7947` forces the torque
  request to **zero** (0x895B4), so it is a near-standstill function. [V logic, I units]

### 2.4 EV cruise (fuel cut + motor drive)
- Entry: all permits hold 45 ticks (cal DEB0), 100-tick lockout (DEB2); from decel fuel cut at rest.
- rpm window: about 1100 to enter and 1050 to stay (target idle + margin, floor 1000/950) up to 3200/3000 (cal DE7C–DE8E, DE3C).
- No upper speed limit; speed minimums DE68–DE72 (25/22 or 18/15 or 15/12 km/h).
- Model catalyst ≥ 300/250 °C (DEAC/DEAE), intake/barometric (DE96/DEA0, DE40), VSA, valve-pause, 8 minute limit (DED8).
- Exit when pedal `4668` ≥ 40 (cal 16F78; clears only at 0) AND demand > EV torque budget + friction (10 Nm hysteresis).

**EV power budget** (turned into torque at rpm, T = 477·P/rpm in 0.02 Nm units, then capped by 5738 and by the battery-power window 594C):
- **Normal table `0x1BE80`** (data 0x1BDCA), SOC rows 40/45/60/70/80 %, W:

  | SOC | 10 km/h | 20 | 30 | 40 | 50–100 |
  |---|---|---|---|---|---|
  | up to 70 % | 3500 | 5000 | 5300 | 6000 | 3000 |
  | 80 % | 3500 | 5000 | 5300 | 7000 | 7000 |

  In 3090 this table is 2750 W up to 60 km/h and 3000 W above, at every SOC.
- **Second table `0x1BE6C`** (data 0x1BD66): 3000 W up to 60 % SOC, 6000 W at 70 %, 8000 W at 80 %, the same at every
  speed. Rows start at 0x1BD66, 1BD7A, 1BD8E, 1BDA2 (6000) and 1BDB6 (8000).
- **Selection** (0x89816–0x89840) [V]: 1BE6C only when `781C` ≠ 0 and `7823` > 8, otherwise 1BE80.
  - `781C` (0x831C4) needs SOC > 70 % (stays to 65 %, cal 1826A/1826C) and `7823` > 8 (stays at > 7).
  - `7823` is a level from 5 to 10 made from the signed byte 0x41B B1 (`6D94`), thresholds 1827A–18283. It goes from
    8 to 9 at −24 or lower and back at above −16. It updates only above 15 km/h (12 to stay) and after a delay.
- **0x41B B1 is road slope** [V arithmetic, I meaning]. CVT 0x5587C: (drive force `8412` − resisting force `8604`) × 512
  / 13900, clamped to a signed byte and low-pass filtered. `8604` (0x463BE) sums rolling resistance (1.3 % of 13900),
  a speed table (0x1442C), 14312 × `8A64` (a speed difference, taken as acceleration) and one more term (`8244`/`8246`,
  not fully identified). So 1BE6C is used at high SOC on a descent of about 5 % or more, until it eases to about 3 %.
  Log check (can1, 1 Dec 2026): all 2300 frames have valid checksums. The value runs from −38 to +46 (−7.4 to +9.0 %), changes
  gradually, reads 0 until the car first moves, and holds one value through every engine-off stop. That fits road slope. There is no
  independent slope measurement to compare with, and the table switch was not exercised: SOC > 70 % with a byte of −24 or lower
  lasted about 2 s, with EV off. Every logged EV frame with positive torque was between −1.4 and +5.9 %, where 1BE80 applies.

#### 2.4.1 What else the road slope changes (30 Dec 2026)

Read from the 3150 code; not tested on a car or bench. Levels from 0x82FD2, with a 200-count steady time (18274) and a
150-count hold (18284). Slope is the raw byte / 512.

| Level | Starts | Ends |
|---|---|---|
| 5, steep climb | above 77 (15 %) | 59 or below |
| 6 | above 56 (11 %) | 40 or below |
| 7 | above 28 (5.5 %) | 16 or below |
| 9, descent | −24 or below (4.7 %) | above −16 |
| 10, steep descent | −68 or below (13 %) | above −52 (10 %) |

**Descent: regen without the brake pedal.** In 0x87602, level 10 adds table `0x1BA18` (W against speed, axis 0x1B764, data
0x1B9D4) to the regen target. The brake switch and brake pressure are not checked [V].
- It is one fixed step, moved in at 500 W per pass (1B718/1B71A), not a value that follows the slope.
- The usual limits still apply: battery, motor, 10.7 kW, and the fade to zero from 75 to 80 % SOC. The pedal must be released.
- **All zeros in 63 of the 67 PCM files in `firmware/stock-rwd`, 3150 and 3160 included.** J510, J520, J610 and J620 hold
  0, −1000, −3000, −3000, −3000, 0 W at 0, 8, 15, 25, 35, 50 km/h. The J510 code has the same level 10 test.
- Speeds past 50 km/h use the 50 km/h value.
- The 1 December log only reached −38, so level 10 never occurred. Using the table on milder descents also needs 1827A/1827B
  (−52/−68) moved. Those two bytes only separate levels 9 and 10, and the table is the only level 10 test found.
- Coast regen on any road, also without the brake, is table 1B644: 0 W at 20 km/h to −5500 W at 90 km/h.

**Climb: no extra assist.** Flag `781E` is set at levels 5 to 7 once SOC falls below 55 %, until it is back at 60 %
(1826E/18270) [V]. While it is set, the PCM protects the battery:
- Cruise assist is blocked at levels 5 and 6: the demand threshold becomes 20000 (19800), above full load (16660). Level 7 uses 198C4.
- High-load thresholds change to 19CBC (level 5), 19CF8 (level 6) or 19CE4 (level 7), which need more demand at low SOC.
- The quick-press burst is half as long at level 5 (19958), and launch assist needs more demand (19A00 at
  level 5, 19A28 at levels 6 and 7).
- The engine charging factor becomes 1.1 (186EE).

Every assist path still needs demand from the accelerator or cruise control. Idle stop is blocked at level 6 or below (18A00).
How the CVT uses its own slope value for ratio control is not traced [?].

### 2.5 PCM-relevant calibration addresses

| What | Addr (3150 family) |
|---|---|
| hard torque cap ±100 Nm | 0x1824C / 0x1824E |
| power cap 13000 W | 0x18338 |
| power thresholds | 0x18330..0x18336 |
| SOC band table (not the EV gate) | 0x18286 |
| EV SOC gate, enter / stay | 0x1BD5E / 0x1BD60 |
| EV budget, normal table 1BE80 | data 0x1BDCA |
| EV budget, second table 1BE6C | data 0x1BD66 (3000), 0x1BDA2 (6000), 0x1BDB6 (8000) |
| EV table selection | SOC 0x1826A/0x1826C, slope 0x1827A–0x18283 |
| steep-descent regen, no brake needed (§2.4.1) | table 0x1BA18, data 0x1B9D4 (all zero) |
| EV pedal exit threshold (40 counts) | 0x16F78 |
| EV time limit (480 s) | 0xDED8 |
| EV entry delay / lockout | 0xDEB0 / 0xDEB2 |
| EV rpm floor block | 0xDE7C–0xDE8E, 0xDE3C |
| EV speed mins | 0xDE68–0xDE72 |
| assist/regen power vs rpm | headers 0x18250 / 0x1825C, data 0x1822C / 0x1823C |
| assist SOC factors (fast / slow) | headers 0x18354 / 0x18360, data 0x1833A / 0x18344 |
| regen power limit −10700 W | 0x18372 |
| regen SOC fade | header 0x18380, data 0x18374 |
| efficiency maps | headers 0x17E98 / 0x17EAC / 0x17EC0, battery-power axis 0x17E48 |

---

## 3. DMCM (1K001) — the motor controller

- Inputs: HV voltage (0.05 V) and rpm.
- **Power maps P(rpm, V)** (J540: 0x1A1A8 assist, 0x1A1BC regen; table 0x19F58) → torque via
  `0x5314C`: T = P·9549/(10·rpm), s16 saturate.
- **Clamp ±100 Nm**: 0x1A3E0 / 0x1A3E2 (J540); 0x18D14 / 0x18D16 (J040).
- **Id/Iq tables** saturate at index 10 = 100 Nm: 0x1B764 / 0x1B7B8 / 0x1B80C / 0x1B860 — raising the clamp
  alone does nothing beyond this.
- Thermal: motor thermal index (0x515D8), thresholds 40.0/75.0/88.0 °C seeds (0x1893A–0x18944);
  HV-side temperature (UARTC0 0xE6/0xF8, ×10−500): ≥109 °C → ±50 Nm, release < 99 °C (0x18976/8).
- Undervoltage derate: 73.8 V → 50 V (0x1B718/0x1B71C).
- Overspeed: 6400 → 6656 rpm (0x1B714).
- Angle limits/field weakening: maps 0x1A3B8/0x1A3CC; clamps 0x1B752/0x1B754 (±4779/−4551 Q14).
- 0x169 PI trim: gains 0x18930–0x18936, correction only reduces assist or regen, by up to 1210 (≈12 Nm).
- Battery path: only if gp+4667=1 (J540 only) — tunnel private bytes 41–44 from BECM J550+;
  defaults 13000 / −10700 (0x187A2/4).
- Reports **0x141** actual/max/min. **Ignores 0x179.**

---

## 4. BECM (1K101)

- Builds **0x261** (J060 builder 0x51190, limits 0x2799C; J550 limits 0x27A8C, same logic):
  - normal: max 5000 (100 Nm), min −5000, from cal ±10000 / 2 (J060 0x123B0/B2, J550 0x125AC/AE);
  - special state (J060 `regen_block`, 0x80570B): max forced 0, min tracks the 0x115 request. It is set only in mode
    0x22, while either the high-SOC forced discharge (0x1ED08: 74 % SOC or more, charging at under 500 W, for a delay) or the
    block over-voltage response is active. It then needs a torque request of zero or more, or block over-voltage, to last a
    second short delay, which is longer in J550. See `mcm-dmcm-becm.md` §1g.
  → 0x261 is a hard ±100 Nm ceiling and can force no-assist during BECM conditions. [V]
- Allowances (J550): discharge 0x804688 (from 0x804676) → 0x169 B4B5; charge 0x80468C (0x804682) → 0x169 B2B3;
  second pair 0x80468A / 0x804686 → 0x179 B0B1 / B2B3. Guards at 0x1DC24 (688 ≥ 68C, 686 ≥ 68A).
- Also 0x231 (SOC, accessory power), 0x307 (usable SOC width, temperature, rescaled SOC), 0x169 B0B1 = battery power.
- SOC: tables in `mcm-dmcm-becm.md` §1d. Coulomb counting J060 0x2873C = J550 0x285E4; voltage corrections J060 0x2E4F4 =
  J550 0x2D8DC. Calibration values paired so far are equal.
- J550 inputs: 7 block voltages of 12 cells (count at 0x147A3) and 3 temperature channels (raw-to-temperature table 0x14976).
- Temperature sensor check (J550 0x5273C): raw reading above 4055 or below 41 (0x15104/0x15106) is out of range. 0x150FE = 200
  is almost certainly the fault delay count, **not** 20.0 °C.
- J550 0x2D570 = J060 0x2E170, the current zones used by the SOC estimate (±300/±3000, ±3 and ±30 A at 0.01 A per count).
  It is **not** a protection classifier.

---

## 5. CVT (37806)

- Decodes 0x141: max 808C, min 808E, actual 808A; 0x179: B0B1 → 80A2, B2B3 → 80A0; 0x115 request → 8080; 0x12F → 8088/8086/8082.
- CVT uses `max(actual 0x141 B4B5, 0x115 request)` in its input-torque estimate (0x473AE) → belt clamp / line pressure.
  It does **not** read 0x141 max/min or the 0x179 allowances for torque limiting (3xxx builds). [V/~I]
- J-series CVT: **0x179 B2B3 < 1500** (cal 0x16CFA) → reason code 54 inhibit (0x4A9F8/0x4FA98).
- CVT 0x13D carries a 175 Nm total-torque ceiling.
- Fault: missing/invalid 0x141 or 0x179 sets a latch (clears at init) → DTC record "MCM comms". [I]

---

## 6. What actually binds (logged car, can1.pkl)

- DMCM (behaves like **J040**) power maps reproduce 0x141 within 0.5 Nm at 91–98 % of 4,811 steady points
  — the maps are the binding limit on 0x141 in the DMCM.
- In the PCM, the allowances in 0x169/0x179 (8–11.5 kW in the logs) are below its own 13 kW cap, so they limit battery power there.
- Torque chain: PCM min(map, 0x261, 0x141) then DMCM min(max) with its own maps/clamps/thermals.
- The BECM acts through 0x261, and through 0x169/0x179, which the PCM applies directly (§2.2). The J550 tunnel bytes are only
  about how the DMCM gets those limits.

---

## 7. Flash patch sets (already in `tools/pcm-flash/patches/`)

Apply with `patch_rwd.py` (it verifies the stock values, keeps patches in the calibration area,
fixes the 0x8400 balance byte, rebuilds the RWD, and re-decrypts to verify).

| File | What it does | Prereq |
|---|---|---|
| `canary.json` | One cell of 1BE6C: 8000 → 8001 W, plus the balance byte. Proves the PCM accepts a rebuilt RWD. No measurable effect. | Stock 3150/3160 directly. Other 1 MB versions with matching tables need `--ref`; J040 (2 MB) is refused |
| `motor-first-stage1.json` | Both EV tables, W by SOC row 40/45/60/70/80 %: 3000 / 5000 / 8000 / 10000 / 12000 at every speed. On flat roads the 1BE80 half is what matters. At 45–50 % SOC it **lowers** the budget around 30–40 km/h by up to 1000 W. The stock MCM's ~10 kW still applies. | Stock MCM |
| `motor-first-stage2.json` | **Do not flash.** Meant to give 20 kW assist, 15 kW charge and 120 Nm. The efficiency maps are unchanged, so shaft power stops at about 9–13 kW above 1000 rpm (depends on rpm and voltage) and charging at 13 kW of battery power. Its assist table peaks at about 115 Nm. | Needs redesign |

Always start from the stock file: stage 2 is refused on a stage 1 file. Use a new output name, because `patch_rwd.py` does not
stop you overwriting the input.

**Balance byte:** every 1 MB PCM image sums to 0 mod 256. Byte 0x8400 is the per-version balance byte;
patch_rwd.py fixes it. No checksum routine was found in the application (flasher/boot block likely checks).

**Also required for full effect:**
- BECM allowances (0x169/0x179) only reach the DMCM through J550 tunnel private bytes; on J060 they're zero
  → the J540 battery path falls back to 13 kW / −10.7 kW defaults.
- 0x261 stays ±100 Nm until the BECM is replaced/emulated (special state forces assist 0).
- CVT needs 0x141 + 0x179 present (checksum/counter valid); J-series needs 0x179 B2B3 ≥ 1500.

---

## 8. Procedure and safety

1. Bench PCM first, following `docs/pcm-reflash-plan.md` §4: back up, flash the **unmodified** stock file, flash the canary,
   flash stage 1, then flash stock again to prove the way back. The car only after all of those pass. Not stage 2.
2. Confirm the exact version (F181) before using any address or file.
3. `preflight.py edited.RWD --backups backups` must exit 0 before every flash. It also needs an adapter (`--interface …`), or
   `--cal-id` and `--volts`.
4. Check after flashing: 0x141/0x169/0x179/0x261 present and sane, no FFFF6D9A latch, CVT reason code 54 absent.
5. Risks: stage2 raises torque past the stock motor/inverter design point (stock clamp 100 Nm, Id/Iq tables end
   at 100 Nm); CVT belt clamp is sized on actual torque — if the MCM delivers more than reported, the CVT
   under-clamps. Motor/IGBT hardware ~300 A peak assumed; margin unknown. Keep 0x179 B2B3 above 1500 W on J-series CVT.
   Reflash PCM needs the 0x8400 balance byte fixed (patch_rwd.py does it).

---

## 9. Open items

- The EV table switch on the road. It needs EV mode on a descent of 5 % or more with SOC above 70 %, ideally logging I-CAN and F-CAN together.
- DMCM current-sensor gain; traction-control path.
- 0x179 word order (charge/discharge) disagreement with community source.

## 10. What was corrected (28 December 2026)

The first version had these wrong: the two EV tables swapped and the 3090 values given for 3150; the pedal threshold (16); two EV
row addresses; the SOC factor on the battery cap; table headers listed as data; the meanings of 0x231 B4B5 and 0x307 B0/B1; the
temperature threshold and "protection" classifier in the BECM; J060 and J550 addresses mixed; the effect of 0x169/0x179;
and the stage 1 values, canary versions and stage 2 claims.
