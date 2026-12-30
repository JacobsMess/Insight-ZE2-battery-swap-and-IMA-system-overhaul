# Open-sight: integrating the replacement board with the stock PCM

> **Superseded 28 December 2026** by [vcu-yaris-project.md](vcu-yaris-project.md). Kept for its findings and reasoning.

9 December 2026. J chose option B ([`boards/mcm-replacement`](../boards/mcm-replacement)) over spoofing. This doc sets out what the board can and can't change, what it must emulate, and what's still open. The frame decodes are in [`id_map.md`](../analysis/drive-logs-2026-12-01/id_map.md) and the PCM logic is in [`pcm-fuelling-and-mitm.md`](../analysis/pcm-firmware/pcm-fuelling-and-mitm.md).

## What B wins, and where the PCM still decides

| Goal | Can B do it? | How, and the limit |
|---|---|---|
| No battery spoofing | **Yes** | Captur BMS on the private bus, with real limits. The board computes SOC and allowances from real data. |
| Fans and pumps, contactors, run-on | **Yes** | The board's own outputs. |
| **More EV cruise availability** | **Yes, the biggest win** | The PCM allows EV cruise only at enough SOC (≥50 % entry, <45 % exit, cal 0x1BD5E). B reports a *mapped* SOC on `0x231`/`0x307`, holding the reported value in band 4 across most of the Captur's real window. 34S2P has about twice the NiMH's amp-hours, so there's real energy behind it. |
| **Longer EV cruise episodes** | **Partly, via SOC** | The pedal exit compares demand to an EV power budget. On 3150/3160 the normal table allows 3 kW above 50 km/h up to 70 % SOC, rising to 7 kW at 80 %. Reporting SOC around 75–79 % may give about 5–6.6 kW. See [ima-control-overview.md](../analysis/firmware-j-series/ima-control-overview.md). |
| (other permits) | **Not from the MCM side** | The PCM holds EV only while about 15 permits all pass (see the [J-series findings](../analysis/firmware-j-series/)). They include an rpm window of target idle + 100 up to 3200, a possible speed ≥ 30/25 km/h, motor target > 0, and several unidentified ones (the demand exit is probably among these). J has held EV at 60 mph, so the window itself isn't the main limit at speed. Only the motor-target permit is fed from the MCM side, through the `0x141`/`0x261` clamp. None of these come from the MCM. The lever is a **PCM calibration change**: lower the floor. That needs a reflash, with a spare PCM to work on. |
| More assist and regen | **Partly** | The PCM's request = min(its own assist map, `0x261` B0B1, `0x141` B0B1). Regen is the same with B2B3 (verified, `0x8219C`). So B can lower the request but can only raise it up to the PCM's own maps. Beyond that, B adds torque itself (next row) or the PCM maps are recalibrated. Hardware bounds are the motor, MPI current and thermal limits, and the ~170 V ceiling. |
| Torque beyond what the PCM requests | **Possible, but caution** | e.g. a gain on the request in EV cruise, which lowers pedal demand and so delays the exit. **The CVT sizes belt clamping from the larger of the `0x141` actual and the `0x115` request, plus a margin**, so actual torque must be reported truthfully. Peter's IMAC&C does a cruder version on CR-Z and G2 Insight. On an HCH2, injecting torque during cruise kept the engine in fuel cut. Bench and road testing only, with a small cap. |

**Architecture note (verified):** inside the stock MCM the BECM is the I-CAN gateway; the DMCM talks to it over a 60-byte UART frame. A *BECM-only* replacement that keeps the Honda DMCM is now a credible stage 1 (see below).

**Bottom line.** B is the right end state for J's goals. Its EV-cruise gain comes from SOC mapping, which is the same lever the cheap MITM tests. Run that test before ordering boards: it validates the strategy B depends on.

## Frames to emulate

**I-CAN, to the PCM and CVT.** All need the Honda nibble checksum and 2-bit counter, at stock period. Start-up timing comes from the key-on capture.

| ID | Period | Behaviour |
|---|---|---|
| `0x111` | 10 ms | Motor rpm (from OI), DC-link V × 0.01, D6 0x88 running / 0x84 engine stopped |
| `0x141` | 10 ms | Max/min available and actual torque × 0.02 Nm. Max/min are derived from BMS discharge/charge power ÷ speed, motor and MPI limits, then ramp-limited. Actual is OI's measured torque estimate, always truthful. D7 status bits: copy stock until the fault bits are mapped. |
| `0x169` | 10 ms | Battery power s16 W (real), D3–D6 mirror `0x179` |
| `0x179` | 10 ms | **BECM power limits**: B0B1/B2B3 charge/discharge allowance, s16 W (verified in BECM, matches HCH2). The PCM caps it with `0x169` B4B5 at 13,000, with no minimum needed for assist or EV. The J-series CVT needs B2B3 ≥ 1500. Send the real BMS limits. |
| `0x231` | 40 ms | Mapped SOC × 0.01 % in D3D4. D5D6 unknown (0–600): replay. |
| `0x261` | 40 ms | ±100 Nm constant in all logs. Keep constant. |
| `0x307` | 100 ms | Temp-like D2 (from the BMS), mapped SOC copy in D3D4 |

**F-CAN.** `0x143` (constant) and `0x166` (sustained discharge limit, W) are received by the PCM. The MCM-unplugged capture confirms whether anything else is needed.

**Diagnostics.** HDS UDS responses are optional. Without them HDS just shows the IMA as not responding.

**Timeouts.** After 20 bad frames or a timeout, the PCM latches all MCM values to zero until the next key cycle. Never stop transmitting while the key is on.

**Inputs to honour.** `0x115` mode (0x21 restart, 0x22 stopped, 0x23 auto-stop, 0x40 drive) and the torque request. `0x17D` fuel cut and rpm. `0x173` D1 bit 6, which gives 0.34 s warning of an EV exit and so time to pre-ramp torque.

## SOC mapping strategy

- Report mapped SOC: real 30–85 % maps to reported 52–72 %, which is band 4 with margin. Below real 30 %, ramp the reported value down through 45 % so the PCM charges. Above real 85 %, ramp up through 80 % so the PCM stops charging.
- Rate-limit reported SOC (for example 0.1 %/s) so the PCM never sees jumps, which the logs show it reacts to.
- Keep `0x231` and `0x307` identical, as stock does.
- Tune the bands from the SOC MITM test results, not from this table.

## Board-own torque (pedal top-up)

The board can command torque the PCM didn't ask for, because it drives the motor. The signals available:

| Signal | Where | Status |
|---|---|---|
| Accelerator pedal | F-CAN `0x13A` D2 (0 in fuel cut, about 53 in EV cruise) | Candidate; confirm with a pedal sweep. Or wire-tap the APP sensor directly. |
| Gas pressed and brake switch | F-CAN `0x17C` D5 bit 7 and bit 0 | Confirmed |
| Throttle plate | F-CAN `0x136` D4 | Strong candidate |
| PCM demand | I-CAN `0x12F` A and B (engine-torque-like), `0x115` D2D3 IMA request | `0x12F` scale unknown |
| Speed, gear | F-CAN `0x158`, I-CAN `0x13D` D5 | Confirmed |

The safe form is **final torque = PCM request + a capped top-up from the pedal**. Use it in assist and EV cruise only. Brake, ABS or VSA activity, or any stale or implausible input, zeroes the top-up. Report the true total on `0x141` D5D6.

It can't stop the PCM resuming fuel, because the exit trigger is pedal-derived. What it does is let the driver hold speed with a lighter pedal, which keeps the PCM below its exit threshold.

Risks:
- **CVT belt clamping.** This is unverified: the CVT reads `0x141`, but its use of the words isn't traced.
- **PCM request-versus-actual plausibility faults.**
- **Regen during ABS events.**
- **Unintended acceleration** on a bad pedal decode.

## Prior art: Peter Perkins (retepsnikrep)

| Car | Method | Reported result | Source |
|---|---|---|---|
| G1 Insight | "Current hack": resistors in parallel with the BCM shunt and the MCM's eight current-sense lines make both read about 70 % of true current. Fuse goes from 100 A to 150 A. | About 40 % more current, about 14 kW. The 60 % version sets faults. | [Autopian](https://www.theautopian.com/honda-insight-owners-are-hacking-their-cars-for-more-power-with-super-cheap-components/comment-page-1/), [insightcentral](https://www.insightcentral.net/threads/40-current-hack.132323/) |
| G1 Insight | Stock 600 V IGBT run at higher pack voltage with lithium | Tested to 250 V. 220 V is sensible because of the DC-DC. Peaks of about 22 kW. No motor failures reported, but there's no motor temperature sensing. | [insightcentral](https://www.insightcentral.net/threads/overdriving-the-ima-motor-for-ev-mode.125604/) |
| CR-Z, ZE2 | Lithium conversion and boosted IMA; OBDIIC&C forces SOC low/med/high | Reported as about 30 kW assist on an Insight and a CR-Z. This is second-hand: the method and voltage haven't been read. | [GRM build thread](https://grassrootsmotorsports.com/forum/build-projects-and-project-cars/cr-z-si-building-the-real-hybrid-hot-hatch/190814/page1/), [ZE2 thread](https://www.insightcentral.net/threads/converting-my-nimh-insight-ze2-to-lithium-and-boosting-ima-performance.127274/), [CR-Z thread](https://www.crzforum.com/threads/converting-my-nimh-crz-to-lithium-cells-supercaps-and-boosting-ima-performance.94294/), [tuning thread](https://www.crzforum.com/threads/tuning-the-lithium-cars-for-more-ima-power.96444/), [manual IMA control](https://www.insightcentral.net/threads/manual-ima-control-for-the-cr-z-insight-g2-fit-hybrid-and-hch2-civic.129616/) |

What this means here:
- **The stock MCM's 10 kW clamp is a measurement limit, not a hardware limit.** If the MCM under-reads current, it delivers more. On the ZE2 that would mean scaling the MPI phase-current and battery Hall sensor signals. That's a stock-MCM fallback to Open-sight.
- **Forcing SOC is the same lever as the `0x231` mapping.** Peter already does it on G2-era cars.
- **The G1 voltage results don't carry over to the ZE2 MPI.** It has different film capacitors and a different DC-DC. The ~170 V ceiling stands until Peter's G2 pack voltage is known.
- The forum pages block automated reading, so the ZE2 and CR-Z threads still need to be read in full.

## Staged route: BECM replacement first (new, 9 Dec)

The J-series analysis shows the DMCM gets everything over the BECM's UART link: torque request, fuel cut, `0x318`, and the allowances. A board that replaces only the BECM would:
- **keep Honda's motor control, resolver handling and DC-DC**, so no FOC, gate-drive or IMA-cranking work;
- talk to the Captur BMS, send real allowances to the DMCM, own all seven I-CAN frames and the SOC mapping, and drive the fans and pumps;
- still be capped at the DMCM table (the car's DMCM matches J040: about +8–11.5 kW assist, −14 kW regen, 100 Nm). The DMCM ignores `0x179`, so the allowances act through the PCM.

It needs the 60-byte link decoded on the bench (baud is about 313 kbps, not yet confirmed) and the BECM physically bypassed on the MCM board. Open-sight (full replacement) stays the route past 10 kW. Most of the BECM-replacement firmware carries straight over to it.

## Engine start, DC-DC and other MCM jobs

- **IMA cranking.** Auto-stop restarts (`0x115` mode 0x21) need crank torque from the motor at 0 rpm. That needs a good resolver offset (read from HDS) and tuned OI start-up current. Until it's proven, keep auto-stop disabled by reporting low SOC during the stop request. Cold starts use the 12 V starter if the car has one. Confirm this in the ETM.
- **DC-DC (12 V).** The MCM commands the DC-DC over the SCIMD serial line and reads it on SCIDM. Both are decoded: [DC-DC and MPI serial links](../analysis/firmware-j-series/dcdc-mpi-serial-links.md).
- **MPI interface.** Gate input type, IPUA content, current sensor scaling and over-current thresholds.

## Faults and limp-home

| Level | Trigger | Action |
|---|---|---|
| Derate | BMS limit, cell or MPI temperature, low or high SOC | Ramp `0x141` max/min toward 0 at no more than 50 Nm/s, keep frames alive |
| IMA off | BMS fault, isolation fault, OI fault, `0x115` stale >50 ms, resolver fault | Torque command 0 now. Report max = min = actual = 0 with the stock fault status bits. Then open contactors once current is near 0. The engine keeps driving. |
| Board silent | Controller crash or power loss | Watchdog holds the OI at zero torque (private CAN timeout) and drops contactors. The PCM's `0x141` timeout already zeroes the IMA torque and sets the IMA light. The car drives as a 1.3 petrol. |

Rules: never command torque that the PCM hasn't requested beyond a configured cap. Never report anything other than the true torque on `0x141` D5D6. Contactors close only after precharge has been verified with the BMS, and open only at near-zero current unless the BMS demands otherwise.

## Outstanding items, in order

1. **SOC MITM test** (existing logger hardware). Fixed 40/60/75 % on `0x231`/`0x307`, plus an inflated `0x141` max. Proves the levers before money is spent.
2. **MCM-unplugged capture and key-on/off capture** (both buses). Gives the PCM's reaction, the F-CAN frames and the start-up handshake.
3. **Logic-analyse the BECM↔DMCM UART (60-byte frame) and the helper-chip SIO0 link on the donor MCM**; confirm `0x179` limits (done in firmware), `0x231` D5D6 and the `0x141` status bits. Pulling sensors on the donor MCM on the bench produces the fault patterns.
4. **SCIMD/SCIDM DC-DC serial** (logic analyser on the car, MCM connected).
5. **Bench measurements** from [`measurements.md`](measurements.md): outline, gate inputs, contactors, resolver pairing, IPUA.
6. **Resolver offset from HDS** for OI. Pole pairs (6), Ld/Lq and flux are estimated in [`motor-model.md`](../analysis/firmware-j-series/motor-model.md).
7. **MPI non-destructive voltage checks** (~170 V ceiling, 34S2P).
8. **v0.3 board layout**, then order.
9. **Bench bring-up** with the donor MPI and motor: spin, torque, IMA crank at 0 rpm.
10. **Car bring-up**: CAN emulation with zero torque first, then the derate path, then assist and regen, then the SOC map, then auto-stop.
