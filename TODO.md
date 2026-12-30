# To do

This is the running list for the whole conversion (the MCM replacement board, and stage 2 of the spoof board: ZombieVerter and Toyota inverter in place of the MCM), in priority order. It gets updated each session.

- [x] = done
- [ ] = open
- (new) = added this session

## Current plan: VCU, Yaris inverter, 250 V pack

Design and test gates: [`docs/vcu-yaris-project.md`](docs/vcu-yaris-project.md).

- [ ] (new) T0: log both CAN buses at key-on, at key-off, and with the MCM unplugged (section 2, items 1 and 2).
- [ ] (new) T1/T2: motor insulation, resistance, inductance and generated voltage, in the car. Confirms the 250 V choice.
- [ ] (new) Captur BMS current: check 900D doesn't follow `0x0F5` bytes 6-7, then check it with a known current.
- [x] Captur cells: VE-J 5 Ah NMC, 68 in series; pack fuse 225 A, 500 V.
- [ ] (new) Captur: repair the bus bars, measure the precharge resistor, confirm cell voltage limits, re-read 900F at about 50 % charge and 20–25 °C.
- [x] Yaris inverter part number: G9200-52033. DC-DC: change the eight resistors (decided).
- [ ] (new) Yaris inverter: phase-current rating, check R623–R630 are 120k, fit in the IPU bay.
- [x] Inverter firmware: signed current command, counter, CRC and timeout, written and PC-tested ([`firmware/inverter`](firmware/inverter)).
- [ ] (new) Inverter firmware: read `hwver` and `version` from the board, then test start, stop, timeout and replies on 12 V.
- [ ] (new) Inverter: raise the current-loop gains in steps before going above 3,000 rpm.
- [x] OpenInverter motor starting values: [`docs/oi-motor-parameters.md`](docs/oi-motor-parameters.md).
- [ ] (new) Read the resolver offset in HDS with its units, as a cross-check.
- [ ] (new) Read the car's exact MCM, PCM and CVT versions. Also needed for the tuned MCM below.
- [x] VCU board v0.2: circuit, layout and pin map ([`boards/vcu`](boards/vcu)). Untested.
- [x] (new) Dual-mode VCU board v0.1: fork of v0.2 for the Yaris inverter or an OI mini with the MPI, plus stock pack block voltages ([`boards/vcu-dual`](boards/vcu-dual)). Untested.
- [x] (new) Order-ready files for both VCU boards: out-of-stock parts replaced, converter pins confirmed ([v0.2](boards/vcu/README.md#before-ordering), [dual-mode](boards/vcu-dual/README.md#before-ordering)). Not ordered.
- [ ] (new) Choose between VCU v0.2 and the dual-mode board, then order one. **On hold since 30 December.** Recheck stock and prices first.
- [ ] (new) VCU board: [checks on the car](boards/vcu/README.md#check-on-the-car) (F-CAN ohms, Honda relays 1 and 2).
- [x] VCU firmware that doesn't need the key-on capture, PC-tested ([`firmware/vcu`](firmware/vcu)).
- [x] (new) Firmware for the dual-mode board: DC-DC and MPI serial, OI mini supply, bus voltage and gates, block monitor. PC-tested ([`firmware/vcu`](firmware/vcu#dual-mode-board)).
- [ ] (new) Dual-mode board: capture C20, A25 and A26 with a logic analyser on the stock car, to confirm the baud rates and frames.
- [x] (new) Dual-mode board firmware: charge state, power, voltage and temperature limits for the stock NiMH pack. PC-tested.
- [ ] (new) Stock pack: measure one battery temperature sensor (ohms at a known temperature) and the current sensor's output at a known current.
- [ ] (new) VCU firmware: key-on exchange and F-CAN frames, after the key-on capture.
- [ ] (new) Desk test on 12 V: VCU, BMS and inverter board.
- [x] (new) Brake pedal and hydraulics: sorted, reported 30 December.
- [ ] (new) Turn auto-stop off in the PCM before T8b, after the bench-PCM flash procedure has passed.
- [ ] (new) Trace what CVT inhibit reason 54 does, before T3.

## Option 1: tuned Honda MCM (34S or 68S pack)

Design: [`docs/tuned-mcm-design.md`](docs/tuned-mcm-design.md). Code: [`firmware/tuned-mcm`](firmware/tuned-mcm). There is no loadable MCM file.

- [x] (new) Pack CAN messages, 34S and 68S values, and fault behaviour written down.
- [x] (new) Check the free memory in the battery-side firmware (BECM J060). The patch should fit.
- [x] (new) Battery logic and ESP32 pack translator written and PC-tested.
- [ ] (new) Bench test the ESP32 pack translator.
- [ ] (new) Measure the contactor output polarity on the spare MCM.
- [ ] (new) Join the battery logic to Honda's BECM program.
- [ ] (new) 68S only: find the MPI trip voltage, capacitor and IGBT ratings before any 68S test.
- [ ] (new) 68S only: trace where the DMCM's start-up voltage scale is set.

## 0. MCM replacement board (option B, `boards/mcm-replacement`): on hold, reference only

- [ ] (new) Donor IPU checks and measurements: [`docs/measurements.md`](docs/measurements.md). Items 1-4 and 8 can change the board.
- [ ] (new) Replace the placeholder harness connectors, outline and mounting holes with the measured ones, re-place and re-route.
- [ ] (new) On the spare MCM, unpowered: trace connector C gate pins to their driver (push-pull or open-collector, any pull-up and its rail), and note the MPI-side input type (optocoupler or logic). Ohms across IMA-CAN and F-CAN H/L at the MCM end to decide termination. Note how SCIMD and IPUA are driven and pulled up. These answers remove the 18 board solder jumpers.
- [ ] (new) v0.3 layout, one re-route: the jumper cuts, the forum rail fixes and basic-part swaps already in `design.py`, the measured connectors and outline, and the 12 V spots inside the 0.2 mm Power rule.
- [ ] (new) After first power-up of the OI circuit, set `uax` to the measured VCCIO (3.30 V, not 3.33 V).
- [ ] (new) Pick the controller (STM32G474 recommended) and get JLC quotes from `boards/mcm-replacement/*/fab/`.
- [ ] (new) Controller firmware: MCM emulation on IMA-CAN and F-CAN, Captur BMS, contactors, IPUA decode to the OI circuit's UDC.

## 1. Logger: get bus 1 (IMA-CAN side, MCP2515) receiving

- [x] Connector columns checked. Power and GND are on pins 1/4, bus 0 on 2/5 and bus 1 on 3/6. Both buses work on 2/5 and neither on 3/6, so the wiring isn't the fault.
- [x] Gerber check (new): the v1.1 copper is correct from connector to transceivers, MCP2515 and DevKitC. v1.0 boards had CAN-L unconnected and 3V3 not reaching the DevKitC; yours behaves like v1.1.
- [x] PQ35 translator history, **corrected**. The van's MCP2515 does transmit 0x0FD with the 16 MHz sketch. The "never on the bus" notes came from the 8 MHz sketches, which ran the MCP2515 at 1 Mbit/s; loopback still passed because it never leaves the chip. So that history says nothing against this board design. The PQ35 repo is now sorted: the 8 MHz files are in `archive/`.
- [x] Logger crystal setting checked (new): the original logger build already used 16 MHz, so the 8 MHz mistake isn't the cause here.
- [ ] **A/B test, the quickest one.** The logger and van are two boards from the same batch. Flash Jamie's single-bus sketch (`CanMITM-VW2MQB-speed-singlebus`, MCP2515 only) onto the logger board and play 0x288 into pins 3/6. If 0x0FD comes back and serial shows RX/TX counting, the board is fine and the fault is in the logger firmware: send its serial log. If RX stays at 0, that unit's bus 1 is faulty.
- [ ] (new) Van: note which sketch is flashed and which connector pins the van CAN and rack use. Single-bus = both on 3/6; two-bus = van on 2/5, rack on 3/6.
- [ ] (new) Logger: when frames arrive on pins 2/5, does SavvyCAN label them bus 0 or bus 1? Bus 1 would mean the MCP2515 is on 2/5, contradicting the Gerber trace.
- [ ] Read the marking on bus 1's crystal (16.000 or 8.000).
- [ ] Flash `insight_can_logger_merged.bin` and connect to the car. Bus 1 now searches 16, 8 and 20 MHz on its own; watch serial for `crystal confirmed` or `not the 16 MHz on the BOM`.
- [ ] (new) If bus 1 is still silent: flash `insight_can_logger_BENCH_ONLY.bin` on the bench, never the car. Bridge 5↔6 and 2↔3, close one terminator, and read PASS or FAIL for each direction.
- [ ] (new) If the bench test fails, measure on CAN1_U1: pin 3 = 3.3 V, pin 2 = 0 V, pin 8 ≈ 0 V. Then beep pins 7/6 through to connector 6/3, and reflow or replace CAN1_U1, then the MCP2515.
- [ ] (new) Flash the normal build back after any bench test.

## 2. Captures (both buses at once, once bus 1 works)

1. [ ] **MCM unplugged, key on, engine off, ~30 s.**
   - Shows which IMA-CAN IDs disappear, settling the 7-ID list and who sends 0x13D/0x147/0x41B.
   - Shows whether the MCM transmits on F-CAN.
   - Shows what the PCM sends when the IMA is missing.
2. [ ] **Key-on wake-up and key-off, MCM connected.** The first 2 s of start-up is the handshake the ZombieVerter must copy.
3. [ ] **Key on, engine off, slow pedal sweep 0 → floor → 0, twice.** Separates pedal from throttle plate (0x13A D2 vs 0x136 D4) for the ZombieVerter's throttle input.
4. [ ] **Stationary brake presses: light, medium, hard, each held 3 s.** Calibrates the 0x1AA D6D7 brake-pressure candidate.
5. [ ] **One drive with both buses, including steady 25–50 km/h light-throttle cruising.** Lines up IMA-CAN with F-CAN and HDS. More EV-cruise episodes.
6. [ ] **SOC experiment through the MITM board.** Replay 0x231/0x307 at fixed 40 / 60 / 75 % on the same road and watch fuel cut (0x17D D3 bit0). P0A7F, which was holding this up, is resolved (30 December).
7. [ ] **Cold start (coolant under 40 °C) and the warm-up drive.** For the slow temperature-like bytes and the IMA key-start crank request.
8. [ ] **Full-throttle pull and hard braking from 60 km/h.** Max assist and regen, and how 0x141 available torque moves with SOC and temperature.
9. [ ] **Narrated toggles at idle: A/C, rear demist, headlights, ECON, S and L.** For switch bits, idle-stop inhibitors, DC-DC load and the 0x191 S/L values.
10. [ ] **HDS: PGM-FI data list while logging F-CAN, plus a DTC read and clear.** More F-CAN ground truth.

## 3. Decode (from the new captures)

- [ ] IMA-CAN: 0x115 D6 bit4; 0x231 D5D6 (not current, see analysis/becm-can-map); 0x179 D7 bit3; 0x307 D1; 0x12F scale and A vs B; 0x14B D4D5; 0x14D D3/D4; 0x173 D1 and D6D7; 0x318 D1–D5; 0x383 D2/D4/D7; 0x13D D3D4; 0x41B.
- [ ] F-CAN: 0x097, 0x161, 0x164 D4/D5, 0x166 D2D3, 0x18E, 0x21E, 0x221, 0x294, 0x324 D2–D4, 0x377–0x386, 0x465.
- [ ] Physical senders from capture 1, not from clock groups.

## 4. Build

- [ ] ZombieVerter Honda IMA class:
  - Send the MCM IDs (7, unless capture 1 says otherwise) with the Honda checksum and counter.
  - Read the 0x115 torque request.
  - Set 0x141 available torque from the Captur BMS limits.
- [ ] Bench test it on the MITM board against the real PCM with the MCM unplugged, before driving.

## Done

- [x] 2026-12-01 drive logs synced to video and narration, every ID decoded, review folded in (`analysis/drive-logs-2026-12-01`).
