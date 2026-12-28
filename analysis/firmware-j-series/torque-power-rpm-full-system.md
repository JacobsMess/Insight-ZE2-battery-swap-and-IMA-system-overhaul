# Torque / power / rpm control: full-system map + flash patch plan

Date: 2026-12-28
Scope: Honda Insight ZE2 (RBJ) IMA — PCM 37805, CVT 37806, DMCM 1K001, BECM 1K101.
Images analysed: PCM 37805-RBJ-3150 (= 3090/3160 code), 37805-RBJ-J580; CVT 37806-RBJ-3170/590;
DMCM 1K001-RBJ-J540 (J040 in the logged car); BECM 1K101-RBJ-J550 (J060 calibration variant noted).
All flash images are based at 0x8000 (PCM/CVT) — addresses below are as in the source analyses.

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
| 0x231 | BECM | B0 8 status flags; B2B3 SOC (0.01 %); B4B5 pack current (0.1 A, I); B6 b5:4 counter | V/I |
| 0x261 | BECM | B0B1 torque limit max (assist), B2B3 min (regen), 0.02 Nm; B4 b5:4 counter | V |
| 0x307 | BECM | B0 SOC/100 (integer %); B1 b7 flag, b6:0 temp (0.1 °C, −40 offset); B2B3 SOC copy; B4 b5:4 counter | V/I |
| 0x13D | CVT | CVT total-torque ceiling (175 Nm in stock) | V (as noted in stage-2 patch) |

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
Applied through `clamp(x, 573A, 5738)` to every torque target (EV target 592C, assist/regen 57E0/57EA/57EE, 5824).

**Battery power cap** (`0x83770`, `0x18338`):
```
min( 0x169 B4B5, 0x179 B2B3, 13000 W )
```
0x18338 holds 0x32C8 = 13000. Nearby: 0x18330=2300, 0x18332=2500, 0x18334=3000, 0x18336=8000. [V]
[I, strong] ⇒ 0x179 B2B3 is discharge power limit in W, 1 W/LSB.

### 2.3 SOC and EV window
- SOC = 0x231 B2B3 clamped 0..32767 → FFFF4646 (0.01 %). ~50 readers (band logic, map selection). [V]
- **SOC band table 0x18286** (0.01 %, 12 values):
  `8000, 7500, 3000, 2501, 5000, 4500, 8000, 7000, 5500, 4500, 1000, 5500`
  (verified bytes at 0x18286 in 3150: 1F40 1D4C 0BB8 09C5 1388 1194 1F40 1B58 157C 1194 03E8 157C)
  EV cruise allowed only in the 50/45 % band (band 4). Same table in all images. [V]
- 0x179 B2B3: must be > 2000 W to permit EV (1500 W to stay) — 0x8A0C4. [V logic, I unit]

### 2.4 EV cruise (fuel cut + motor drive)
- Entry: all permits hold 45 ticks (cal DEB0), 100-tick lockout (DEB2); from decel fuel cut at rest.
- rpm window: target idle + 100 (min 1000/950) to 3200/3000 (cal DE7C–DE8E, DE3C).
- No upper speed limit; speed minimums DE68–DE72 (25/22 or 18/15 or 15/12 km/h).
- Model catalyst ≥ 300/250 °C (DEAC/DEAE), intake/barometric (DE96/DEA0, DE40), VSA, valve-pause, 480-tick limit (DED8).
- Exit when pedal `4668` ≥ 16 (cal 16F78) AND demand > EV torque budget + friction (10 Nm hysteresis).

**EV power budget** (turned into torque at rpm, T = 477·P/rpm: caps by min with 0x141/0x261):
- Table `0x1BD66` (SOC rows 40/45/60/70/80 %, 10 speeds each):
  SOC ≤ 60 %: **3000 W**; 70 %: **6000 W**; 80 %: **8000 W** — flat across 10–100 km/h.
  Verified bytes: 0x1BD66.. 0x0BB8 (3000), 0x1BDA4.. 0x1770 (6000), 0x1BDB8.. 0x1F40 (8000).
- Alt table `0x1BE80`: 2750 W below 60 km/h, 3000 above (flag 781C & 7823 > 8).
- (0x1BE6C is the descriptor pointing to the 1BD66 data.)

### 2.5 PCM-relevant calibration addresses

| What | Addr (3150 family) |
|---|---|
| hard torque cap ±100 Nm | 0x1824C / 0x1824E |
| power cap 13000 W | 0x18338 |
| power thresholds | 0x18330..0x18336 |
| SOC band table | 0x18286 |
| EV budget table (`1BE6C` data) | 0x1BD66 (3000), .. 0x1BDA4 (6000), 0x1BDB8 (8000) |
| alt EV budget (`1BE80` data) | check descriptor / 0x1BE6C refs |
| EV pedal exit threshold (40 counts) | 0x16F78 |
| EV time limit (480 ticks) | 0xDED8 |
| EV entry delay / lockout | 0xDEB0 / 0xDEB2 |
| EV rpm floor block | 0xDE7C–0xDE8E, 0xDE3C |
| EV speed mins | 0xDE68–0xDE72 |
| assist/regen maps | 0x18250 / 0x1825C |
| SOC factors | 0x18354 / 0x18360 |
| regen power limit −10700 W | 0x18372 |
| SOC fade | 0x18380 |
| EV budget (alt) | 0x1BE80 + data referenced by descriptor |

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
- 0x169 PI trim: gains 0x18930–0x18936, correction ±1210 (≈±12 Nm).
- Battery path: only if gp+4667=1 (J540 only) — tunnel private bytes 41–44 from BECM J550+;
  defaults 13000 / −10700 (0x187A2/4).
- Reports **0x141** actual/max/min. **Ignores 0x179.**

---

## 4. BECM (1K101)

- Builds **0x261** (0x51190):
  - normal: max = 0x123B0/2 = 5000 (100 Nm), min = 0x123B2/2 = −5000;
  - special state (flag 0x80570B): max forced 0, min tracks 0x115 request.
  → 0x261 is a hard ±100 Nm ceiling and can force no-assist during BECM conditions. [V]
- Allowances (J550): discharge 0x804688 (from 0x804676) → 0x169 B4B5; charge 0x80468C (0x804682) → 0x169 B2B3;
  second pair 0x80468A / 0x804686 → 0x179 B0B1 / B2B3. Guards at 0x1DC24 (688 ≥ 68C, 686 ≥ 68A).
- Also 0x231 (SOC, current), 0x307 (SOC, temperature), 0x169 B0B1 = battery power.
- SOC computation: tables and maps in mcm.md §1d; Coulomb counting/voltage reset **not traced** [open].
- Internal protection state machine (our 2026-12-28 pass): 7 cell taps (count byte 0x147A3=7), 3
  temperature channels (3-slot arrays 0x8070D7/DA/EA, NTC table 0x14976, thresholds 0x150FE=200 → 20.0 °C,
  0x15102=0), threshold constants at 0x10C00–0x10C30 and 0x12AC0–0x12F00, classifier ±300/±3000 (FUN_0002D570).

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
  — the maps are the binding limit; the PCM 13 kW cap and the BECM allowances are not active.
- Torque chain: PCM min(map, 0x261, 0x141) then DMCM min(max) with its own maps/clamps/thermals.
- BECM only influences if 0x261 or 0x169/0x179 change (and 0x169/0x179 reach DMCM only with J550 tunnel bytes).

---

## 7. Flash patch sets (already in `tools/pcm-flash/patches/`)

Apply with `patch_rwd.py` (it verifies the stock values, keeps patches in the calibration area,
fixes the 0x8400 balance byte, rebuilds the RWD, and re-decrypts to verify).

| File | What it does | Prereq |
|---|---|---|
| `canary.json` | +1 byte: EV budget last cell 8000 → 8001 W. Proves the PCM accepts a rebuilt RWD. No effect. | Stock any J-series |
| `motor-first-stage1.json` | SOC-scaled EV power budget (W): rows SOC 40/45/60 → 5000; 70 → 6000?; 80 → 8000?; both budget tables get same values. Safe on stock MCM; DMCM ~10 kW still binds. | Stock MCM |
| `motor-first-stage2.json` | Motor 120 Nm cap, ~20 kW assist, 18 kW regen, 15 kW battery charge, EV budget up to 20 kW. Requires Open-sight MCM to report higher limits in 0x141/0x261/0x169/0x179. CVT 175 Nm ceiling still applies. | Open-sight MCM |

**Balance byte:** every 1 MB PCM image sums to 0 mod 256. Byte 0x8400 is the per-version balance byte;
patch_rwd.py fixes it. No checksum routine was found in the application (flasher/boot block likely checks).

**Also required for full effect:**
- BECM allowances (0x169/0x179) only reach the DMCM through J550 tunnel private bytes; on J060 they're zero
  → the J540 battery path falls back to 13 kW / −10.7 kW defaults.
- 0x261 stays ±100 Nm until the BECM is replaced/emulated (special state forces assist 0).
- CVT needs 0x141 + 0x179 present (checksum/counter valid); J-series needs 0x179 B2B3 ≥ 1500.

---

## 8. Procedure and safety

1. Bench: back up stock RWD (`pcm_diag.py backup`), confirm SHA-256, use a spare PCM first.
2. Apply canary → verify acceptance/flash → then stage1 (stock MCM) → then stage2 only with Open-sight MCM.
3. `preflight.py edited.RWD --backups ...` must exit 0 before every flash (voltage 12.5–14.8 V, exact version).
4. Check after flashing: 0x141/0x169/0x179/0x261 present and sane, no FFFF6D9A latch, CVT reason code 54 absent.
5. Risks: stage2 raises torque past the stock motor/inverter design point (stock clamp 100 Nm, Id/Iq tables end
   at 100 Nm); CVT belt clamp is sized on actual torque — if the MCM delivers more than reported, the CVT
   under-clamps. Motor/IGBT hardware ~300 A peak assumed; margin unknown. Keep 0x179 B2B3 above 1500 W on J-series CVT.
   Reflash PCM needs the 0x8400 balance byte fixed (patch_rwd.py does it).

---

## 9. Open items

- Which EV budget table is live (781C/7823) — needs live RAM read or SOC MITM test.
- BECM SOC counting and voltage resets; DC-DC link; DMCM current-sensor gain; traction-control path.
- 0x179 word order (charge/discharge) disagreement with community source.
- 0x261 special-state trigger source.
