# "EV cruise" on a slider: foot off the pedal, motor torque from a slider, cancel on brake (12 Dec 2026)

**Idea.** Keep the accelerator at rest so the PCM sees a coast. It cuts fuel and closes every valve (all-cylinder idle). A slider then sets the motor's drive torque instead of the PCM. The torque is cancelled on brake, on any pedal press, on a fault, or below a set speed or SOC.

**Inputs.** The PCM image is 37805-RBJ-3150 (code is identical to 3090 and 3160). The raw 1 Dec SavvyCAN logs are used: IMA-CAN `can1` at 10 ms, and the F-CAN/HDS `can2` synced CSV. The earlier reports this builds on are [ev-full.md](ev-full.md), [ev-permits.md](ev-permits.md), [cvt-torque-path.md](cvt-torque-path.md) and [ima-control-overview.md](ima-control-overview.md).

**Confidence tags.** **V** = read from the code or measured in the logs. **I** = inferred. **?** = open.

## Verdict

**It's feasible, and it's simpler than chasing the PCM's own EV mode.** With the pedal at rest, three of the stock EV mode's limits no longer apply:
- the pedal-demand exit;
- the 3 kW EV power budget;
- the SOC ≥ 50 % band.

Everything left is a property of the coast fuel cut itself:
- a minimum speed of about 22–25 km/h;
- a cumulative time cap on cylinder idle;
- a modelled catalyst temperature limit;
- the battery.

The PCM has no check that the motor's actual torque matches its request, so it won't set a code or go into limp mode (V for what was searched).

Sondair already ran this on an HCH2: EV to 40 mph with fuel cut and valves closed (§0).

The smallest working version is a **`0x115` torque substitution** in the existing logger v2 inline mode, on the **stock MCM**, with a hard-wired brake input. Open-sight gets the same feature natively later.

**The one real unknown is the time cap.** It's 480 ticks of a task whose period isn't known. The logs show at least 16.4 s. If the cap turns out to be about 20–30 s, cruising becomes a sawtooth: EV, then a few seconds fuelled, then EV again. One calibration byte fixes it (`DED8`). It can be measured for free on a long, gentle downhill coast (§6).

| | Window | Basis |
|---|---|---|
| Speed, low end | Enter at ≥ 25 km/h, drop out below 22 km/h (other modes: 18/15 or 15/12 km/h) | V, cal `DE68–DE72` |
| Speed, high end | No firmware limit. Engine rpm must stay ≤ 3000; the CVT holds about 1100–1350 rpm in coast and EV | V |
| Practical speed on the stock MCM | Level-road hold up to about 80–90 km/h (DMCM maps give about 8–11.5 kW) | I, road-load estimate §5 |
| Sweet spot | 30–70 km/h (2–5 kW from the battery) | I |
| Duration | Cumulative cylinder-idle cap of 480 ticks (≥ 16.4 s seen), catalyst model, battery energy | V logic, ? period |

## 0. Prior art: this has been done before (from [peter-perkins-imacc.md](peter-perkins-imacc.md))

- **Sondair, HCH2 (CR-Z forum F9 #297).** He used a PC MITM that kept pushing IMA power while the car's cruise control was on.
  - In his words, "the ECM now thinks it's running down a hill and applies fuelcut and valves-close automatically".
  - He got EV to 40 mph, with 1–2 km range on the stock pack.
  - **That is this idea, proven on a car with the same IMA generation.** It supports §1 and §2: extra motor torque keeps the PCM in fuel cut and valve-close, and it set no codes.
- **Peter Perkins, IMAC&C (CR-Z/G2).** It rewrites only `0x115` at the IPU cut.
  - The early builds used a **centre-zero 0–5 V slider**: 2.6–4.5 V = assist, 0.5–2.5 V = regen. A voltage out of range disables it, and the slider must be at centre at key-on. Later builds used two buttons.
  - The torque ramps at 100 points per frame (about 0.4 s to full). With nothing pressed, the frame passes through untouched.
  - 1500+ miles with no IMA errors.

**What we reuse:**
- substitute `0x115` B1B2 only, recompute the Honda nibble checksum and keep the counter;
- the slider conventions: out of range = off, and it must be at zero before arming;
- a ramp-in.

**What we change,** because of the problems Peter reported:
1. **Ramp out to the PCM's value.** Don't step straight to pass-through.
   - Peter's "jolt" came from the step back to the PCM's value.
   - He also found **the PCM winds up an unmet request**: it asked for more regen while the MITM gave assist, and gave "a sudden big kick of regen" on release.
   - The ZE2 PCM's request is rate-limited from its own last output (`5942` → `592C`), not from actual torque, so wind-up from that path is unlikely (I). Ramp out anyway: about 0.3 s toward the PCM's live value.
   - **Brake is the exception:** pass through at once, because PCM regen is what's wanted then.
2. **Never force the mode byte or the engine-running bit** (IMAC&C forces b0 = 0x40 and b5 = 0x41). Substitute only when the PCM already sends mode 0x40. That keeps auto-stop and stationary states out.
3. **Add the interlocks IMAC&C lacks:** brake, pedal, gear, speed, and the PCM's own cut flags (§4).
4. **Use the full s16 field, capped by `0x141` max.** IMAC&C used a 12-bit model capped at 4095 ≈ 82 Nm.
5. **The CVT keeps seeing the PCM's `0x115`,** as with IMAC&C. Our firmware read shows the CVT clamps on max(actual, request), so truthful `0x141` actual covers it (§2).

A regen side on the slider (Peter's lower half) is an easy addition later. It isn't needed for EV cruise.

## 1. Decel fuel cut / cylinder idle: entry and exit

The stock EV mode and decel fuel cut are **the same state machine**: master permit `7137` → fuel-cut state `713F` → cylinder-idle sequencer `715A`/`7154` (details in [ev-full.md §2](ev-full.md)). EV is only that state plus a positive motor target from the PCM. With the pedal at rest the PCM asks for regen instead, and the slider replaces that request.

### 1.1 Permits that still matter with the pedal at rest

| Permit | Condition (enter / stay) | Cal | Matters for the slider? |
|---|---|---|---|
| Pedal | `7802` pedal-pressed clears only when the pedal word is 0. With it clear, the EV budget term `78E8` is ignored | 16F78 | **No: foot off removes the demand exit** (V) |
| SOC ≥ 50 / 45 % | Gates the PCM's *own* positive EV torque only | 1BD5E/1BD60 | **No.** Cylinder idle ran at SOC 27.6–32 % in the log (episodes at −24.8, 16.4, 47.0, 52.5 and 598–604 s), V |
| Speed | VSS ≥ 25 / 22 km/h; 18/15 or 15/12 under flags `7888`/`7123`/`7127` | DE68–DE72 | **Yes: the low end of the window** (V) |
| rpm floor | ≥ idle target + 100, minimum about 1100 enter / 1050 stay; `7144` needs > 1000 / 950 | DE7C–DE8E | Only near the speed floor. The CVT holds 1100–1250 rpm in coast (V, logs) |
| rpm ceiling | ≤ 3200 / 3000 | DE3C/DE3E | No: coast rpm is far below it |
| Time cap `7142` | Counter `4C34` +1 per tick while cylinders idle, −8 per tick otherwise. Inhibit at 480 and cleared at < 1 | DED8/DEDA/DEDC/DEDE = 480/1/8/1 | **Yes: see §1.2** (V, re-read at 0x594A8) |
| Catalyst model `713D` | `4B52` ≥ 300 °C enter / 250 °C stay | DEAC/DEAE | Yes over long runs. With the valves shut the cat cools slowly, but the model wasn't traced (I) |
| BECM discharge allowance | No PCM threshold; `0x179` B2B3 caps the power | 83770 | Yes, as a battery limit the slider must respect: stock BECM gives 0 W at SOC ≤ 22 %. That's a natural floor |
| Regen-absorb `78EA` | The lower motor window (`0x169`) must be able to absorb friction and regen | 1946C/E | Yes at very high SOC, when the regen window shrinks |
| Hard-decel inhibit `7140` | Δspeed/Δrpm | DEB8/DEC0/DEC4 | Only on hard braking, which cancels anyway |
| Faults, ECT > 60 °C, baro > 58.5 kPa, VSA status `0x1AA` | | DE42, DE40 | Must hold |
| `7136` ISC, `713C` MAP/load | | DE3A, DE96–DEA0 | Needed on entry only; frozen while idling |

**Entry timing (V, log).** The typical delay from the pedal reaching rest to fuel cut is **0.36–0.41 s** (16 of 31 cuts; the rest were waiting on another permit, or the pedal reached rest in steps). The slider must wait for the PCM's cut flags before adding torque (§4).

**Exits seen with the pedal at rest (V, log).** All are explained by the speed or rpm floors, or by braking regen:

| Cylinder idle | Duration | rpm at exit | `0x115` at exit | Likely cause |
|---|---|---|---|---|
| 16.4–21.7 s | 5.3 s | 1249 | −16 Nm | Speed floor (the CVT holds about 1200 rpm down to 20 km/h) (I) |
| 130.0–133.4 s | 3.4 s | 993 | −18 Nm | rpm floor |
| 388.2–404.0 s | 15.8 s | 1190 | −45 Nm (braking regen) | Speed floor while braking (I) |
| 554.4–560.8 s | 6.4 s | 1064 | −12 Nm | rpm/speed floor |

### 1.2 The time cap

- The logic is V. The tick period isn't known: the task that runs `0x59438` is dispatched from code above 0x80D08, and its timer setup is in the boot block, which isn't in the RWD.
- **Lower bound:** the longest logged episode is 16.4 s (459.8–476.2 s), and it ended on the pedal. So 480 ticks ≥ 16.4 s and the tick is ≥ 34 ms.
- **Recovery:** the counter drops 8× faster than it rises. A cap of T seconds therefore needs about T/8 seconds fuelled to clear, plus the 45-tick entry delay.
  - Example (I): with a 50 ms tick that's 24 s of EV, then about 3.4 s fuelled, then EV again.
- **Fix if it binds:** raise `DED8` (0x0DED8, u16, 480) with the existing `patch_rwd.py` flow, and rebalance 0x8400. Measure first (§6).

## 2. Does the PCM check actual motor torque against its request?

**No fault or limp-mode path was found (V for what was searched).** These are every reader of `0x141` B4B5 actual torque (`FFFF4632`), and the `0x141` B6 flags (`6D54–6D59`):

| Reader | What it does |
|---|---|
| 0x579F8 | `4C78` = \|actual − `5942` request\|. Together with ECT, speed, state `705F` = 5 and stability terms, it qualifies a hold timer that sets **`7184`**. `7184`'s only reader is the `0x173` B0 packer (0x4DDEC), so it's a status bit to the MCM. The threshold is 150 = 3 Nm (cal E2F2). Its meaning is probably "steady cruise", for learning (I). A mismatch just keeps the bit at 0 |
| 0x88350 | `58F4` = `58F6` + actual: a torque sum in the motor-arbitration block (I) |
| 0x824F4–0x8273E | IMA manager limits, using motor rpm `4628` |
| 0x916E2, 0x937F8, 0x94DCC | Data-list/snapshot serialisers (read and push, with no compare) |
| `6D54–6D59` | MCM status flags, decoded from `0x141` B6. A replacement MCM sets these itself |

Other points:
- **The real constraint is the CVT, not the PCM.** The CVT clamps the belt on max(\|`0x141` actual\|, \|`0x115` request\|) + 1–8 % ([cvt-torque-path.md](cvt-torque-path.md)).
  - With the slider, the PCM's `0x115` is negative (regen) and the motor's actual torque is positive. The CVT takes the larger magnitude, so it's covered **as long as `0x141` reports the real torque**.
  - **Never rewrite `0x141` B4B5.**
  - **Don't forward the substituted `0x115` to the PCM/CVT side.**
- `0x141` timeout latches the MCM values to 0 in the PCM until the next key cycle (pcm-cvt.md). Inline forwarding must not drop frames.
- The stock MCM's own checks see the substituted request and a matching actual, so there's nothing for them to flag (I).

## 3. CVT ratio: coast versus EV

From the logs (V), with the CVT in D:

| Speed band | Coast, fuel cut, pedal 0 | Coast, fuel cut, braking | Stock EV, light pedal | Fuelled cruise |
|---|---|---|---|---|
| 10–20 km/h | 1102 rpm | 1261 | 1188 | 1075 |
| 20–30 km/h | 1187 rpm | 1278 | 1367 | 1132 |
| 30–40 km/h | 1134 rpm | 1305 | 1324 | 1164 |

Also, cylinder idle in `can1` ran at 1060–1350 rpm whether the motor was regenerating or driving (V).

- **Coast does not sit at higher rpm than EV.** It's the same or about 150 rpm lower, so the earlier worry was wrong for 10–40 km/h.
- The CVT holds about 1100–1200 rpm in coast, which keeps the engine above the fuel-cut rpm floor (I).
- Crank drag with the valves shut is friction table 1AE3C, 4.6–5.8 Nm at 1000–2000 rpm. That's about 0.6 kW at 1150 rpm, the same as stock EV.
- The CVT picks the ratio from its own maps, using the PCM's `0x12F` demand (read in ratio logic at 0x5A8CE). With the pedal at rest that demand stays at coast level, so the ratio should follow the coast schedule however hard the motor pushes (I).
- **Not covered:** neither log has coast data above 40 km/h, so the highway coast ratio is unmeasured (?).

## 4. Minimal implementation path

### Stage 1: `0x115` substitution on the stock MCM (logger v2, inline mode)

Logger v2 inline mode already forwards IMA-CAN both ways and rewrites `0x115` with the Honda checksum (`main/rewrite.c`, `req_gain`). Add an `evslider` override.

**Torque rule.** On frames going to the MCM, replace `0x115` B1B2 with T = min(slider, `0x141` B0B1 max, cap), in mode 0x40 only. Re-seal the checksum.
- Ramp up at about 20 Nm/s.
- On cancel, ramp to the PCM's own value in about 0.3 s, then pass through.
- On brake, pedal, a fault or a timeout, pass through **within one frame**.

**Arm conditions.** All must hold, and all except the switch and brake are already on IMA-CAN:
1. A physical arm switch is on, and the slider is above about 2 Nm.
2. **The PCM is in cut:** `0x17D` D3 bit0 = 1 **and** `0x173` D2 bit7 = 1.
3. **The pedal is at rest:** `0x12F` B6 (APP-B/4) ≤ 25.
4. **The brake is off:** a hard-wired brake-light switch on a GPIO through an opto, failing safe as "braking". The brake is on F-CAN `0x17C` B4 b0, but both CAN channels are on IMA-CAN in inline mode. The PCM doesn't put the brake on IMA-CAN (V: the `6B46` readers include the 0x17C builder and no I-CAN builder).
5. `0x13D` gear = D.
6. `0x231` SOC is above a floor you set, and `0x179` B2B3 > 2000 W (our margin, not a PCM requirement).
7. No `0x141` B6 fault flags, and no CAN timeout over 50 ms.

**Cancel rules.**
- Cancel on any arm condition failing.
- Cancel on the PCM leaving the cut. `0x173` D1 bit6 gives about 0.34 s warning.
- The slider must return to 0 before it can re-arm.

**Slider hardware.** A potentiometer on an ESP32 ADC pin, plus an arm switch. As in IMAC&C, a reading out of range = off, and the slider must be at 0 before it arms. Insight Live can show the state.

**Torque limit.** The stock DMCM delivers up to its J040 maps (about 8–11.5 kW, 100 Nm). Cap the slider at about 40 Nm to start.

### Stage 2: Open-sight

The same logic runs inside the VCU. It has F-CAN, so the brake comes from `0x17C`. It reports real torque in `0x141`, and the power limit becomes the Captur pack's.

### Optional PCM calibration, only if §6 shows the cap binds

| Change | Cal | Value |
|---|---|---|
| Cylinder-idle time cap | `DED8` | 480 → for example 32767 |
| Lower speed floor | `DE68–DE72` | 25/22 → for example 20/17 km/h |

Keep the rpm floors as they are.

## 5. Energy and speed estimate (I)

The road load is estimated with m ≈ 1250 kg, Crr 0.009 and CdA ≈ 0.62 m². To get battery power, add about 0.6–1 kW of crank drag and use about 85 % electric efficiency.

| Speed | Road load | Battery power |
|---|---|---|
| 50 km/h | 2.5 kW | ~3.7 kW |
| 80 km/h | 6.5 kW | ~8.5 kW |
| 100 km/h | 11 kW | ~14 kW |

- **Stock MCM:** the DMCM limit (8–11.5 kW) and the BECM allowance (9.5–13 kW) put level-road hold at about 80–90 km/h. The worn stock NiMH has only about 0.2–0.3 kWh usable, which is minutes of cruising.
- **Captur 34S2P (about 1.2 kWh, roughly 0.8 kWh usable):** about 13 minutes at 50 km/h.

## 6. Tests, in order

1. **Time cap, free, no hardware.** Log IMA-CAN with the logger in tap mode on a long, gentle downhill at steady speed (above 30 km/h), pedal at rest, no brake.
   - If cylinder idle (`0x173` D2 b7) drops with nothing else changing, the run length is 480 ticks. That gives the cap and the tick period.
   - If it never drops in 60 s or more, the cap doesn't matter.
2. **Highway coast ratio.** Log F-CAN and IMA-CAN together while coasting at 60, 80 and 100 km/h (`0x17C` rpm, `0x158` speed).
3. **Stage 1 on the stock MCM, bench first.** Run inline forwarding with the override disarmed, then armed with the car stationary (it must refuse: speed < 25 km/h, no cut). Then do short road runs at 10 → 20 → 40 Nm. Watch `0x173` D1, `0x141` actual and the CVT for slip, and log any DTCs (PCM 0x11, MCM 0x03/0x04).

## 7. Open items

- The tick period of the `0x59438` task (§1.2).
- The catalyst model's cooling rate during cylinder idle (`4B52`, 0x54C40).
- The highway coast ratio.
- What `7184` ("steady" bit in `0x173` B0) means to the BECM. A permanent 0 while cruising on the slider might pause some BECM learning (I).

Scripts are in [scripts/ev-slider](scripts/ev-slider):
- `ci_episodes.py`: cylinder-idle episodes and exit state from the raw `can1` CSV, plus pedal-release → fuel-cut delays.
- `coast_can2.py`: coast versus EV rpm by speed band.
- `gbrscan.py`: GBR-relative RAM access scan.
