# IMA torque and power limits: the DMCM 0x141 chain, the BECM allowances and the levers

Confidence tags:
- **V**: verified, either in the disassembly and calibration dump or against the can1.pkl log.
- **I**: inferred from code structure or naming; not proven.
- **L**: low confidence, a hypothesis.

Address notes:
- DMCM addresses are 1K001 J540 unless marked J040.
- BECM addresses are 1K101 J060 or J550, as marked.
- All images are based at 0x10000.
- Units: internal torque is 0.01 Nm and CAN torque is 0.02 Nm. Power is in W. DMCM voltage is 0.05 V (getter) or Q8 V.

Scripts are in scripts/mcm2:
- grid.py
- dmap.py
- dmcm_model.py (selected with DMCM_BIN)
- lagfit.py
- which_dmcm.py
- validate.py, which writes validation_points.csv

## 0. Headline

1. **The logged car's DMCM matches J040, not J540 (I, strong).** J040's power maps reproduce 0x141 max/min to within 0.5 Nm on 91 % and 98 % of 4811 steady points, using only rpm and voltage. J540's maps differ by about 2 Nm median in the 100–110 V, 1800–3200 rpm band.
2. **In the logs, 0x141 is purely map-limited (V).** No BECM allowance, thermal limit or private-byte limit was active. At rpm = 0 the limits are ±5000, i.e. ±100 Nm.
3. **There is a ±100 Nm ceiling in three independent places (V):**
   - the DMCM clamp, 0x1a3e0/2 in J540 and 0x18d14/6 in J040, both ±10000;
   - the Id/Iq reference tables, which saturate at index 10 = 100 Nm;
   - 0x261 from the BECM (J060 cal 0x123b0/2 = ±10000, halved to ±5000 in 0.02 Nm units).
4. **The DMCM ignores 0x179 B0–B3 (V).**
   - In J540, the battery-power limits reach the DMCM only through tunnel-private bytes 41–44, and only from BECM J550 or later. J060 sends zeros.
   - The 0x169-based PI trim runs only in 0x115 modes 0x22 and 0x40-after-not-0x22.
   - The real power cap on assist sits in the **PCM**: min(0x169 B4B5, 0x179 B2B3, 13000).
5. **Correction to mcm.md §5 line 301.** It says the "DMCM clamps assist to BECM allowances". That holds only for J540+J550 (private bytes) and for the PI trim. In J040 and in the logs, the PCM applies the allowance cap, not the DMCM (V).

## 1. The DMCM 0x141 chain (J540)

| Stage | Address | What it does | Tag |
|---|---|---|---|
| Inputs | 0x682d4, 0x681b0 | Voltage (0.05 V) → gp+3088, default 0x187d8 = 200 (10 V). rpm (source selected by 0x1a43c = 2) → gp+3082. | V |
| Power maps | assist 0x1a1a8 (table 0x19f58); regen 0x1a1bc | P(rpm, V) in W. Peaks ≈ +10 kW and −14 kW. | V |
| Power → torque | 0x5314c | T = P·9549/(10·rpm), saturated to s16 → 2606 (assist) and 2608 (regen). J040 forces rpm 0 → 1. | V |
| Battery path | 0x512a4 | Runs only if gp+4667 = 1. Inputs: tunnel b41–42 → 4722 (discharge), b43–44 → 4724 (charge); defaults 13000 and −10700. Converted battery→shaft with three V-breakpoint maps (Vbp 0x1897c = 1680/2234/2680 = 84/112/134 V; maps 0x1a16c/80/94), then to torque → 2594/2596. J540 only. | V |
| 0x169 PI trim | 0x5314c | Active when 0x169 is valid (gp+4662 = 1) and the 0x115 mode is 0x22, or 0x40 with the previous mode not 0x22. Errors: 0x169 B4B5 − B0B1 (discharge) and B2B3 − B0B1 (charge). Gains: Kp 1638 (0x18932), Ki 1311 (0x18930). Correction limited to [−1210, 0] for assist and [0, +1210] for regen (≈ ±12 Nm). Outputs → 2598/2600. | V (gating I) |
| Combine | 0x5314c | 2602 = min(2606, 2598); 2604 = max(2608, 2600). If voltage or rpm is invalid: ±10000. | V |
| Motor thermal index | 0x515d8, gp+21154 | Q14 index from torque, rpm, V and ECT. At ≥ 0.8 (13107) the limits become +100/−20 Nm (regen cut). Release at ≤ 0.2 (3277). Ramp 200/tick → 2614/2616. | V (meaning of index I) |
| HV-side temperature | gp+5344 → 2584 | Arrives over UARTC0 (0xE6/0xF8 frames, raw×10−500, 0.1 °C). Filter K 6554. At ≥ 109.0 °C the limits are ±50 Nm; released < 99.0 °C. A fault gives ±100 Nm (status 8). Ramp 200 → 2580/2582. Probably the IPM or inverter temperature (I). | V |
| Max/min | 0x5314c | max = min(10000, 2602, 2614, 2580). min = max(−10000, 2604, 2616, 2582). | V |
| Angle limits | maps 0x1a3b8/0x1a3cc | rpm × V → voltage-vector angle limits (Q14 angle, 4096 = 90°), clamped to 4779/−4551 (0x1b752/4) → gp+4564/4566. | V (meaning I) |
| To Q8 | 0x626e2 | ×2^32/100 >> 24. 3056 = max(0, ·); 3060 = min(0, ·). | V |
| Final gain | 0x5e0b4 | gain = ramp × overspeed × voltage, as follows. | V |
| | | Ramp gp+4406: falls 16/16384 per tick while the voltage angle is limited (state 2). | V |
| | | Overspeed: 1 below 6400 rpm, falling linearly to 0 at 6656 rpm. | V |
| | | Undervoltage: 1 above 73.8 V, falling linearly to 0 at 50 V. | V |
| | | min = 0 when rpm < 1. | V |
| Actual torque | 0x5e0b4 | gp+4440 = clamp(LPF(clamp(request 4424, min, max)), min, max). First-order lag K = 0.1 per tick (0x1b724). Forced to 0 in mode 0x12 or 0. | V |
| CAN 0x141 | 0x62a5a | B0B1 = max/2, B2B3 = min/2, B4B5 = actual/2 (0.02 Nm). B6 bit 5 = gp+3369; bits 4..0 = gp+3384. | V |

**Request path (I).**
- 0x115 B1B2 ×2 → gp+4872 (0.01 Nm), then × 0x1a3fc (= 2^32/100) >> 24 → Q8 Nm at gp+3404.
- The mode dispatcher calls 0x579d0 from inside 0x584e4 (0x5c232–0x5c646). It sets:
  - mode → 4416;
  - request → 4424;
  - the control-method selector → gp+4608.
- When gp+4608 = 0x21, the Id/Iq table path (0x5e3bc) is used. Values 0x23 and 0x24 branch to 0x5e590 and 0x5e59c (other current-control methods); otherwise the Id/Iq references are zeroed.
- Whether gp+4608 = 0x21 corresponds to 0x115 mode 0x21 (crank) is **not proven**. The values match, so it is I/L.
- There is no separate rate limiter beyond the LPF and the 200/tick limit ramps (I).

**J040 differences (V).**
- No battery path (0x4e5d4).
- The clamps are 0x18d14/0x18d16 = ±10000, with defaults 0x18aa4/6.
- The maps differ from J540.

## 2. Torque execution and current

- **Id/Iq tables (V).** Located at 0x5e3cc–0x5e538. Each has 21 int32 entries, 10 Nm per step, saturating at index 10 (100 Nm).

  | Torque | Id table | Id at 100 Nm | Iq table | Iq at 100 Nm |
  |---|---|---|---|---|
  | Positive | 0x1b764 | −39181 | 0x1b80c | 69530 |
  | Negative | 0x1b7b8 | −31949 | 0x1b860 | −71565 |

- **Current scaling (V).** Q8 A in power-invariant dq, so 100 Nm = Iq 272 A with Id −153 A = 312 A dq = 180 A RMS per phase (255 A peak). See [motor-model.md](motor-model.md).
- **Phase-current ADC (V).** Read from 0xFFFFF226/0xFFFFF228 (12-bit, masked 0xfff0) → gp+2058/2056. No software over-current threshold was found.
- **Hardware over-current/fault latches (L):**
  - 0xFFFFF148 bit 7 gives fault code 8 and disables the PWM via 0xFFFFF7E3 bit 1;
  - 0xFFFFF40C bit 7 and 0xFFFFF402 bit 1 are other fault latches.
- **Temperature thresholds (V):**
  - HV-side temperature: 109 °C (±50 Nm), released below 99 °C.
  - The motor thermal index is seeded from ECT, with thresholds at 40.0, 75.0 and 88.0 °C.

## 3. 0x261 (BECM → PCM torque limit)

- **Generator (V).** BECM J060 builds 0x261 at 0x51190:
  - B0B1 = 0x807a58 ← 0x8048fe;
  - B2B3 = 0x807a5a ← 0x804900.
  - These are set via setters 0x56cd8/0x56ce4, called from 0x1f028 with values computed by 0x2799c.
- **0x2799c logic (V for the code, I for its meaning):**
  - **Normal state:** max = cal 0x123b0 (10000)/2 = 5000 and min = 0x123b2 (−10000)/2 = −5000. This is ±100 Nm and matches the constant log values.
  - **Status-8 fault:** the same ±5000.
  - **Special state** (flag 0x80570b, set by 0x1ef0c–0x1efc4 with timers and thresholds 7400, 7000, 1800, −500 and 3/10 counts):
    - max is forced to 0;
    - min tracks the 0x115 B1B2 request (the BECM receives 0x115 at decoder 0x54cd4: B0 → 0x807f8e, B1B2 → 0x807b1c) plus 5;
    - on exit, min ramps back to −5000 in steps of 5 (helper 0x5ef74 = abs).
  - In short: 0x261 forbids assist and freezes regen depth during a BECM-detected condition. Candidates are cranking, a contactor or precharge event, or a voltage excursion (L).
- J550 equivalent: 0x27A8C, same code shape, same ±10000 limits at 0x125AC/0x125AE (V).
- The PCM applies 0x261 B0B1 as an extra min() on its torque map (from pcm_cvt.md).

## 4. BECM allowances and frames

- **SOC (V).** Tables and limit maps are already covered in mcm.md §1d: 0.01 % units; 0x231 B2B3 = 0x807a54, copied to 0x307 B2B3. Coulomb counting and voltage resets were **not traced**.
- **J550 allowances (V):**
  - Discharge: 0x804688 (from 0x804676) → 0x169 B4B5.
  - Charge: 0x80468c (from 0x804682) → 0x169 B2B3.
  - Second pair: 0x80468a and 0x804686 → 0x179 B0B1 and B2B3.
  - Guards at 0x1dc24: 688 ≥ 68c and 686 ≥ 68a.
  - 0x169 B0B1 = battery power (0x806aa8).
- **Log check (V).** 0x169 W45 ≈ 0x179 W23 (8.1–11.5 kW) and 0x169 W23 ≈ 0x179 W01 (−8.6 to −7.1 kW).
- **Private tunnel bytes (J550 0x50bc0) (V):**
  - b41–42 = discharge allowance − 0x804690 − 0x804692 (saturated);
  - b43–44 = charge allowance − the same two terms;
  - b40 = flags/status.
  - 0x804690 is a filtered value from 0x176a0; 0x804692 comes from 0x1dea4. These are probably the auxiliary/DC-DC load allowances (I).
  - In J060, b40 = 0..3 and b41–47 = 0, so J540's battery path sees status ≠ 1 or zeros. This is why J540+J060 would fall back to the 13000/−10700 defaults (I).
- **Flags (L).** No explicit "EV permitted" or "assist permitted" bit was identified in 0x231 B0 / D5D6, 0x307 B0B1 or 0x169 beyond these:
  - 0x179 W45 is constant 16387 (0x4003);
  - 0x231 W01 is constant 12288 (0x3000).
  - See ev_permits.md for the PCM-side EV gating.
- **Voltage controllers (not traced).** The DMCM-side voltage effects that were found are: the 3-D battery→shaft maps (84/112/134 V), the 73.8→50 V derate and the angle-limit maps.

## 5. Cranking and DC-DC

- 0x115 mode 0x21 appears rarely in the log (crank). The DMCM crank handling beyond the 4608 selector is unresolved (I/L).
- **DC-DC.** The serial link is identified: [dcdc-mpi-serial-links.md](dcdc-mpi-serial-links.md). (L) The J550 terms 0x804690/0x804692, subtracted from the motor allowance, are the best candidate for the DC-DC/auxiliary load share.

## 6. Validation (can1.pkl, 690 s)

Model: max = min(10000, P_a(rpm, V)·9549/(10·rpm))/2; min likewise.

| Fit | Error mean | Error std | Within 0.5 Nm | n |
|---|---|---|---|---|
| J040 max | 0.6 | 13.7 | 91 % | 4811 |
| J040 min | – | 6.1 | 98 % | 4811 |

Error units are 0.02 Nm.

| Example point | Log | Model |
|---|---|---|
| 87 V / 1155 rpm | 3461 | 3467 |
| 118 V / 996 rpm | 4400 | 4401 |
| 125 V / 1319 rpm | 3520 | 3517 |

Residual outliers are transients, explained by the input lag and the LPF (V).

## 7. Levers

| Lever | Where | What changes | Notes |
|---|---|---|---|
| **Replacement or emulated BECM** | — | Re-emit 0x169, 0x179, 0x231, 0x261, 0x307 and the SIO2 tunnel. | The PCM cap min(0x169 B4B5, 0x179 B2B3, 13000) becomes controllable up to 13 kW. The 13 kW is a PCM constant. 0x261 can be held at ±100 Nm. The private bytes only matter with J540. **The DMCM shaft-power maps (~10 kW assist, ~14 kW regen) and the ±100 Nm clamp still bind.** Keep V > 73.8 V. |
| **DMCM recalibration** | Power maps (J040: its own map descriptors; J540: 0x1a1a8/0x1a1bc) | Torque at mid and high rpm. | — |
| | Clamps 0x18d14/6 (J040), 0x1a3e0/2 (J540) | ±100 Nm. | Raising these alone does nothing beyond 100 Nm, because the Id/Iq tables 0x1b764/0x1b7b8/0x1b80c/0x1b860 saturate at index 10. |
| | Angle maps 0x1a3b8/0x1a3cc and clamps 0x1b752/4 | Field weakening and the high-rpm limit. | — |
| | Thermal thresholds | 0x18976/8 (109/99 °C, ±50 Nm); 0x1893a–0x18944 (regen −20 Nm). | — |
| | Undervoltage derate | 0x1b718/0x1b71c (73.8/50 V). | — |
| | Overspeed | 0x1b714 (6400 rpm). | — |
| | PI trim | 0x18930–0x18936. | — |
| | Battery-path defaults | 0x187a2/4. | — |
| **Full replacement** (inverter + controller) | — | Removes every firmware limit. | The PCM still needs 0x141, 0x169/0x179 and 0x261. The PCM-side 13 kW cap and its CVT gating (0x179 B2B3 ≥ 1500) remain unless the PCM is also changed. |
| **Hard limits** | Hardware | Motor and IGBT current capability, 255 A peak (180 A RMS) at the stock 100 Nm point (V); the hardware over-current latch; motor thermal limits. | Unknown margin. The 100 Nm Id/Iq table end suggests the factory design point. |

## 8. Open items

- (resolved) J550 0x261 logic: see §3.
- What triggers 0x80570b.
- BECM SOC integration and voltage resets.
- (resolved) DC-DC link: see [dcdc-mpi-serial-links.md](dcdc-mpi-serial-links.md).
- The meaning of gp+4608.
