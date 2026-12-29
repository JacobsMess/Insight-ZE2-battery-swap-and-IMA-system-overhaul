# IMA control from the firmware: EV mode, assist, regen, and the levers (9 Dec 2026)

This brings together the detailed reports in this folder:
- [ev-full.md](ev-full.md) and [ev-permits.md](ev-permits.md): EV state machine and permits.
- [pcm-maps.md](pcm-maps.md): PCM torque modes and maps.
- [mcm-limits.md](mcm-limits.md): DMCM and BECM limit chain.

PCM addresses are for 37805 3090/3150/3160, which share code. **V** = read from code and checked against logs where possible; **I** = inferred.

## 1. EV cruise ("motor drive during fuel cut")

**EV isn't a separate mode** (V). It's drive mode (`0x115` mode 0x40) with fuel cut and all-cylinder idle active, and the motor supplies the PCM's torque target `592C`. The logged median is 22 Nm, maximum 56.5 Nm.

**Entry.** All permits must hold for 45 ticks (cal DEB0), with a 100-tick re-entry lockout (DEB2). In practice it's entered from decel fuel cut with the pedal at rest. The permits:

| Permit | Condition | Cal |
|---|---|---|
| SOC, for the EV torque budget | ≥50 % enter, <45 % leave (0x89654) | 1BD5E/1BD60 |
| rpm window | target idle + 100 (min 1000/950) up to 3200/3000 | DE7C–DE8E, DE3C |
| Speed minimum | 25/22, 18/15 or 15/12 km/h; **no upper speed limit** | DE68–DE72 |
| Battery discharge allowance | No threshold. `0x179` B2B3 and `0x169` B4B5 cap the EV power directly | 83770 |
| VSA status | F-CAN `0x1AA` B2 bits 1:0 = 1 | |
| Intake pressure and barometric | intake ≥ 98 (or rpm table); baro above about 58.5 kPa | DE96/DEA0, DE40 |
| Modelled catalyst temperature | ≥ 300/250 °C (I) | DEAC/DEAE |
| Regen absorb check | motor must be able to absorb regen torque | 1AE3C/1AE60/1AE6C |
| Faults | none, including APP sensor faults | |
| Hard-decel inhibit | | |
| Valve-pause actuator | ready | |
| Time limit | 480 s (8 minutes) of cylinder idle | DED8 |
| Motor target | `592C` > 0 | DE74/DE76 |

**Pedal exit** (logic V, threshold I). EV ends when both of these hold:
- the pedal has been pressed past a small threshold (`4668` ≥ 40, cal 16F78);
- the driver's engine-load demand exceeds the load equal to an **EV torque budget** plus friction (10 Nm hysteresis).

The budget is a **power budget** turned into torque at the current rpm (T = 477·P/rpm), capped by the MCM's available torque:

| Budget table | Values | Selected when |
|---|---|---|
| 1BE80 | 3150/3160: 3500/5000/5300/6000 W at 10–40 km/h, then **3000 W**; at 80 % SOC 7000 W from 40 km/h. 3090: 2750 W up to 60 km/h, 3000 W above | normally |
| 1BE6C, SOC × speed | 3000 W at SOC ≤ 60 %, 6000 W at 70 %, 8000 W at 80 %, the same at every speed from 10 to 100 km/h | `781C` is set (SOC > 70 %, released at 65 %) and `7823` > 8 (the CVT's slope signal shows a clear downhill) |

The logs agree: exits came at nearly constant pedal (APP-B 33–38 counts, rest 24), whatever the SOC. These two rows were swapped until 28 Dec 2026; the selection code is 0x89816–0x89840, and the slope signal is explained in [torque-power-rpm-full-system.md](torque-power-rpm-full-system.md) §2.4.

This is why J can hold EV at 60 mph on a feather-light throttle: there's no speed ceiling, but road load at 60 mph is close to the 3 kW budget.

**Exit sequence** (V):
1. The fuel-cut state drops.
2. The transition flags fire. `0x173` D1 bit 6 is the transition flag.
3. Cylinders are released one at a time.
4. Fuel returns 0.1–0.35 s later.

## 2. Assist and regen

**Modes** (V; `0x115` B0 from 0x8594A, torque from `5942`):

| Mode | What the motor is asked for |
|---|---|
| 0x21 start | rpm controller, about 78–80 Nm to crank the engine |
| 0x22 idle | charge-power target plus rpm control |
| 0x23 auto-stop | 0, or about −37 Nm spin-down brake |
| 0x40 drive | assist, cruise charge, regen, EV |

**How the request is built** (V/I):
1. The PCM works in battery power. It runs that through an efficiency map, turns it into torque at the current rpm, then clamps and ramps it.
2. Motor assist is the largest of four candidates. One is cruise assist = vacuum map 1B2A0 × SOC gain 1B268, which matches the logs to 0.2–0.4 Nm.
3. The motor is served first, and the engine target is the rest.

Accessory power (`0x231` B4B5) is subtracted. Including it brings the model error down to 0.24 Nm.

**Limits** (V, all matched to logs):

| | Torque | Battery power |
|---|---|---|
| **Assist** | min(PCM map 18250, `0x261` B0B1, `0x141` B0B1), with a hard cap of 100 Nm (1824C) | min(13000 W × SOC factor, `0x179` B2B3, `0x169` B4B5) |
| **Regen** | the same, using B2B3 | max(−10700 W × SOC fade, `0x179` B0B1, `0x169` B2B3) |

**The MCM side** (V):
- The car's DMCM behaves like **1K001 J040**, not J540. Its rpm × voltage power maps (about +8–11.5 kW, −14 kW) reproduce the logged `0x141` max/min within 0.5 Nm at 91–98 % of points.
- Torque = P·9549/(10·rpm), clamped at ±100 Nm.
- The current tables saturate at 100 Nm, about 272 A torque current (I on units).
- The BECM generates `0x261` (constant ±100 Nm, max 0 in one special state).
- **The DMCM ignores the `0x179` allowances.** The BECM's allowance cap acts in the PCM.
- **In the logs the DMCM power maps are what binds,** not the PCM's 13 kW.

## 3. Levers by route

| Goal | MITM on I-CAN (stock MCM) | BECM replacement (stock DMCM) | Open-sight (full MCM replacement) | PCM reflash |
|---|---|---|---|---|
| EV available more often | Report SOC of 50 % or more (`0x231`). Keep `0x179` B2B3 above the EV power wanted | Same, natively | Same, natively | Lower the EV SOC gate (1BD5E/1BD60) |
| **EV holds harder pedal (more EV torque)** | Report SOC ≈ 75–79 %: on 3150/3160 the normal table 1BE80 then allows about 5–6.6 kW above 50 km/h instead of 3 kW (no gain on 3090 values). Must not exceed DMCM `0x141` | Same | Same | **Raise budget data 1BDCA, and 1BD66 to match** (main lever) and the pedal flag 16F78; time limit DED8; speed minimums DE68–DE72 |
| More assist torque | Little: the DMCM maps bind | Up to the DMCM maps (+8–11.5 kW, 100 Nm) | Report a higher `0x141`/`0x261`; deliver up to motor and MPI limits | Raise 18250, 13000 W (18338), SOC factors (18354/18360), cruise maps (1B2A0/1B268) |
| Above 100 Nm | No | No (DMCM clamp and current tables) | Yes; also needs a PCM reflash (1824C cap) | 1824C/1824E, plus the MCM side |
| More regen | Little | Up to −14 kW | Yes | 1825C, −10700 W (18372), SOC fade (18380), regen maps 1B644/1BA58 family |
| Over-deliver torque without a reflash | Risky: the CVT sizes belt clamp on max(actual, request) | No | Possible if actual is reported truthfully | n/a |

**The PCM image sums to 0 mod 256.** Byte 0x8400 is the per-version balance byte. No checksum routine was found in the application, so the flasher or boot block probably checks it. A modified calibration needs the balance byte fixed, and needs testing on a spare PCM.

The ECON button changes the pedal map, a load cap, light brake regen and cruise control, but no electric cruise permit. See [econ-button.md](econ-button.md).

## 4. Still open

- A drive log that shows the EV table switch (high SOC and `0x41B` B1 at −24 or lower).
- BECM SOC counting and resets.
- The DC-DC link.
- DMCM current-sensor gain.
- The `57FA` spin-down formula.
- The traction-control path.
