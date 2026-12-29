# CVT input torque: where it comes from, what it limits, and how to raise IMA torque safely (10 Dec 2026)

CVT image 37806-RBJ-3150 (code identical to 3090/3160/3170, which is the family on J's car). SH7055, base 0x8000. PCM addresses are 37805 3150. Tags as in [pcm-cvt.md](pcm-cvt.md): **[V]** read from the disassembly, **[I]** inferred, **[?]** open.

Short version:
- The CVT builds its own input-torque estimate: **engine torque from its own map + motor torque from I-CAN + a 1–8 % margin (rising with rpm) on the motor part**.
- The motor part is **max(|0x141 B4B5 actual|, |0x115 B1B2 request|)**. It feeds clamp/line pressure. It does **not** limit the motor.
- The CVT's real limit goes the other way: **0x13D B5B6 = input-torque ceiling sent to the PCM**, 8750 normally (≈175 Nm [I]) and 5250 (≈105 Nm) in a degraded mode. The PCM clamps total demand to it and serves the motor first.
- So intercepting the CVT's torque *input* buys no power and only removes clamp margin. The torque/power gain comes from the MCM/PCM limits, and the stock 175 Nm ceiling still leaves 55–75 Nm for the motor on top of full engine torque.

---

## 1. CVT input-torque estimate (the clamp feed-forward)

### 1.1 Motor term, `0x473AE` [V]

```
a  = sat_abs(8A46)            ; 8A46 = 0x141 B4B5 (actual)  * 100 >> 11   (0x5C05C)
r  = sat_abs(8A48)            ; 8A48 = 0x115 B1B2 (request) * 100 >> 11
m  = (86C4 == 0) ? 0 : (a > r ? 8A46 : 8A48)     ; signed value with the larger magnitude
8664 = m
no fault:  8666 = m ;  866A = gain(0x148A8) ;  8668 = m * 866A >> 16
fault (8CBF | 8C96 | 8DF8): 8666 = cal default (0x14890 / 0x1489C), 8668 = 0   ; causes: section 1.4
```

- **Gain table** `0x148A8`: 14 points, data at `0x14858` = 627…5314 /65536 (1.0–8.1 %), axis `0x14874` = 2000…28000.
- The lookup input is engine speed: r5 is reloaded from `86C4` at `0x473C4` before the call. **The gain rises with rpm, from 1.0 % at 500 rpm to 8.1 % from 6000 rpm** [V]. (An earlier version of this file said a flat 8.1 %; that was wrong.)
- `86C4` is also the X axis of the engine map below (engine speed [I]). With the engine stopped, the motor term is zeroed.

### 1.2 Total input torque, `0x2E70C` / `0x380A0` [V]

```
Te   = map2D(0xBB50; X = 86C4, Y = 8708)          ; 16 x 16
Tin  = sat( Te * k(8FE1)/128 - 8A34 + 8666 ) ± |8668|   -> 8136 (+2, +4 variants)
```

- `0xBB50` is a 16×16 engine-torque map. X axis 3400…24000 (engine speed, likely 0.25 rpm/LSB → 850–6000 rpm [I]). Y axis 0…7600 (load, likely manifold pressure, 7600 = atmospheric [I]). Values from −538 at zero load (friction/pumping) up to 2714 at full load. At 0.05 Nm/LSB that is −27…136 Nm gross [I], which matches 121 Nm net.
- `8A34` is subtracted as a loss term (not traced).
- **The ± |8668| term always increases the magnitude**, so the motor contribution carries a 1.0–8.1 % safety margin in both drive and regen.
- `8666` is read at about 20 places (shift, ratio and pressure logic). `8136` is read at `0x5A100–0x5A2D0`. **The pressure schedule from `8136` and whether it saturates is not traced yet [?].** This is the key open item before raising the ceiling (§4).

### 1.3 What the CVT does not use [V]

- 0x141 B0B1/B2B3 (max/min available) and every 0x179 field: decoded, no readers.
- The PCM's 0x12F B2B3 (total torque demand, `8086`) is read against the ceiling at `0x5B158` and in ratio logic at `0x5A8CE`, but it is not the Tin source.

### 1.4 When the CVT ignores the reported motor torque (23 Dec 2026)

Any one of three flags makes `0x473DA` drop both `0x141` and `0x115` and use a fixed map. All three come from IMA-CAN reception or one status byte. **None of them compares the reported torque with anything, so a large but valid torque value does not trigger the fallback** [V].

| Flag | Set by | Trigger | Clears |
|---|---|---|---|
| `8C96` | `0x2F13A`, OR of the pointer list at `0x1BFDC` | Any of ten frames invalid: `0x115 0x12F 0x14B 0x14D 0x173 0x17D 0x318 0x383` (PCM), `0x141 0x179` (MCM) | On the next good frame, unless latched |
| `8CBF` | `0x306E4`, fault matrix `0xC726` (39 inputs × 22 outputs, output 18), written through the pointer table `0x1C0B8` | `8B74` IMA-CAN bus-off, `8B75` PCM frames lost, `8B76` MCM frames lost | Latched. The only explicit reset found is `0x1DDE4`, reached from the diagnostic handlers; the start-up RAM test (`0x1DCBC`) zeroes RAM, so a power cycle should clear it too [I] |
| `8DF8` | `0x39E78` | `0x179` B5 == 6. Losing `0x179` also sets it, because the invalid-frame default is 6 | When B5 is not 6 |

**Timing.** The timers and the CAN handler run in the same loop pass (`0x22CE6`, `0x22DE4`). That loop also sends `0x13D`, logged every 10 ms, so one tick is 10 ms [I, strong].

| Fault | Fallback starts | Latches |
|---|---|---|
| `0x141` or `0x179` silent (also `0x115`, `0x12F`, `0x14B`, `0x14D`, `0x173`, `0x17D`) | 20 ticks, about 0.2 s | 150 ticks, about 1.5 s |
| `0x318` or `0x383` silent | 30 ticks, about 0.3 s | about 1.5 s |
| Frames arrive with a bad checksum or a counter that has not changed | about 0.2 s | 20 bad frames in a row, about 0.2 s at 10 ms |
| Bus-off | with the lost frames | 100 ticks, about 1 s (`8B77`) |

The MCM latch (`8B79`) sets DTC U1205. While it is set, every `0x141` and `0x179` is discarded, good or not.

**Fallback torque** (0.049 Nm per unit, axis rpm × 4, zero margin):

| Engine rpm | Assist map `0x14890` | Regen map `0x1489C` |
|---|---|---|
| 1000 | 83 Nm | −88 Nm |
| 1500 | 64 Nm | −89 Nm |
| 2000 | 44 Nm | −67 Nm |
| 3000 | 27 Nm | −39 Nm |
| 4000 | 20 Nm | −25 Nm |
| 6000 | 11 Nm | −11 Nm |

- The assist map follows roughly 7–10 kW, the stock motor's power. That suits a stock motor, not a stronger one.
- The regen map is used when `8B38 & 8DDD` is set: fuel cut, plus a low value of `9110` (pedal-like [I]) or low engine load, above about 900 rpm. A lost `0x14B` defaults fuel cut to 1.
- **The ceiling in `0x13D` B5B6 does not change.** The fallback flags are not inputs to it, so the PCM is not told to reduce torque by that route.
- No CAN bit was found that reports the MCM-lost fallback. `0x147` B4 bit 0 (`8CB5`) covers bus-off and PCM loss only.
- The PCM decodes `0x179` B5 to `6D7F`, but no named read was found. **B5 = 6 could therefore put the CVT in fallback while the PCM keeps asking for torque** [I].

**1 December log.** All 69,021 `0x141` and 69,021 `0x179` frames had good checksums and changing counters. The longest gap was 12 ms, and `0x179` B5 was always 3. Nothing in that log would have triggered the fallback.

## 2. CVT → PCM: the input-torque ceiling in 0x13D B5B6

- CVT `0x3164E`: TX word `8140` = cal `0xBB64` (**8750**) normally, or `0xBB66` (**5250**) when flag `9170` is set [V]. The log shows a constant 8750 [V].
- PCM `0x3E8E4`: 0x13D B5B6 → `462E` [V]. The PCM clamps total demand `58B8` to `462E`, then serves the motor first and gives the engine the rest (`58E0 = 58B8 − 5908`) [V, see [ev-permits.md](ev-permits.md) §3].
- 0x12F/0x13D use the same unit as the motor terms that are added into `58B2` directly, i.e. 0.02 Nm. **8750 ≈ 175 Nm and 5250 ≈ 105 Nm [I, strong]**. Check: 0x12F B2B3 should approach 8750 at full throttle in low gear in a log.
- J-series CVTs (J590/J690/J780) don't have the 8750/5250 pair at this place; they are a different build. Not relevant to J's car.

Honda's published figures for the ZE2: engine 121 Nm net at 4500 rpm, motor 78 Nm at 1000 rpm (92 Nm when cranking), 10 kW. Engine plus motor at full output could exceed 175 Nm only at low rpm, which is what the ceiling is for.

## 3. Can intercepting the torque signal add power?

| Interception | Effect | Verdict |
|---|---|---|
| Under-report motor torque to the CVT (0x141 B4B5 and/or 0x115 B1B2 lower than delivered) | Clamp pressure falls below what the belt needs. Nothing is limited by it, so no power is gained | **No. Belt slip risk, which damages the belt and pulleys quickly** |
| Over-report (send more than delivered) | More clamp, slightly more pump loss | Safe direction. Use as the failsafe bias |
| Raise 0x13D B5B6 above 8750 (MITM CVT → PCM) | PCM allows more than 175 Nm total | Only after the pressure schedule (§1.2) is shown to have headroom. Modest steps only |
| Leave the CVT alone, raise the motor/PCM limits | More motor torque inside the 175 Nm total | **Yes. This is where the gain is** |

**Headroom under the stock 175 Nm ceiling with the engine at full load (121 Nm):**

| Engine rpm | Motor torque allowed | Motor power that is |
|---|---|---|
| 1500 | ~55–75 Nm (engine is below peak here) | 9–12 kW |
| 2000 | ≥ 54 Nm | ≥ 11 kW |
| 3000 | ≥ 54 Nm | ≥ 17 kW |
| 4000 | ≥ 54 Nm | ≥ 23 kW |
| 5000 | ≥ 54 Nm | ≥ 28 kW |

So the CVT allows roughly 2–3× stock motor power from 3000 rpm up without changing anything on the CVT side. It binds only at low rpm, where the stock motor is already near the ceiling. The real limits for "substantially more" are the ones already documented:
- PCM: assist map, 100 Nm hard cap (`0x1824C`), 13 kW cap (`0x18338`), `0x261`/`0x141` clamps ([pcm-maps.md](pcm-maps.md), [ima-control-overview.md](ima-control-overview.md)).
- MCM/MPI current and voltage (stock ~10 kW; motor limit about 14 kW at 130 V, see [motor-model.md](motor-model.md)) and the pack's discharge power.

## 4. Control framing

The torque path is a **torque-structure arbitration** with one **feed-forward**:

```
driver demand ──► PCM: T_total = min(demand, CVT ceiling 0x13D) ──► split: motor first (≤ MCM limits), engine = rest
                                                                          │
CVT clamp:  P_clamp = f( Te_map + max|T_motor_act, T_motor_req| × (1.01…1.08) )  ◄┘   (feed-forward, no feedback on slip)
```

- Clamp force is set **before** the torque arrives, from the estimate. The belt has no closed-loop slip control in this path. So **the motor-torque signal must be honest, timely and never low**.
- The PCM-side limits are **constraints**, not feedback. Raising them is safe for the CVT as long as the total stays under the ceiling and the CVT sees the real motor torque.

**Rules for Open-sight (the VCU replacing the MCM):**

1. **Honest reporting.** 0x141 B4B5 = measured torque (Iq × kt, temperature-corrected), and the VCU must never deliver more than `max(|reported|, |0x115 request|)`. If the torque estimate is uncertain, bias it up.
2. **Announce before applying.** Put a torque increase into 0x141 B4B5 at least one frame (10 ms) before the inverter applies it, and rate-limit increases (start at ≈ 200 Nm/s) so the hydraulics keep up. Decreases can be immediate.
3. **Respect the ceiling.** Keep the PCM in the loop. Raise motor torque through the PCM's own limits (0x141 B0B1, 0x261 B0B1, PCM assist map and caps) so `58B8 ≤ 462E` still holds. If the VCU adds torque on its own (no PCM reflash), it must bound `T_engine_est + T_motor ≤ 0x13D B5B6`, using 0x12F B0B1/B2B3 as the engine estimate, minus a margin.
4. **Follow the degraded mode.** If 0x13D B5B6 drops (5250) or 0x13D times out, ramp the extra torque to 0 and fall back to stock limits.
5. **Slip watchdog.** Watch the CVT's speed relationship (engine rpm vs vehicle speed and ratio, from F-CAN). An unexplained rpm flare under torque → cut extra torque at once and latch until key-off.
6. **Never trip the fallback (§1.4).**
   - Send `0x141` and `0x179` every 10 ms with good checksums and a counter that changes every frame. Keep `0x179` B5 = 3, never 6.
   - If `0x141` or `0x179` has not been acknowledged for 50 ms, or any PCM frame is stale for 50 ms (`0x318`/`0x383`: 250 ms), ramp the motor to 0 so it is there before the 200 ms point. The 50 ms figure is our choice, not Honda's.
   - After an outage of 200 ms or more, or any VCU restart with the engine turning, hold torque at 0 until the next key cycle. The CVT may still be latched and does not say so.
7. **Regen too.** The 1–8 % margin and the clamp apply to negative torque. Higher regen needs the same honesty.

## 5. Next steps

1. Log check: 0x12F B2B3 vs 0x13D B5B6 at full throttle in low gear (confirms 0.02 Nm and the 175 Nm reading).
2. (Partly resolved 29 Dec 2026) `8136` feeds the pressure command sent in 0x161 B0-1: torque × ratio × safety factor (0x4B28E, 0x5A2B4) [V]. It is most likely the start clutch [I].
   - Forward cap 0x1609C is 12,218 above the at-rest value (1,260). The log peak is 8,304 above rest, 68 % of the cap.
   - The belt clamp output is still untraced.
3. Decode the source of `86C4` / `8708` (F-CAN from the PCM [I]) and `8A34`.
4. Only then consider a modest 0x13D B5B6 MITM step with the watchdog in place.

Scripts: `analysis/pcm-firmware/sh_dis.py` and `rwd.py` (decrypt with `rwd.py <outdir> 37806-RBJ-3150-M1.RWD`).
