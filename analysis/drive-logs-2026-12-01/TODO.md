# To do

The list is in priority order. Each capture names what it should settle.

## Logger

- [ ] Find pin 4 (GND) with a meter, then wire bus 1 to the other outer column: pin 6 = H, pin 3 = L.
- [ ] Flash the new firmware and watch the serial log. Bus 1 should print `self-test passed` and then frames/s.
  - If it reports a self-test or SPI fault, reflow the MCP2515 and its 16 MHz crystal.

## Captures (both buses at once from now on)

1. [ ] **MCM unplugged, key on, engine off, ~30 s.**
   - Shows which IMA-CAN IDs disappear, settling the 7-ID list and who sends 0x13D/0x147/0x41B.
   - Shows whether the MCM transmits anything on F-CAN.
   - Shows what the PCM sends when the IMA is missing.
2. [ ] **Key-on wake-up and key-off, MCM connected.** The first 2 s after key-on is the handshake the ZombieVerter must reproduce: start-up values, 0x147 = 0xFF, timing of first frames.
3. [ ] **Key-on, engine off, slow pedal sweep 0 → floor → 0, twice.** Separates pedal from throttle plate (0x13A D2 vs 0x136 D4) for the ZombieVerter's throttle input.
4. [ ] **Stationary brake presses: light, medium, hard, each held 3 s.** Calibrates the 0x1AA D6D7 brake-pressure candidate.
5. [ ] **Same drive with both buses, including steady 25–50 km/h light-throttle cruising.** Lines up IMA-CAN with F-CAN and HDS in one log. Gets more EV-cruise episodes.
6. [ ] **SOC experiment via the MITM board.** Replay 0x231/0x307 at fixed 40 %, 60 % and 75 % on the same road and watch fuel cut (0x17D D3 bit0). This is the only way to test the SOC-gate idea.
   - Hold off until the pending P0A7F is cleared or understood, so the fault state doesn't confound it.
7. [ ] **Cold start (coolant under 40 °C) and the warm-up drive.** Identifies the slow temperature-like bytes: 0x41B D1, 0x307 D2, 0x383 D2, 0x318 D5, F-CAN 0x166 and 0x21E/0x221/0x294/0x377–0x386. Also captures the IMA key-start crank request.
8. [ ] **Full-throttle pull and hard braking from 60 km/h.** Max assist and regen, and how 0x141 available torque moves with SOC and temperature.
9. [ ] **Narrated toggles, engine idling: A/C, rear demist, headlights, ECON, S and L.** For the switch bits, idle-stop inhibitors, DC-DC load and the 0x191 S/L values.
10. [ ] **HDS: PGM-FI data list while logging F-CAN, plus a DTC read and clear.** More F-CAN fields with ground truth. Does P0A7F come straight back?

## Decode (from new captures)

- [ ] 0x115 D6 bit4; 0x231 D5D6; 0x179 D1–D4; 0x12F scale and A vs B; 0x14B D4D5; 0x14D D3/D4; 0x173 D1 and D6D7; 0x24F D1; 0x318 D1–D5; 0x383 D2/D4/D7; 0x13D D3D4; 0x41B.
- [ ] F-CAN: 0x097, 0x161, 0x164 D4/D5, 0x166, 0x18E, 0x21E, 0x221, 0x294, 0x324 D2–D4, 0x377–0x386, 0x465.
- [ ] Which board sends what: physical senders from capture 1, not from clock groups.

## Build

- [ ] ZombieVerter Honda IMA class: send the 7 MCM IDs (or whatever capture 1 says) with the Honda checksum and counter, read the 0x115 torque request, and set 0x141 available torque from the Captur BMS limits.
- [ ] Bench test it on the MITM board against the real PCM, with the MCM unplugged, before driving.
