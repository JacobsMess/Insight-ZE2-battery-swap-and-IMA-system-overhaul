# Insight ZE2: VCU, Yaris inverter and 250 V Captur pack

Project outline, modifications and VCU design. 28 December 2026. **Design only: nothing here has been built or tested.**

> **Corrected 28 December 2026 (evening):** the first version badly understated the voltage the motor generates at speed. Sections 1,
> 3.3, 6, 13.7 and 15 now use the motor model in [PR 22](https://github.com/JacobsMess/Insight-ZE2-battery-swap-and-IMA-system-overhaul/pull/22).

This replaces the Open-sight board as the planned route. The stock motor computer (MCM), inverter power stage (MPI), DC-DC
converter and NiMH pack come out. A VCU takes the MCM's place on the car's CAN buses.

Confidence: **[V]** checked in firmware, logs or a bench test. **[I]** inferred or from documentation for a similar part.
**[?]** unknown, and has to be settled before the step that needs it.

## Contents

1. [Decisions and targets](#1-decisions-and-targets)
2. [System overview](#2-system-overview)
3. [High-voltage system](#3-high-voltage-system)
4. [Captur pack](#4-captur-pack)
5. [Yaris inverter and OpenInverter board](#5-yaris-inverter-and-openinverter-board)
6. [Honda motor and position sensor](#6-honda-motor-and-position-sensor)
7. [12 V system](#7-12-v-system)
8. [Cooling and packaging](#8-cooling-and-packaging)
9. [PCM calibration](#9-pcm-calibration)
10. [VCU requirements](#10-vcu-requirements)
11. [VCU hardware](#11-vcu-hardware)
12. [VCU CAN design](#12-vcu-can-design)
13. [VCU control design](#13-vcu-control-design)
14. [VCU firmware](#14-vcu-firmware)
15. [In-car test plan](#15-in-car-test-plan)
16. [Work packages and open questions](#16-work-packages-and-open-questions)

---

## 1. Decisions and targets

| Item | Choice | Why |
|---|---|---|
| Pack | Captur 1.2 kWh, 68S, about 200–285 V, about 250 V nominal (240 V at 23.5 % charge) | Its original wiring. Half the current of 34S2P for the same power |
| Inverter | Gen3 Toyota Yaris, EVBMW small board, MG2 stage | Boost stage bypassed: the pack feeds the DC bus directly |
| 12 V supply | Yaris DC-DC with the eight-resistor change. **Decided 28 December 2026** | Simpler than running the boost stage as a step-down |
| Motor | Stock Honda IMA motor, 100 Nm limit | Stock torque limit. The motor's real margin is unknown |
| PCM | Stock calibration first | A reflash is only useful once the hardware works at stock limits |
| VCU | STM32G474, three CAN buses, no high voltage on the board | Three built-in CAN controllers. Reuses the repo's existing STM32 design and Captur code |

**Power.** The cells are Vehicle Energy Japan (VE-J) 5 Ah hybrid cells. VE-J publishes no Captur power figure, but rates its 38-cell module of
5 Ah cells at 24 kW ([VE-J modules](https://www.ve-j.co.jp/en/product-01.html)). Scaled to 68 cells that's **about 43 kW [I]**. VE-J doesn't
say for how long, at what charge or at what temperature, so treat it as a short-burst figure.

| Limit | Power from the pack |
|---|---|
| BMS limit read on the bench, 23.5 % charge, 15–18 °C | 20.4–23.1 kW [V], rising with temperature |
| Needed for 24 kW at the crankshaft | about 30 kW, about 119 A from 4.05 V per cell (275 V resting) [I] |
| VE-J module rating scaled to 68 cells | about 43 kW [I] |
| Pack fuse, 225 A, allowing for voltage sag | about 44–52 kW. It protects the wiring; it isn't a cell rating |

So the design target is **up to about 24 kW at the crankshaft near full charge, and about 15 kW at 240 V resting, in short bursts** [I].
Full charge here means the 4.05 V per cell limit in section 4. Below about 256 V resting (3.76 V per cell), 30 kW pulls the cells under 3.40 V and
the fade in section 13.3 cuts the power. The VCU always follows the live BMS limit. The BMS also reported only 3.4 kW when the pack was
nearly empty, so expect power to fall away sharply at low charge.

At about 0.19 ohm [V, BMS value], 130 A pulls the pack down by about 25 V and makes about 3.2 kW of heat inside it. Full power is for bursts only.

**What the motor could do** (model from Honda's firmware, 200 A RMS, not measured):

| Loaded pack voltage | 1,000 rpm | 1,500 | 2,000 | 3,000 | 4,000 | 6,000 |
|---|---|---|---|---|---|---|
| 120 V | 107 Nm, 11 kW | 80 Nm, 12.5 kW | 59 Nm, 12 kW | 38 Nm, 12 kW | 28 Nm, 12 kW | 17 Nm, 11 kW |
| 210 V | 107 Nm, 11 kW | 107 Nm, 17 kW | 105 Nm, 22 kW | 72 Nm, 23 kW | 53 Nm, 22 kW | 33 Nm, 21 kW |
| 240 V | 107 Nm, 11 kW | 107 Nm, 17 kW | 107 Nm, 22 kW | 84 Nm, 26 kW | 61 Nm, 26 kW | 39 Nm, 24 kW |

Continuous power is only a weak estimate of 6–7 kW, so everything above that is a short burst.

| Stage | Torque limit | Motor power limit | PCM |
|---|---|---|---|
| S0 | 0 | 0 | stock |
| S1 | 20 Nm | 2 kW | stock |
| S2 | 50 Nm | 5 kW | stock |
| S3 | 100 Nm | 10 kW | stock |
| S4 | 100 Nm | about 12 kW | version A: 14 kW battery cap, assist table raised |
| S5 | 100 Nm | up to about 24 kW near full charge, about 15 kW at 240 V resting, within the live BMS limit | version B: spare efficiency-map rows, needs measured data |

The CVT limits engine and motor together to about 175 Nm (`0x13D` B5B6 = 8750) [V, unit I]. The PCM applies this, provided the
VCU only delivers torque the PCM asked for.

---

## 2. System overview

```mermaid
flowchart LR
  PCM[PCM and CVT] <-->|IMA-CAN 500k| VCU
  DASH[Dash, VSA, body] <-->|F-CAN 500k| VCU
  VCU[VCU<br/>STM32G474] <-->|Private CAN 500k| BMS[Captur BMS]
  VCU <-->|Private CAN 500k| OI[OpenInverter board<br/>in Yaris inverter]
  VCU -->|coils| CT[Main+, precharge]
  VCU -->|enable| DCDC[Yaris DC-DC]
  PACK[Captur pack 68S] ==> CT ==> FUSE[HV fuse] ==> INV[Yaris inverter MG2]
  INV ==>|3 phase| MOT[Honda IMA motor]
  FUSE ==> DCDC ==>|12 V| LV[12 V system]
  MOT -.->|resolver, temperature| OI
```

There's only one IMA-CAN port, not two, because the MCM is removed. The VCU is the MCM as far as the car can tell; it isn't sitting
between two modules.

| Stays | Goes | New |
|---|---|---|
| Engine, CVT, PCM, dash | MCM (BECM and DMCM) | VCU |
| IMA motor and resolver | MPI power stage | Yaris inverter with small board |
| 12 V battery | NiMH pack, junction board | Captur pack and BMS |
| Phase cables, if rated and long enough [?] | Honda DC-DC | HV fuse, HV cable |
| MCM connector A and B wiring | IPU fan | Liquid cooling loop for the inverter |

---

## 3. High-voltage system

> This is a lethal DC system of up to about 285 V. Isolate, lock off, wait, and prove dead before touching anything. Use insulated
> gloves rated for the voltage and don't work alone.
>
> **The bus is live whenever the engine turns, even with the contactors open.** The motor feeds it through the inverter's diodes: about 33–39 V at
> 800 rpm and 258–308 V at 6,300 rpm [I]. An emergency stop doesn't make it safe. Stop the engine and prevent a restart, then wait and prove dead.

### 3.1 Modifications

1. **Remove** the NiMH pack, junction board, MPI and Honda DC-DC as an assembly. Keep the donor parts and connectors.
2. **Fit the Captur pack** in its original 68S arrangement with its own service plug and interlocks.
3. **Main- contactor: optional.** The Captur pack switches the positive side only; its negative is hard-wired [V]. A second contactor would be a
   backup if main+ welds. There's no convenient place for one and neither original car has one there [owner], so none is planned. A welded main+ still
   shows up in section 13.2 step 2. VCU spare output 1 can drive one later.
4. **Add a DC fuse** next to the pack, rated for at least 450 V DC. 30 kW is about 119–130 A while the cell limits allow it, so expect a
   175 A class fuse. The pack's own fuse is 225 A, 500 V (reported by the owner). Size the new one to protect the cable too.
5. **No extra HV sensor is needed.** Battery-side voltage and current come from the Captur BMS, and inverter-side voltage from the
   inverter board, all over CAN (section 4.1). If the BMS current fails its test, add an isolated CAN current sensor then.
6. **Bypass the boost stage** as the OpenInverter wiki describes: the pack feeds the inverter bus through contactors and precharge.
   Never connect the battery straight to that point.
7. **Insulation monitoring** between HV and chassis, at least as a manual test at every stage and preferably a fitted monitor.
8. **Interlock loop** through the service plug, inverter cover and HV connectors, plus a crash cut-out (inertia switch).

### 3.2 Hard-wired safety chain

Two loops, both able to drop both contactors without software:

| Loop | Carries | If it opens |
|---|---|---|
| Crash switch and emergency stop, in series | the contactor coil supply itself (fused at 3 A) | the coils lose their supply |
| HV interlock: service plug, inverter cover, HV connectors | about 6 mA from the VCU, not the coil current | the VCU's hardware clears the master-enable latch, which turns the coil supply off |

The interlock is separate because small HVIL contacts aren't rated for the coil current [I]. The VCU master enable is the latch: it turns on
only while the watchdog is being fed, the interlock is closed and the processor asks for it.

Closing the crash or emergency-stop loop again would restore the coil supply if the latch were still set, so the firmware must clear the
latch as soon as it sees that loop open, and keep it clear until the next key cycle.

The coils have no built-in diodes [V], so the drivers clamp them.

### 3.3 Voltage the motor generates

The motor turns with the engine all the time, so it always generates voltage. **This is a calculated side effect of spinning, not a rating.**
It doesn't mean the motor needs 308 V, is approved for it, or makes more power because of it. In normal running the inverter cancels most of it
(field weakening), so it only appears in full when the inverter stops switching. The stock car has the same effect.
 The model gives **41–49 V peak between phases per
1,000 rpm** [I: from firmware, not measured].

| Engine rpm | Generated peak | Against the pack |
|---|---|---|
| 2,700–3,200 | 130 V | passes a 125 V pack |
| 4,200–5,000 | 205 V | passes a nearly empty 250 V pack |
| 4,900–5,900 | 240 V | passes the nominal 250 V pack |
| 6,300 | 258–308 V | above even a full pack |

Above the crossover, **an inverter that has switched off still conducts through its diodes.** The motor then charges the DC side and
lightly brakes the engine, until the revs drop. Estimated size, using the two ends of the voltage range [I]:

| Loaded pack | 4,000 rpm | 5,000 rpm | 6,000 rpm |
|---|---|---|---|
| 125 V | 7–12 kW, up to 29 Nm of drag | 10–14 kW | 11–15 kW |
| 210 V | none | 0–8 kW | 6–17 kW, up to 28 Nm of drag |
| 240 V | none | none | 0–13 kW, up to 22 Nm of drag |
| 280 V | none | none | none |

The BMS reports a 35 kW regen limit, so a warm pack that isn't full should accept that. It read 35 kW at both 3.8 % and 23.5 % charge, so
it may be a fixed ceiling, not a live limit [?]. It hasn't been read near full charge, so the cell-voltage limit must also apply. **So a 250 V pack is a good match for this motor**, and better than
125 V. The effect needs a fault plan, but it isn't a reason to avoid 250 V.

Required design measures:

1. **Everything on the DC bus must be rated for at least 400 V**, with the contactors open or closed. That includes the DC-DC, which is
   another reason to change its resistors. An unmodified one shuts down at about 240 V.
2. **Above 4,000 rpm, a fault response means "controlled zero torque", not "gates off"**, as long as the inverter itself is healthy.
   In simulation this fails above about 4,000 rpm with the starting current-loop gains, so they must be raised first (section 5.2).
3. **If the inverter itself fails at speed, keep the contactors closed** unless there is an HV safety fault or the pack can't accept charge.
   The pack then holds the voltage down. Opening them lets the bus rise to about 310 V, which measure 1 makes survivable. Stock OpenInverter firmware can't short the three phases on a fault, which is the usual cure (section 5.2).
4. Warn the driver to keep engine speed under 3,500 rpm after any inverter fault.

A similar G1 Insight motor has been run at up to 250 V by others. That's second-hand. The winding insulation should
cope with a 250 V system, but this motor is old and an inverter's fast switching stresses it more than smooth voltage does, so the
insulation test still comes first.

---

## 4. Captur pack

| Item | Value |
|---|---|
| BMS | Renault LBC, 295102091R |
| Bus | 500 kbit/s, stays awake only while `0x0F5` arrives every 20 ms [V] |
| Data | UDS reads, 29-bit: request `0x18DADBF1`, reply `0x18DAF1DB` [V] |
| Main+ coil | 22.8 ohm, 0.54 A at 12 V [V] |
| Precharge coil | about 56 ohm, 0.2 A [V] |
| Precharge resistor | not measured [?] |
| Interlock | DID 901A: 2 = closed [V] |

- **Repair the pack first.** Some bus bars were cut for an earlier 34S2P plan. They must be properly repaired, any parallel links removed,
  and the original 68S layout proven before anything else here.
- Cells: VE-J 5 Ah prismatic, NMC. Renault's E-Tech training manual gives the chemistry and 285 V, which is 4.19 V per cell.
- **The VCU drives the contactors.** The BMS has no connection to the coils [V]. On the bench it has never requested closure
  (91CA/91CB stay 0), so the VCU uses its own checks and doesn't wait for that request.
- **The cells' exact voltage limits aren't confirmed [?].** The existing firmware uses 4.15 V and 3.10 V soft limits, 4.20 V and 3.00 V
  hard limits. Start with a 4.05 V maximum.
- **No regen below 5 °C** until there's data to support it.
- The pack is liquid cooled as built (confirmed by the owner). The plan is to run it without coolant at first; see section 8. Its cooling thermistor input needs identifying (LV pins 8 and 12) [?].

### 4.1 Voltage, current and precharge

| Measurement | Source | Status |
|---|---|---|
| Battery side of the contactors | BMS DID 9005, checked against the cell sum 9006 | [V] It reads 239.6 V with the contactors open, so it measures the battery side |
| Inverter side of the contactors | inverter board, in message `0x190` | [I] Calibrate against a meter |
| Battery current | BMS DID 900D, (raw − 48000) × 0.025 A | [V at zero current only] |

- **The BMS can't confirm precharge by itself.** It sees the battery, not the inverter's capacitors. Precharge is proven by the
  inverter's voltage rising to meet the BMS voltage.
- **900D is a 4-byte value, not 2.** With only the keep-alive it returns a fixed 68955 (524 A), which is a "not valid" value. With the
  car-frame set it returns 48002, which is 0.05 A. **The VCU must therefore send the car-frame set**, not only `0x0F5`.
- **It hasn't been seen with current flowing [?].** `0x0F5` bytes 6–7 also changed between those captures (00 D0 to 7D 40), so 900D
  could be repeating a value sent to it. Two tests before relying on it:
  1. On 12 V only, run the car-frame set, change bytes 6–7 slightly and see whether 900D follows. It shouldn't.
  2. With the pack isolated, pass a known current through the BMS's own current sensor in both directions. Check sign and scale.
- BMS values are polled, so they're too slow for fast protection. The inverter's phase-current limit and the HV fuse do that job.

**Wiring to the 12-way connector**

| Pin | Function | VCU |
|---|---|---|
| 1 | BMS +12 V | switched feed |
| 6 | BMS ground | ground |
| 5, 10 | CAN H, CAN L | private CAN |
| 7 | common +12 V for the coils | output of the safety chain |
| 3, 4 | precharge, main+ low side | low-side drivers |

---

## 5. Yaris inverter and OpenInverter board

| Item | Status |
|---|---|
| Current | The wiki reports MG2 tested to over 500 A on a **Prius Gen3**. No figure found for the Yaris [I]. 100 Nm needs about 180 A RMS (255 A peak); the 200 A RMS limit used here is 283 A peak [I] |
| Unit | Part number G9200-52033, Yaris Mk3 hybrid. The same family as the OpenInverter boards, but this suffix isn't listed as tested. Compare the control board before fitting |
| Bus voltage | Others run Gen3 units at 350–360 V [I] |
| Firmware | stm32-sine built for permanent-magnet motors (FOC) |

### 5.1 Modifications

1. Fit the small board and update to one known FOC firmware version. Save the parameter file in this repo.
2. Bypass the boost stage (section 3.1).
3. Change DC-DC resistors R623–R630 from 120k to 210k, 1 %, 0.5 W. This gives an input range of about 140–400 V [I: documented for the
   Prius Gen3]. **Confirm the same parts and values on the Yaris board first.**
4. **Take the DC-DC enable (IGCT) away from the board's jumper and give it to the VCU.** The converter otherwise starts during
   precharge and can stop it finishing. This is a known fault, first reported on a Yaris inverter.
   The VCU also sets the converter's output voltage through its VLO input, and the converter's sense wire goes straight to the 12 V battery. Pins and
   settings are in the [board README](../boards/vcu/README.md#header-pins).
5. Wire the motor's resolver and temperature sensor to the board.
6. Set the software voltage trip (`udclim`) above the pack maximum (about 300 V) and a low phase-current limit for first tests. Also lower
   `udcsw` and `udcmin`: at their defaults of 330 and 450 V, a 250 V pack can't start the inverter or give assist [V].

### 5.2 Torque command and firmware changes

Checked in the OpenInverter source (`stm32-sine` master, 1dfab855, 10 May 2026) [V in code, untested]:

| Topic | Stock behaviour |
|---|---|
| `0x3F` command | throttle, direction, regen level, counter and CRC. No signed torque |
| Bidirectional throttle mode | **Don't use it.** While the motor is turning, asking for the opposite direction gives a fixed regen level, not a variable one |
| Normal throttle mode | Regen can be varied: throttle at zero, with the regen level (`regenpreset`, 0–100 %) scaling `offthrotregen`. It moves in 1 % steps |
| Command timeout | 500 ms, fixed in the code. The design needs 50 ms |
| Bad frames | After 5 more bad frames than good ones, the inverter ignores commands until it's restarted |
| Fault response | All outputs off. There's no code to short the three phases |

**The change is written, in [`firmware/inverter`](../firmware/inverter):** a signed current command with counter and CRC, and a 40 ms timeout that leaves
about 10 ms for the current to fall. It's tested on a PC only [V, ran], never on a board. The VCU converts Nm to amps.

**Current-loop gains matter as much as the timeout [I, simulated].** With the starting gains, real torque takes over 0.5 s to reach zero at
3,000 rpm and never does at 5,000. Higher gains bring it to about 45 ms at 2,000 rpm and 90 ms at 6,000. Tune them in the car, below 3,000 rpm first.

**The inverter reports 0 rpm whenever it's off** [V], because it only reads the resolver while running. Use engine rpm from `0x17D` for `0x111`, for
the speed rules in section 13.7, and to block restarting above 3,000 rpm.

Shorting the phases on a fault is a separate,
later change: it needs a check of short-circuit current, magnet safety and drag torque first. Until then, use the contactor rule in section 3.3.

Loss of the command must take torque to zero inside the inverter, whatever the VCU is doing. Test this with the engine off and again at idle.

---

## 6. Honda motor and position sensor

| Item | Value |
|---|---|
| Rating | 10 kW, 78 Nm published; stock controller allows 100 Nm [V] |
| Current at 100 Nm | about 180 A RMS per phase [I] |
| Pole pairs | motor 6 [I, strong]; resolver 3 [I] |
| Ld / Lq | 0.326 / 0.464 mH [I] |
| Magnet flux | 37–45 mWb peak per phase [I: 45.7–55 mWb in Honda's units] |
| Resistance | about 28 milliohm per phase, including AC loss [I] |
| Generated voltage | 41–49 V peak between phases per 1,000 rpm [I] |
| Resolver | wired to MCM connector B: excitation B1/B2, windings B8, B9, B17, B18 [V]; pairing [?] |
| Winding temperature sensor | whether one exists is unknown [?] |

**Modifications**

1. Extend or re-terminate the three phase cables to the inverter. Keep a record of the phase order.
2. Run the resolver as twisted, screened pairs, with the screen grounded at the inverter end only.
3. Add a temperature sensor as close to the stator as access allows. Without one, limit bursts by calculated heating: start at
   10 seconds above 10 kW, then 60 seconds below it.

**OpenInverter starting values** are in [oi-motor-parameters.md](oi-motor-parameters.md), with how to find the resolver offset.

**Values to check in the car against the model:** phase to phase inductance (0.65–0.93 mH expected), resistance (56 milliohm at most),
generated voltage, and the resolver offset and direction.

---

## 7. 12 V system

- The Yaris DC-DC replaces Honda's. Fuse its output near the 12 V battery and use cable sized for its full current [?].
- The VCU enables it only after the contactors are confirmed closed, and disables it before they open.
- **The car has no 12 V charging while the HV system is off.** The VCU must warn the driver, and the car should be treated as having
  limited running time.
- Confirm the car has a working 12 V starter for cold starts [?]. The project must not depend on the IMA motor to start the engine
  until test T9 has passed.

---

## 8. Cooling and packaging

- **Location:** put the inverter in the old IPU bay if it fits. The phase cables, resolver wiring and MCM connectors already end there.
- **Inverter cooling:** liquid. Fit a pump, a small radiator with fan, a header tank and a coolant temperature sensor.
- **Pack cooling: start without coolant, with temperature limits.** Heating depends on the average current, not the peak. Estimates for the
  1 December drive log (11.5 minutes) with the pack at 0.19 ohm and 245 V:

  | Case | Average heat in the pack |
  |---|---|
  | Stock IMA power | about 13 W |
  | Double the stock power | about 50 W |
  | 2.5 × assist, 1.5 × regen (23 kW peak) | about 65 W |
  | 10 s at 30 kW every minute, recharged at 10 kW | about 700 W |

  The first three should be manageable without coolant [I]. The last isn't: it would heat the cells by about 3 °C a minute. One 10 s burst at
  30 kW adds about 2.6 °C.
  - Keep the cooling plate and its ports, capped, so a loop can be added later. Fix the pack to metal and leave space for a fan.
  - Reduce power from 40 °C to zero at 50 °C, using the hottest BMS sensor [starting values]. VE-J lists 60 °C as the module's maximum.
    The sensors lag behind the cell cores, so don't set these higher without data.
  - Log pack temperature on every drive. Add cooling if it passes 40 °C in normal use or is still rising at the end of a long drive.
- Mount the pack and inverter to structure that will hold in a crash. Keep the pack inside the original protected area, sealed from
  the cabin and vented outside.
- Tell the insurer, and get the finished HV work inspected by someone qualified before road use.

---

## 9. PCM calibration

Use stock calibration through S3, except that auto-stop must be off for test T8b. Every change needs the PCM's exact version, a stock backup and the procedure in
[pcm-reflash-plan.md](pcm-reflash-plan.md).

| Change | When | What |
|---|---|---|
| Auto-stop off | before T8b, and before EV mode is enabled | tables 189B8 and 189C4 set above 100 % (existing editor preset) |
| Stage 1 EV budget | after S3 | existing patch, both EV tables |
| Version A | S4 | battery cap 18338 to 14000 W; assist power table 1822C raised, 100 Nm cap unchanged |
| Version B | S5 | spare rows of 17E98/17EAC/17EC0, for example at 20 and 28 kW battery power, using **measured** efficiency |
| Idle charging | optional | SOC thresholds 183B8/183BA (30/25 %), or rpm table 183AC (starts above 1,800 rpm) |

**Do not flash `motor-first-stage2`.** It can't reach its targets.

**Voltage reporting.** The PCM's power maps cover 84–134 V and hold the end value above that [V]. Whether 250 V sets a fault is
unknown [?]. Start by reporting **half** the real voltage on `0x111`, which looks like the 34S arrangement, and log both values.

---

## 10. VCU requirements

| # | Requirement |
|---|---|
| R1 | Send all seven MCM messages on IMA-CAN for as long as the key is on. After 20 bad frames or a timeout the PCM drops the IMA until the next key cycle [V] |
| R2 | Never command more torque than the PCM requests in `0x115`, in either direction |
| R3 | Always report the true motor torque. If unsure, report slightly more, never less. The CVT sets belt clamp from it [V] |
| R4 | Torque command to zero within 50 ms of losing `0x115` or the inverter, and within 500 ms of the last valid cell data (cells are read every 80 ms) |
| R5 | Close contactors only after a dead-bus check and verified precharge. Open them at near-zero current unless it's an emergency |
| R6 | A hung or reset processor opens the contactors by hardware, and they stay open until key-off |
| R7 | A VCU failure leaves an ordinary petrol car. No single VCU fault may stop the engine, brakes or steering working |
| R8 | F-CAN stays listen-only until a capture proves which messages the MCM sent |
| R9 | No flash writes, updates or Wi-Fi control while driving |
| R10 | Log every fault with the state and values at the time |
| R11 | Keep `0x179` B5 at 03. After `0x141` or `0x179` has been missing for 200 ms, or the VCU restarts with the engine turning, hold zero torque until the next key cycle. The CVT may have switched to a fixed stock-size torque map and doesn't say so ([PR 21](https://github.com/JacobsMess/Insight-ZE2-battery-swap-and-IMA-system-overhaul/pull/21)) |
| R12 | Above 4,000 rpm, respond to faults with controlled zero torque while the inverter is healthy, not by switching it off (section 3.3) |

---

## 11. VCU hardware

The board is in [`boards/vcu`](../boards/vcu): schematic, layout, JLC files, full pin map
([`VCU_pin_map.csv`](../boards/vcu/VCU_pin_map.csv)) and the checks needed before ordering. Untested.

### 11.1 Approach

It fits in the MCM's place, using the MCM's outline and its one-piece 108-pin header from the donor. **No high voltage enters this board.**
HV readings arrive over CAN from the BMS and the inverter.

| Block | Design |
|---|---|
| Processor | STM32G474RB, 8 MHz crystal, SWD header |
| CAN | 3 × TJA1051T/3 with ESD protection, each with 120 ohm on a solder jumper: fitted on all three. **F-CAN is held silent by hardware until a second jumper is closed** |
| Supply | permanent 12 V, PTC fuse, reverse diode, SMBJ24A, TPS54360 to 5 V, 3.3 V LDO. IG1 or IGA wakes it, then the processor holds it on |
| Contactor drivers | main+ and precharge: low-side switches with clamps and current sensing |
| Master enable | flip-flop clocked by the watchdog kick (TPS3820-33, 112 to 300 ms). A missed kick or an open interlock clears it (section 3.2) |
| High-side outputs | inverter 12 V (about 2 A, on its own fuses), BMS 12 V, DC-DC enable |
| Low-side outputs | Honda relays 1 and 2 (A7, A6), pump speed, fan speed, DC-DC voltage setting, two spares (one with current sense) |
| Digital inputs | IG1, IGA, interlock, crash and emergency stop, brake switch, two spares. High means on or healthy, so a broken wire reads as a fault |
| Analogue | 12 V, coil supply, two coil currents, inlet and outlet coolant, one spare thermistor, DC-DC output current (isolated Hall sensor on the 12 V output cable) |
| Wi-Fi and logging | plug-in ESP32-DevKitC V4 on a UART, to stream all three CAN buses. Transmit-only from the STM32 while the key is on |
| Warnings | on the car's dash over F-CAN (section 12.3). No separate lamp or buzzer |

The motor temperature sensor goes to the inverter board, which reports it on CAN.

**The VCU terminates both car buses, by cuttable jumpers.** The donor MCM reads 120 ohm across A8–A9 and across A30–A31 [V, measured unpowered]. It's from
a CR-Z, so the Insight's own MCM is assumed to match [I]. Check before T0, battery disconnected and MCM unplugged: OBD pin 6 to 14 at about 120 ohm means the
MCM was an end of F-CAN, so keep the jumper closed and fit 120 ohm across the pair for T0. About 60 ohm means cut it.

### 11.2 Pin map

Checked against the STM32G474RE pin functions in KiCad's library by `build.py check`.

| Pin | Function | | Pin | Function |
|---|---|---|---|---|
| PA11 / PA12 | IMA-CAN RX / TX (FDCAN1) | | PC7 | main+ drive |
| PB12 / PB13 | F-CAN RX / TX (FDCAN2) | | PC8 | precharge drive |
| PA8 / PA15 | private CAN RX / TX (FDCAN3) | | PB5 | spare output 1 |
| PC9 | inverter 12 V | | PC0 / PC1 / PC2 | main+ coil / precharge coil / spare output 1 current |
| PC10 | BMS 12 V | | PC5 | coil supply voltage |
| PC4 | DC-DC enable | | PA4 | watchdog kick, also clocks the latch |
| PC11 / PC12 | Honda relay 1 (A7) / relay 2 (A6) | | PA5 | master enable request |
| PC6 | pump speed PWM (A26) | | PA6 | interlock sense |
| PB9 | fan speed PWM (A28) | | PA0 | crash and emergency-stop sense |
| PC13 / PA7 | IG1 / IGA sense | | PB14 | brake switch |
| PD2 | supply self-hold | | PB1 | 12 V measurement |
| PA1 / PB0 | coolant inlet / outlet temperature | | PB2 | DC-DC output current |
| PB10 / PB11 | ESP32 UART | | PC3 | spare thermistor |
| PA2 / PA3 | debug UART | | PB7 | on-board LED |
| PA9 | DC-DC voltage setting (VLO) | | PB3 | spare output 2 |
| PB15 / PB6 | spare inputs 1 / 2 | | | |

### 11.3 Connections to the car

| MCM socket | Use |
|---|---|
| A | The car's own plug: 12 V (A2), ground (A4), IG1 (A3), IGA (A1), IMA-CAN (A8, A9), F-CAN (A30, A31), relay coils (A6, A7), fan speed (A28), pump speed (A26) [V, from the wiring manual] |
| B | New loom on the donor's plug: Captur pack, crash and emergency-stop loop, inverter CAN, coolant sensors, DC-DC current sensor |
| C | New loom on the donor's plug: inverter board supply, DC-DC enable and voltage setting, interlock loop, brake switch |
| E | Not used. Its pads go to an empty header, and the space behind it is kept clear for a future board |

There are no spare terminals for these plugs, so every pin used already has a wire in the stock plug [from the wiring manual tables].

**Never plug the car's own B connector into the VCU.** It carries the resolver, which goes to the inverter, and the VCU has 12 V on that socket.

Relay 2 fed Honda's IPU fan [V, from the wiring manual], so it powers both the coolant pump and the radiator fan. The MCM switches only the relay's coil; the fan's supply doesn't pass through it. What relay 1 powers must be
confirmed on the car before the VCU switches it [I].

---

## 12. VCU CAN design

All three buses run at 500 kbit/s.

### 12.1 IMA-CAN: messages the VCU sends

The template below was rebuilt from decoded values and compared with the 1 December log: **the checksum is valid in all 317,496 MCM frames** [V, recounted].

- **Last byte:** bits 7:6 = 0, bits 5:4 = counter 0–3 (adds 1 every frame of that ID), bits 3:0 = checksum.
- **Checksum:** add every hex digit of the data (checksum digit as 0) and of the ID, add 8, negate, keep the low 4 bits.

```python
def honda_checksum(can_id, data):          # data includes the last byte, low 4 bits = 0
    total = sum((b >> 4) + (b & 15) for b in data) + sum(int(c, 16) for c in f"{can_id:X}") + 8
    return -total & 15
```

Bytes are numbered from 0. Multi-byte values are big-endian.

| ID | Length | Period | Contents |
|---|---|---|---|
| `0x111` | 7 | 10 ms | B0–1 motor rpm (use `0x17D` engine rpm); B2–3 bus voltage × 0.01 V (scaled, section 9); B4 = 01; B5 = 88 running, 84 engine stopped |
| `0x141` | 8 | 10 ms | B0–1 maximum torque; B2–3 minimum torque; B4–5 actual torque, all signed × 0.02 Nm; B6 = 01 |
| `0x169` | 8 | 10 ms | B0–1 battery power, W, positive = discharge; B2–3 charge target (negative); B4–5 discharge target; B6 = 04 |
| `0x179` | 8 | 10 ms | B0–1 charge limit, W, negative; B2–3 discharge limit, W; B4 = 40; B5 = 03; B6 = 07 (0F in 19 % of logged frames, meaning unknown [?]; send 07) |
| `0x231` | 7 | 40 ms | B0 = 30; B1 = 00; B2–3 SOC × 0.01 %; B4–5 accessory (DC-DC) power, W |
| `0x261` | 5 | 40 ms | 13 88 EC 78 (±100 Nm) |
| `0x307` | 5 | 100 ms | B0 = 32; B1 = 0x80 + (battery temperature in °C + 40); B2–3 same SOC as `0x231` |

- The fixed bytes are what a healthy MCM sent. The fault values aren't mapped [?], so a fault is reported as zero torque and zero power.
- `0x179` discharge caps assist and EV power directly; the PCM has no minimum for EV mode. J-series CVTs (J590, J690, J780) check it against 1,500 W [V].
- **The key-on sequence hasn't been captured [?].** It's needed before the first test with the MCM removed.

### 12.2 IMA-CAN: messages the VCU reads

| ID | Use | Timeout |
|---|---|---|
| `0x115` | B0 mode: 21 start, 22 idle, 23 auto-stop, 40 drive; B1–2 torque request × 0.02 Nm | 40 ms: zero torque, so the 10 ms loop still meets R4 |
| `0x17D` | engine rpm, fuel cut (B2 bit 0) | 100 ms |
| `0x13D` | gear, CVT torque ceiling (B5–6) | 100 ms: stage limit falls to 20 Nm |
| `0x173` | all-cylinder idle (B1 bit 7), 0.1–0.35 s warning before fuel returns | information |
| `0x41B` | road slope (B1, signed, ÷ 512) | information |

Reject any frame with a bad checksum, a repeated counter or the wrong length.

### 12.3 F-CAN

| Direction | ID | Use |
|---|---|---|
| Read | `0x158` | vehicle speed × 0.01 km/h |
| Read | `0x17C` | engine rpm, brake switch, pedal pressed |
| Read | `0x1D0` | wheel speeds, for slip detection |
| Read | `0x13A` | pedal position (candidate) |
| Read | `0x1AA` | brake pressure (candidate) |
| Read | `0x320` | ECON state as reported by the PCM: B2 bit 5 = on, bit 4 = off [V]. The button itself is `0x221` B2 bit 7 [V]. Optional input for a gentler torque limit. Changing the PCM's own maps needs a PCM patch |
| Send, after capture | `0x143` | 4 bytes, 10 ms, data 00 00 00 [V content]. B3 bit 6 = fault, passed on by the PCM (see below) |
| Send, after capture | `0x166` | 4 bytes, 10 ms, B0 = 10, B1–2 sustained discharge limit in W [V in the J060 battery ECU]. B0 bits 7 and 6 are warnings (see below) |
| **Never send** | `0x1CF` | hybrid gauge and battery bars. The PCM sends it [V], so a second sender would clash |

**Dash warnings.** The VCU reports its faults the way the stock MCM does:

| Bit | Behaviour in the firmware | Dash light |
|---|---|---|
| `0x166` B0 bit 7 | on with the key, off after the engine starts, on again for a fault in either MCM processor [V, 1K101-RBJ-J060 `0x52EB4`; the motor ECU's share arrives as `0x143` B3 bit 7, `0x54E4C`] | IMA light [I] |
| `0x166` B0 bit 6, `0x143` B3 bit 6 | a stored fault asks for a warning light [V, J060 `0x58EB8`, 1K001-RBJ-J040 `0x4F740`]; the PCM combines both and sends the result in `0x17C` [V, 37805-RBJ-3150 `0x92276`] | check engine [I] |

The bit for the 12 V charging light isn't identified. If the VCU stops, the PCM should turn the IMA light on when the messages time out [I].

**One capture settles this:** with the MCM unplugged and the key on, any message that disappears came from the MCM.
Diagnostics (`0x18DA03F1`, `0x18DA04F1`) can be added later; without them HDS shows the IMA as not responding.

### 12.4 Private CAN

| Sender | ID | Period | Contents |
|---|---|---|---|
| VCU | `0x0F5` | 10 ms with the car-frame set (20 ms alone) | Captur keep-alive: 7D, counter 0–F, CRC-8, FF D7 F8, then two bytes: 7D 40 in the car-frame set [V] |
| VCU | `0x0EE`, `0x133` | 10 ms | car-frame set, needed for a valid current reading |
| VCU | `0x373`, `0x375`, `0x440`, `0x4CE`, `0x4FB` | 100 ms | car-frame set; `0x4CE` byte 0 sets the mode (1F awake, 7F drive) [V] |
| VCU | `0x5F8`, `0x6BF` | 1 s | car-frame set |
| VCU | `0x18DADBF1` | 20 ms | one BMS read at a time, service 22 only |
| BMS | `0x18DAF1DB` | reply | see below |
| VCU | `0x03F` | 10 ms | signed current × 10, enable, counter, CRC ([layout](../firmware/inverter)) |
| Inverter | `0x190` | 10 ms | little-endian: B0 mode; B1–2 bus voltage × 10; B3–4 motor rpm (0 while off); B5 inverter temperature + 40; B6 motor temperature + 40; B7 last error |
| Inverter | `0x19A` | 10 ms | little-endian: B0–1 torque current × 10; B2–3 field current × 10; B4–5 command status, with the last counter received; B6–7 stock status |
| VCU / inverter | `0x601` / `0x581` | key-on | parameter check |

- `0x03F`, `0x190`, `0x19A`, `0x581` and `0x601` don't appear in any of the Captur captures, so there's no clash [V].
- Captur CRC-8: polynomial 0x1D, start 0xC4, over the seven other bytes. Proven on this pack for `0x0F5` only [V]. The other car-frame checksums
  match Renault Zoe logs [I].
- Bus load is light. Fit exactly two 120 ohm terminators, at the two ends.

**BMS read order:** a repeating group of four slots: 9007, 9009 (highest and lowest cell), 900D (current), then one of 9005 (pack
voltage), 9006 (cell sum), 9013, 9014 (temperatures), 9001 (SOC), 901A (interlock), 900F, 900E (limits), 9003 (health). Cells and
current are refreshed every 80 ms and each slower value every 720 ms. During precharge, use only 9005, 9007, 9009 and 900D.
After it, hold zero torque until every slower value has been read again: temperatures can be about 4 s old at READY.

---

## 13. VCU control design

### 13.1 States

```mermaid
stateDiagram-v2
  [*] --> OFF
  OFF --> WAKE: ignition on
  WAKE --> CHECK: BMS and inverter talking
  CHECK --> PRECHARGE: all checks pass, bus dead
  PRECHARGE --> READY: bus voltage verified, contactors proven
  READY --> RUN: PCM active, inverter in run
  RUN --> READY: PCM inactive
  RUN --> LIMP: recoverable fault
  LIMP --> RUN: clear for 5 s
  WAKE --> FAULT: timeout
  CHECK --> FAULT: check failed
  PRECHARGE --> FAULT: timeout or bad voltage
  READY --> SHUTDOWN: ignition off
  RUN --> SHUTDOWN: ignition off
  RUN --> FAULT: serious fault
  FAULT --> OFF: key-off
  SHUTDOWN --> OFF: bus discharged
```

IMA-CAN messages run in **every** state from WAKE onwards, with zero torque and zero limits until READY.

### 13.2 Closing the contactors

1. DC-DC off, inverter powered but disabled, zero current.
   "Bus" below means the inverter board's voltage, "pack" means BMS 9005. Both must be fresh, and 9005 must agree with 9006 within 2 %.
2. Bus below **20 V + 0.055 V per rpm**, using engine rpm from `0x17D`. If not, a contactor may be welded: stop. At 800 rpm the limit is 64 V,
   against 33–39 V made by the motor [I, confirm in T2]. Above 2,500 rpm, or without a fresh `0x17D`, wait instead.
   The bus takes time to bleed down, so only call it a weld after 15 s above the limit with the engine below 2,500 rpm [starting value].
3. Close precharge. The bus must reach 95 % of pack voltage within 3 s and rise along the expected curve.
   If the bus goes above 105 % of the pack, open everything and start again. Revving the engine can lift it there, about 30 V above the pack at
   5,700–6,000 rpm [I, PC model], and main+ must not close onto that difference.
4. Close main+ only if the pack reading is under 200 ms old, wait 100 ms, open precharge.
5. The bus must hold within 2 % of the pack for 300 ms.
6. Enable the DC-DC. Allow the inverter to run once 12 V has risen.

Opening is the reverse: torque to zero, inverter off, DC-DC off, wait for inverter current near zero (500 ms maximum), open main+, check the bus
falls. "Falls" and "bus discharged" mean below the limit in step 2, so with the engine turning the bus stays live.
After key-off, `0x17D` stops with the PCM: once it has been silent for 5 s, use 0 rpm [starting value].

### 13.3 Torque limits, every 10 ms

```
P_dis   = min(BMS 900F, cell-voltage limit, temperature limit, fuse limit) − DC-DC power
P_chg   = min(BMS 900E, cell-voltage limit, temperature limit, 10.7 kW)
w       = max(rpm, 500) × 0.10472
T_max   =  min(stage torque, stage power / w, P_dis × efficiency / w, motor heat limit, inverter heat limit)
T_min   = −min(stage torque, stage power / w, P_chg / (efficiency × w), motor heat limit, inverter heat limit)
```

- Stage power is **motor shaft power** (section 1), so the DC-DC load doesn't use it up.
- Start with efficiency 0.80, then use measured values.
- Limits fall immediately and rise at no more than 50 Nm/s.
- **Discharge** fades from full at 3.40 V per cell to zero at 3.10 V. **Regen** fades from full at 3.95 V to zero at 4.05 V.
  All are starting values until the cell limits are confirmed.
- Temperature: no regen below 5 °C; discharge halves below 0 °C; both fade from 40 °C to zero at 50 °C (section 8).

### 13.4 Torque path

```
request  = 0x115 torque, only if the frame is fresh, valid and mode is 22 or 40
command  = limit(request, T_min, T_max), then the slew limit
actual   = Honda's current-to-torque table, from the inverter's measured Id and Iq
0x141    = T_max, T_min, actual
```

- Increases: at most 200 Nm/s. Decreases: immediate.
- **Torque estimate.** Use the stock Id/Iq table (`0x1A088`, `0x1A130` in 1K001-J040) as a lookup, not one fixed magnet value. At Honda's
  100 Nm point, the constants in motor-model.md give 109–124 Nm.
  **Unit trap:** Honda's currents and flux are power-invariant dq. Multiply both by 0.816 to get peak-per-phase units. The usual
  1.5 × pole pairs formula with Honda's flux left unconverted reads 126–144 Nm at that point.
- **Independent check:** compare `actual` × speed with bus voltage (`0x190`) × pack current (900D), less the DC-DC load and losses. Average
  over 1 s, because 900D is polled every 80 ms and 9005 only every 720 ms. A difference over 15 Nm for 1 s means the torque
  estimate is wrong: go to LIMP at 20 Nm.
- **DC-DC load:** measured output current × 12 V-side voltage ÷ 0.85 [starting value]. The sensor is in section 11.1. If it fails, assume
  1.5 kW for limits and suspend the independent check.
- Mode 21 (motor start) and mode 23 (auto-stop) give zero torque until test T9 passes.
- Brake and wheel slip: if a wheel locks or VSA acts, regen goes to zero at once.
- **Belt or clutch slip:** if motor rpm climbs faster than 3,000 rpm/s while wheel speed doesn't follow, assist goes to zero at once and
  returns slowly. The 1 December log peaked at about 2,050 rpm/s in gentle driving, so log only at first and set the value from harder
  driving. Kickdown must not trigger it.

### 13.5 Reported state of charge

The PCM bases most decisions on this number.

| Reported SOC | What the PCM does [V] |
|---|---|
| below 25 % | charges at idle, up to 30 % |
| below 40 % | no assist above 30 km/h |
| 37 / 38.5 % | auto-stop not allowed below this |
| 45 / 50 % | EV mode ends / may start |
| 70–80 % | larger EV power allowance above 50 km/h (3 to 7 kW) |
| 75–80 % | regen fades to zero |

**Commissioning mode: report a fixed 36 %.** This prevents auto-stop and EV mode, and removes assist above 30 km/h. The PCM gives none there below 40 %, and full
assist needs 45 % [V], so S3 can't be fully tested in this mode. That's why T8 is split in section 15.

**Normal mode**, once auto-stop is off or proven:

| Real SOC | Reported |
|---|---|
| 20 % | 24 % |
| 30 % | 42 % |
| 35 % | 52 % |
| 80 % | 74 % |
| 90 % | 80 % |

Interpolate between points and move at no more than 0.1 % per second. Battery protection always uses the **real** cell data, never
this number. Real SOC is the BMS value (9001), checked by counting BMS current. Its accuracy across the range is untested.

### 13.6 Idle charging

Without a reflash, the VCU can add to the accessory power in `0x231` B4–5 while the car is stopped and the real SOC is under 60 %. The
PCM subtracts this value when setting idle torque [V in code, untested on the car]. Start with an extra 300 W, up to 1,000 W. Return to
the true value before moving off.

### 13.7 Faults

| Level | Examples | Action |
|---|---|---|
| Warning | one missed BMS reply, coolant warm | log |
| Derate | cell near limit, inverter or motor hot | limits ramp down |
| Limp | torque mismatch, `0x13D` lost | 20 Nm limit |
| Zero torque | `0x115` lost for 40 ms, inverter lost for 50 ms, no cell data for 500 ms, slip | controlled zero torque now, contactors stay closed |
| Open contactors | cell past hard limit, over-temperature, BMS silent for 1 s, interlock, insulation fault | zero torque, then open. Latched until key-off |
| Inverter failed or tripped at speed | gates off above 4,000 rpm | zero limits on IMA-CAN, warn the driver, keep the contactors closed and watch cell voltage and current. Open them only if a cell reaches the 4.20 V hard limit, the pack reaches 60 °C, 900E reads 0 while charging above 5 A for 1 s, or there is an HV safety fault. Otherwise this row overrides "BMS silent" until the engine (`0x17D`) is below 4,000 rpm |
| Hardware | crash switch, emergency stop, watchdog | contactors drop at once; the bus can rise to about 310 V |

---

## 14. VCU firmware

| Layer | Contents |
|---|---|
| Drivers | FDCAN × 3, ADC, GPIO, watchdog, UART |
| Protocol | `honda.c`, `captur.c`, `oi.c`: pack and unpack only |
| Control | `state.c`, `contactors.c`, `limits.c`, `torque.c`, `soc.c`, `faults.c`, `thermal.c` |
| Service | logging, parameters, fault history |

- `captur.c`, `contactors.c`, `safety.c` and `ignition.c` already exist in [`boards/mcm-spoof/firmware`](../boards/mcm-spoof/firmware) with
  PC-based tests. They've never run on hardware. Port them, and change the pack from 34S to 68S.
- **Timing:** a 1 ms tick; IMA-CAN transmit in a timer interrupt at the highest CAN priority; control every 10 ms; BMS every 20 ms.
- The watchdog is kicked only when the control loop, IMA-CAN transmit and fault check have all run.
- No dynamic memory. Every received value carries an age, and stale means invalid.
- Parameters are stored with a CRC. A bad CRC loads safe defaults: stage S0 and 36 % SOC.

**Tests on a PC before any car work**

1. Rebuild every MCM frame in the can1 log exactly (already shown for the message format).
2. Replay can1 requests and check the VCU never exceeds request or limit.
3. Contactor model: welded, open, slow precharge, lost sensor.
4. Remove, delay and corrupt every input message in turn.
5. Run for 24 hours with random faults and check IMA-CAN never misses a frame.

A desk test with the VCU, BMS and inverter board on 12 V only, no HV, needs no motor and is worth doing.

---

## 15. In-car test plan

Each test must pass before the next. Tests T0–T2 can be done with the stock system still fitted or just disconnected.

| Test | What | Pass |
|---|---|---|
| **T0** | Log both buses: key-on, key-off, and MCM unplugged with key on for 30 s (F-CAN may need 120 ohm added, section 11.1) | Key-on sequence and the MCM's F-CAN messages are known |
| **T1** | HV isolated, phases disconnected: insulation at 500 V, resistance, inductance | At least 10 megohm to chassis, phases balanced within 5 % |
| **T2** | Phases still disconnected and insulated, engine at idle, then 2,000 rpm: generated voltage and resolver signals | Voltage proportional to rpm, 35–55 V peak per 1,000 rpm; projected peak at 6,300 rpm below 350 V |
| **T3** | VCU replaces the MCM, no HV, S0, 36 % SOC | Car starts on the 12 V starter and runs with no unexpected PCM faults. 12 V battery on a charger |
| **T4** | BMS current checked with a known current; inverter voltage checked against a meter. Then HV on, motor phases disconnected: 20 contactor cycles, DC-DC on | Current within 5 %, voltages within 2 %, every close verified, 13.5–14.5 V, all faults open the contactors |
| **T5** | Phases connected, in Park at idle, wheels chocked: resolver offset, then 5–10 A. Tune the current-loop gains, then stop the command frames | Correct direction, stable current, no trips. Zero torque within 50 ms of the last frame at idle and 2,000 rpm |
| **T6** | Idle, small charging torque up to 10 Nm | Reported torque agrees with battery power ÷ speed within 15 % |
| **T7** | Private ground, S1 then S2, below 3,000 rpm until zero torque is proven higher up | No torque mismatch, CVT slip, or unexpected movement |
| **T8a** | S3 in commissioning mode (36 % reported): assist below 30 km/h, regen, heat soak | Temperatures level off, no PCM faults |
| **T8b** | S3 in normal mode, assist above 30 km/h. Needs auto-stop off (section 9), flashed with the bench-PCM procedure passed first, or T9 passed | As T8a, and 100 km without a fault |
| **T9** | Restart the engine with the IMA motor | 50 clean restarts before auto-stop is ever allowed |
| **T10** | PCM changes: stage 1, then S4, then S5 | Bench-PCM flash procedure passed first |

At every stage, test the emergency stop, unplug each CAN connector in turn at a standstill, and confirm the engine still runs normally.
**T2 checks the model:** if the projected peak is above 350 V, or doesn't rise evenly with rpm, stop before connecting the inverter.
**Brakes come first:** no driving tests, T7 onwards, until the brake pedal and hydraulics have been checked and any fault fixed. Losing regen puts all
braking on them.

T1 needs a 500 V insulation tester, which has to be borrowed or bought.

---

## 16. Work packages and open questions

| WP | Work | Needs |
|---|---|---|
| 1 | T0 captures | existing logger |
| 2 | T1 and T2 motor measurements | insulation tester, LCR meter, oscilloscope |
| 3 | VCU schematic and board from the existing generator | pin check |
| 4 | VCU firmware and PC tests | WP1 |
| 5 | Inverter: board, resistor change, boost bypass, firmware | |
| 6 | Desk test: VCU, BMS and inverter board on 12 V | WP3–5 |
| 7 | Mechanical: mounts, cooling, HV cables, fuse, contactor, interlock | measurements |
| 8 | T3–T8 | WP1–7 |
| 9 | T9, T10 and PCM work | WP8 |

**Start with WP1 and WP2.** They're cheap, need no new hardware, and can change the design.

| Question | Blocks |
|---|---|
| What does the MCM send at key-on, and on F-CAN? | T3 |
| Motor insulation, voltage per rpm, resolver pairing and offset | T5 |
| Is shorting the three phases safe for this motor, and worth adding to the inverter firmware? | S3 |
| Pack bus bars: condition and repair | T4 |
| Yaris phase-current rating | S3 |
| Yaris DC-DC resistor values the same as the Prius? Output current? | T4 |
| Modified inverter torque command: smooth through zero? | T5 |
| Is BMS current (900D) correct with real current flowing? | T4 |
| Captur cell voltage limits, BMS power limit when warm and half charged, precharge resistor | T4 |
| Does the PCM accept 250 V on `0x111`? | later, optional |
| What does the CVT do when `0x179` discharge is below 1,500 W? It sets inhibit reason 54 (`0x4FA98` in 37806-RBJ-J590, J690, J780) [V], effect untraced. S0 and every state before READY send zero | T3 |
| Are the Captur car-frame checksums right, other than `0x0F5`? | T4 |
| Which PCM and CVT versions are in the car? | T8b, T10 |
| Does the 12 V starter work in all conditions? | T3 |
| Does the Yaris inverter fit in the IPU bay? | WP7 |

### Sources

- This repository: [drive logs](../analysis/drive-logs-2026-12-01/id_map.md), [torque map](../analysis/firmware-j-series/torque-power-rpm-full-system.md),
  [CVT torque path](../analysis/firmware-j-series/cvt-torque-path.md), [MCM emulation notes](mcm-emulation-spec.md),
  [battery ECU](../analysis/firmware-j-series/mcm-dmcm-becm.md)
- Captur pack bench notes (`captur-pack-docs`, not in this repository)
- [OpenInverter Gen3 wiki](https://openinverter.org/wiki/Toyota_Prius_Gen3_Board), [Yaris/Auris DC-DC thread](https://openinverter.org/forum/viewtopic.php?t=1039),
  [stm32-sine releases](https://github.com/jsphuebner/stm32-sine/releases)
