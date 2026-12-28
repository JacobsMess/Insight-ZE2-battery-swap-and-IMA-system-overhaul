# CVT input torque: where it comes from, what it limits, and how to raise IMA torque safely (10 Dec 2026)

CVT image 37806-RBJ-3150 (code identical to 3090/3160/3170, which is the family on J's car). SH7055, base 0x8000. PCM addresses are 37805 3150. Tags as in [pcm-cvt.md](pcm-cvt.md): **[V]** read from the disassembly, **[I]** inferred, **[?]** open.

Short version:
- The CVT builds its own input-torque estimate: **engine torque from its own map + motor torque from I-CAN + an 8 % margin on the motor part**.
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
fault (8CBF | 8C96 | 8DF8): 8666 = cal default (0x14890 / 0x1489C), 8668 = 0
```

- **Gain table** `0x148A8`: 14 points, data at `0x14858` = 627…5314 /65536 (1.0–8.1 %), axis `0x14874` = 2000…28000.
- The lookup is called with r5 still holding the address `0x8AC2` (35522). That is above the axis, so **the gain is always the last point: 5314/65536 = 8.1 %** [V for the code; it looks like a compiler artefact, but the effect is fixed].
- `86C4` is also the X axis of the engine map below (engine speed [I]). With the engine stopped, the motor term is zeroed.

### 1.2 Total input torque, `0x2E70C` / `0x380A0` [V]

```
Te   = map2D(0xBB50; X = 86C4, Y = 8708)          ; 16 x 16
Tin  = sat( Te * k(8FE1)/128 - 8A34 + 8666 ) ± |8668|   -> 8136 (+2, +4 variants)
```

- `0xBB50` is a 16×16 engine-torque map. X axis 3400…24000 (engine speed, likely 0.25 rpm/LSB → 850–6000 rpm [I]). Y axis 0…7600 (load, likely manifold pressure, 7600 = atmospheric [I]). Values from −538 at zero load (friction/pumping) up to 2714 at full load. At 0.05 Nm/LSB that is −27…136 Nm gross [I], which matches 121 Nm net.
- `8A34` is subtracted as a loss term (not traced).
- **The ± |8668| term always increases the magnitude**, so the motor contribution carries an 8.1 % safety margin in both drive and regen.
- `8666` is read at about 20 places (shift, ratio and pressure logic). `8136` is read at `0x5A100–0x5A2D0`. **The pressure schedule from `8136` and whether it saturates is not traced yet [?].** This is the key open item before raising the ceiling (§4).

### 1.3 What the CVT does not use [V]

- 0x141 B0B1/B2B3 (max/min available) and every 0x179 field: decoded, no readers.
- The PCM's 0x12F B2B3 (total torque demand, `8086`) is read against the ceiling at `0x5B158` and in ratio logic at `0x5A8CE`, but it is not the Tin source.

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
CVT clamp:  P_clamp = f( Te_map + max|T_motor_act, T_motor_req| × 1.081 )  ◄┘   (feed-forward, no feedback on slip)
```

- Clamp force is set **before** the torque arrives, from the estimate. The belt has no closed-loop slip control in this path. So **the motor-torque signal must be honest, timely and never low**.
- The PCM-side limits are **constraints**, not feedback. Raising them is safe for the CVT as long as the total stays under the ceiling and the CVT sees the real motor torque.

**Rules for Open-sight (the VCU replacing the MCM):**

1. **Honest reporting.** 0x141 B4B5 = measured torque (Iq × kt, temperature-corrected), and the VCU must never deliver more than `max(|reported|, |0x115 request|)`. If the torque estimate is uncertain, bias it up.
2. **Announce before applying.** Put a torque increase into 0x141 B4B5 at least one frame (10 ms) before the inverter applies it, and rate-limit increases (start at ≈ 200 Nm/s) so the hydraulics keep up. Decreases can be immediate.
3. **Respect the ceiling.** Keep the PCM in the loop. Raise motor torque through the PCM's own limits (0x141 B0B1, 0x261 B0B1, PCM assist map and caps) so `58B8 ≤ 462E` still holds. If the VCU adds torque on its own (no PCM reflash), it must bound `T_engine_est + T_motor ≤ 0x13D B5B6`, using 0x12F B0B1/B2B3 as the engine estimate, minus a margin.
4. **Follow the degraded mode.** If 0x13D B5B6 drops (5250) or 0x13D times out, ramp the extra torque to 0 and fall back to stock limits.
5. **Slip watchdog.** Watch the CVT's speed relationship (engine rpm vs vehicle speed and ratio, from F-CAN). An unexplained rpm flare under torque → cut extra torque at once and latch until key-off.
6. **Regen too.** The 8 % margin and the clamp apply to negative torque. Higher regen needs the same honesty.

## 5. Next steps

1. Log check: 0x12F B2B3 vs 0x13D B5B6 at full throttle in low gear (confirms 0.02 Nm and the 175 Nm reading).
2. Trace `8136` → line/clamp pressure command and look for saturation (the headroom question for anything above 175 Nm).
3. Decode the source of `86C4` / `8708` (F-CAN from the PCM [I]) and `8A34`.
4. Only then consider a modest 0x13D B5B6 MITM step with the watchdog in place.

Scripts: `analysis/pcm-firmware/sh_dis.py` and `rwd.py` (decrypt with `rwd.py <outdir> 37806-RBJ-3150-M1.RWD`).
