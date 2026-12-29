# Honda Insight ZE2 (JDM) IMA firmware: DMCM 1K001 and BECM 1K101

Scope:
- **DMCM** 1K001-RBJ-J040-M1 and J540-M1. V850E, little-endian.
- **BECM** 1K101 J060, J550 and J630. M32R (M32176), big-endian.

Code is based at 0x10000. This was confirmed because the descriptor pointers resolve at that base. All addresses in this report are CPU addresses.

Unless stated otherwise, DMCM addresses refer to **J540** and BECM addresses refer to **J060**.

Confidence key:
- **H** = confirmed by code and data.
- **M** = strong inference.
- **L** = hypothesis.

---

## 0. Headline: the BECM is the gateway, and the DMCM is not on I-CAN (H)

The DMCM's AFCAN controller (0x3FEE000) only registers **F-CAN** traffic. This is done through 0x4d6d0:
- TX: 0x7A1.
- RX: 0x158, 0x17C, 0x191, 0x324, 0x7A0.

The DMCM also handles some I-CAN messages, but it registers them through a second table (0x54d5c, bus=1). That table maps them onto offsets in a frame tunnelled over UART to the BECM. The frame offset table is at 0x665ac.

| ID | Slot | Offset |
|---|---|---|
| 0x115 | 2 | 0 |
| 0x17D | 3 | 8 |
| 0x318 | 4 | 16 |
| 0x179 | 5 | 24 |
| 0x169 | 8 | 32 |

The DMCM's own I-CAN outputs go up the same tunnel through sender 0x544cc: 0x111, 0x141, 0x143 and 0x19C. The 0x111 builder is at 0x62956–0x62a56.

**BECM CAN1 (I-CAN)**, registered through 0x4e3f8:
- TX:
  - 0x169 (DLC 8)
  - 0x179 (8)
  - 0x231 (7)
  - 0x261 (5)
  - 0x307 (5)
  - 0x111 (7, relayed)
  - 0x141 (8, relayed)
- RX: 0x115, 0x17D, 0x24F, 0x318.

**BECM CAN0 (F-CAN)**, registered through 0x4da88:
- TX: 0x166 (4), 0x143 (relayed), 0x7A1 (8).
- RX: 0x21E, 0x221, 0x158, 0x17C, 0x191, 0x324, 0x7A0.

**BECM routing classes.** The class table is at 0x5152c and the router at 0x56764.

| Class | Destination | IDs |
|---|---|---|
| 1 | CAN only | 0x111, 0x141, 0x169, 0x231, 0x261, 0x307 |
| 2 | Serial to the DMCM only | 0x115, 0x17D, 0x318 |
| 3 | Both CAN and serial | 0x179 |

J550 (contributed analysis, [`../becm-can-map`](../becm-can-map)) puts **0x169 in class 3 as well**. That fits the DMCM, which expects 0x169 at tunnel offset 32 and uses it in its PI trim, so the class-1 entry above is J060-specific or a misread.

**BECM receive path for DMCM data:**
- Data from the DMCM lands at 0x807f1f, with slots 0x111→0, 0x141→8, 0x19C→16 and 0x143→24. The code is at 0x539b0–0x53b00.
- The BECM copies the bytes through 0x807dcb, recomputes the Honda nibble checksum and counter, and transmits them on I-CAN.
- 0x143 goes out on F-CAN.

This explains why the 1 Dec drive logs put all of these IDs under one "IMA_B" crystal. The BECM transmits them all, including the "MCM" frames.

**Consequence for an OI or replacement board:**
- Sniffing or spoofing I-CAN cannot command the DMCM directly. Whatever the DMCM sees from the PCM (0x115, 0x17D, 0x318) and from the BECM (0x179, 0x169) reaches it only through the BECM↔DMCM UART.
- So either keep the stock BECM as the gateway, or emulate the BECM side of that UART (section 2b). The second option is what a "private IMA bus to the BMS" design needs.

---

## 1. BECM: battery model

### 1a. Topology (H/M)

- Block count: 7, byte @0x14631 (H).
- Cells per block: 12, byte @0x14647, giving **84 cells** (H for the constant, M for its meaning).
- Groups: 3, byte @0x14646 (H).
- Block-to-group map: bytes @0x14632 = 0,0,1,1,1,2,2 (H).
- Tap count: 7 block voltages, which implies 8 taps. They arrive as a 24-byte frame from the isolated measurement chip over SIO0 (section 2a).
- Raw block value = (byte << 4) + next byte, assembled through the index map at 0x80800d.
  - Assembled at 0x5844c.
  - Stored at 0x807b36 (up to 20 entries; the count is at 0x807fed).
  - Filtered into 0x8046da (0x1fd74–0x1fe36).
- Per-group maximum and minimum: 0x804760 and 0x80476e. Overall maximum 0x80475e, overall minimum 0x80476c. Function 0x20018.
- After filtering, the values appear to be **mV per cell**: they are compared directly against 1900 at 0x26f90 (M).

### 1b. Voltage limits (H for the tables, M for the units)

All tables are listed in `work_mcm/becm_J060_tables.txt`.

| Descriptor | Meaning | Range |
|---|---|---|
| 0x10334 | Upper cell limit (mV/cell) vs temperature × charge power | 1685–1900 mV, i.e. 141.5–159.6 V for 84 cells |
| 0x10478 | Second upper limit | 1674–2000 mV, i.e. up to 168 V |
| 0x10354 / 0x10368 | Lower cell limit vs temperature × discharge power | floor 1095 mV, i.e. 92 V |
| 0x1048c | Lower limit (alternate) | floor 1000 mV, i.e. 84 V |

- The upper-limit routine is at 0x24b70: map lookup, then a rate limiter, then a store to 0x80484c.
- Over-voltage counters and debounce are at 0x26f68–0x270d8.

### 1c. Temperature sensors (M)

- Thermistor ADC results come from AD0 (0x800090–0x8000a4). Several channels are read; the exact count was not fully traced.
- Temperatures are carried in 0.1 °C units, which matches the table axes.
- A further temperature arrives on SIO3 (section 2c) as byte×10−400.

### 1d. SOC and charge (M)

SOC is in 0.01 % units; the table axes run 0–9000.

The SOC-to-charge tables are 0x10104, 0x10110 and 0x101fc:

| SOC (%) | 0 | … | 90 |
|---|---|---|---|
| Charge | 0 | 1098, 2228, 2797, 3554, 3700, 4274 | 4548 |

- If the units are mAh, this gives about 5.0 Ah at 90 % and about 5.6 Ah nominal at 100 %. That is consistent with the 5.75 Ah pack (M).
- Candidate coulomb-counting and limit constants: 0x10bd8 = 1500, 0x10c02 = 70, 0x10c08 = 1900, 0x15106/0x15108 = 650/630.
- The current-scaling constant was not isolated (L).
- SOC is published in 0x231 bytes 2–3 (0x807a54) and copied into 0x307 bytes 2–3 (0x807a5e).

### 1e. Charge and discharge allowance (H)

The axes are temperature (0.1 °C) × SOC (0.01 %). The values are in W.

**Discharge allowance:** tables 0x102b0, 0x102c4 and 0x102d8.
- Peaks are 9500, 12000 and 13000 W, at 25–45 °C and SOC ≥ 40 %.
- The value is 0 at SOC ≤ 22 %, at ≤ −30 °C, and at 60 °C.

**Charge allowance:** tables 0x102ec, 0x10300 and 0x10314.
- Peaks are −8700, −10000 and −10700 W.
- It is reduced at 79 % SOC and is 0 at ≥ 80 %, at 55 °C and at ≤ −30 °C.

**Capability curves vs temperature:** 0x10460 (charge, down to −12578 W) and 0x1046c (discharge, up to 18190 W).

**Arbitration:** about 0x1dc14–0x1e8bc, with constants at 0x10b7a–0x10b8e. The result is clamped by the minimum of the cell-voltage-limit controllers, then latched into the CAN images.

The BECM also holds a copy of the DMCM regen map (descriptor 0x1044c).

### 1f. CAN frames built by the BECM (H for the layout, M for the semantics)

| ID | Builder | Content |
|---|---|---|
| 0x179 | 0x50e1c / 0x50ec0 | B0–1 = 0x807a52, the **charge (regen) allowance**, W, negative (from 0x804670, the minimum clamp of 0x804666; set at 0x1e89c). B2–3 = 0x807a50, the **discharge allowance**, W (from 0x80466c / 0x80465a). B4 flags. B5 = 0x807df2. B6 flags. B7 = counter and checksum. This frame also goes over serial to the DMCM. |
| 0x169 | 0x50cec | B0–1 = 0x807a4a (battery power, W). B2–3 = 0x807a4e (from 0x804672 / 0x804668). B4–5 = 0x807a4c (from 0x80466e / 0x80465c). These are likely voltage and current or limit companions (M). |
| 0x231 | 0x5102c | B0 flags. B2–3 = SOC (0.01 %), 0x807a54. B4–5 = 0x807a56. |
| 0x261 | 0x51190 | B0–1 = 0x807a58. B2–3 = 0x807a5a (±5000 clamp). |
| 0x307 | 0x512a4 | B0 = 0x807e0b, B1 = 0x807e0c (7-bit). B2–3 = 0x807a5e (SOC copy). |
| 0x166 | F-CAN | 4 bytes (not decoded). |
| 0x111 / 0x141 / 0x143 | — | Relayed DMCM frames (section 0). |

### 1g. J060 against J550: limits and SOC (28 Dec 2026)

Matched by instruction sequence, not by address. Calibration values that were compared are equal unless listed.

| J060 | J550 | What it is | Difference |
|---|---|---|---|
| 0x2E170 | 0x2D570 | SOC current zone | none |
| 0x2873C | 0x285E4 | coulomb counting | none |
| 0x2E4F4 | 0x2D8DC | SOC correction detect | none |
| 0x2799C | 0x27A8C | 0x261 torque limits | none (±10000, i.e. ±100 Nm) |
| 0x1DFA8 | 0x1D3C8 | final discharge limit | none found |
| 0x1E8F0 | 0x1E01C | final charge limit | see below |
| 0x1ED08 | 0x1E438 | high-SOC forced discharge check | see below |

- **`regen_block` delays** (they force 0x261 max to 0): torque request of zero or more, 3 counts in J060 (0x10BBC) and **25** in J550
  (0x10D6C); block over-voltage, 10 counts (0x10BBA) and **32** (0x10D6A). The count length is not confirmed (10 ms is likely).
- J550 reloads both delay timers on every reset path. J060 reloads them only when their own condition ends.
- **Charge limit when forced discharge is reset** (J060 0x1E9D4, J550 0x1E100): J060 clears the active flag but outputs the leftover ramp
  value as the charge limit. J550 clears the ramp and its counters and keeps the normal limit.
- When the ramp reaches zero, J060 outputs 0 W for that pass; J550 already returns to the normal limit.
- Equal: SOC start 74 %, end 70 %, end after a 10 % drop, delay 1800 counts of the 1 s task (30 minutes), power threshold −500 W, forced discharge 400 W.

---

## 2. BECM serial configuration (H for the registers; baud rates are M)

The M32176 SIO block registers are: CON +0, MOD +1 (8E1 = 0x26), RCNT +6, BAUR +7. The absolute baud rate depends on the BCLK prescaler, which was not resolved.

### 2a. SIO0, to the isolated HV measurement chip (0102N2T)

- Base 0x800110, TCNT 2, MOD 0x26 (8 data bits, even parity, 1 stop), BAUR 24. Init at 0x3eb10 and 0x472b4.
- RX is by DMA (channel register 0x800450) from 0x800115 into 0x8041c0, 25 bytes.
- The frame is double-buffered to 0x804124: 24 data bytes, with the checksum at 0x80413c.
- 0x4ce60 copies it into 0x808024.
- Content: 7 block voltages as 12-bit (byte<<4 | byte) pairs, plus status (H/M).

### 2b. SIO2, the BECM↔DMCM link

**BECM side:**
- 0x800130, MOD 0x26, BAUR 1. Init at 0x3eb58.
- TX by DMA (0x800438) from 0x804078. RX by DMA (0x800418) from 0x800135.
- Frame builder at 0x4958c: `[0x80|seq][len=60 or 5][1][payload…][chk]`.

**DMCM side:**
- UARTC1 at 0xFFFFFA10.
  - CTL0 = 0x9E (enabled, LSB first, even parity, 8 bits, 1 stop).
  - CTL1 = 0x10, CTL2 = 0x33 (k=51), OPT0 = 0x14. Init at 0x38b9c.
- TX by DMA from gp+172: a 5-byte frame `[0x80|seq][5][0][mode=gp+32635][chk]`, built at 0x29616.
- RX by DMA from 0xFFFFFA16 into a 148-byte ring at gp+24 (set up at 0x29764).
- The DMCM accepts a header ≥ 0x80, a length of 60 or 5, and a valid 7-bit checksum.

**Format:**
- Honda serial framing: the first byte has the MSB set, and the following bytes are 7-bit.
- Checksum = (0x100 − Σbytes) & 0x7F.
- The 60-byte frame carries the tunnelled CAN payloads at the 0x665ac offsets. The DMCM frames carry 0x111, 0x141, 0x19C and 0x143.

**Baud:**
- The DMCM CAN timing (BRP=3, BTR=0x230a, 16 TQ, 500 kbps) implies fCAN = 32 MHz.
- If UARTC1 uses fXX = 32 MHz with CKS=0: 32 MHz/(2×51) ≈ **313.7 kbps** (M).
- If fXX = 64 MHz: ≈ 627 kbps (L).

### 2c. The other BECM SIO channels

**SIO1:**
- 0x800120, MOD 0x2E, BAUR 19.
- CPU-driven (TX 0x800123, RX 0x800125). The handler at 0x46f00 toggles a MOD bit at runtime.
- Purpose unknown; possibly a diagnostic K-line (L).

**SIO3:**
- 0x800140, MOD 0x26, BAUR 119.
- 12-byte DMA frames: RX 0x8042c6, TX 0x8042a9.
- Decoded at 0x41420: temperature = b×10−400 (0.1 °C), value×20, and flag bits.
- Likely the battery fan or the DC-DC/junction-board unit (L).

**CAN:** both BECM CAN modules use CONF 0x9bc0 (16 TQ).

---

## 3. DMCM

### 3a. DC-bus voltage (H)

The voltage comes from the HV-side measurement stream on UARTC0 (3c), not from an on-chip ADC.

- raw = 11-bit value (b1<<3)+(b2>>4).
- V_Q8 (gp+5352) = raw × K >> 16 + offset. The multiply-and-shift helper is at 0x704ec.
  - K @0x1ba30 = 0x410000, i.e. 65.0.
  - Offset @0x1ba3c = 2560, i.e. 10 V.
  - So **V = raw × 0.254 + 10**, with full scale about 530 V.
- 1/V is stored at gp+5348: 0x40000000/(V_Q8/4) when V > 10 V (@0x1ba38).
- gp+4920 holds V in 0.05 V units. In 0x111, bytes 2–3 = gp+4920 × 5, giving 0.01 V.

**Thresholds:**
- 0x5e104 path:
  - V > **73.8 V** (@0x1b718 = 18893 Q8): normal.
  - Between **50 V** (@0x1b71c = 12800) and 73.8 V: linear derate.
  - ≤ 50 V: output forced to 0 (H).
- 55 V (@0x1b8c4 = 14080) is used at 0x5be3a (M: a precharge or enable condition).
- No explicit high over-voltage trip constant was found in the DMCM.
  - High voltage is handled implicitly: the power-table voltage axes saturate at 134.4 V, and the field-weakening axis runs to 170 V (0x188ae: 0, 50, 84, 111.7, 134.4, 170 V).
  - The over-voltage protection appears to live in the BECM (cell limits) and in the MDM hardware (M).

### 3b. Phase current and over-current (L, not completed)

- Candidate current-sensor ADC channels are at 0xFFFFF222–236 and 0xFFFFF262–276. Their scaling was not traced.
- The torque command clamps are ±100 Nm: 0x1a3e0 = 10000 and 0x1a3e2 = −10000, in 0.01 Nm (H, J540).
- Overspeed: gp+5048 (rpm Q8) is compared with 6800 rpm (trip) and 6700 rpm (release) at 0x5bf48/0x5bf5c (H).

### 3c. Assist and regen power tables (H)

The tables are 2-D maps with the descriptor signature `10 02 06 66 …` followed by 3 pointers. The X axis is rpm (90–6300), the Y axis is DC volts (0.05 V units), and the values are in W.

| | J040 | J540 |
|---|---|---|
| Assist descriptor | 0x18ae8 | 0x1a1a8 |
| Assist table | 0x18924 | 0x19f58 |
| Assist V axis | 0x1890c: 84, 95, 111.7, 134.4 V (134.4 repeated) | 0x189b0: 84, 95, **105**, 111.7, 134.4 V (134.4 repeated) |
| Regen descriptor | 0x18afc (table 0x189e4, V axis 0x18918) | 0x1a1bc (table 0x1a018), identical to J040 |
| Q12 gain maps | 0x18cec / 0x18d00 | 0x1a3b8 / 0x1a3cc |

- Peaks are 8313 W at 84 V and 10000 W at ≥ 95 V. Regen reaches −14000 W at ≥ 134.4 V.
- **J540 vs J040:**
  - J540 inserts a 105 V row: 942, 4953, 9013, 10000×3, 9434, 8765, …
  - The other rows are equal; only the axis index shifts. The effect is more assist in the mid-voltage sag region.
  - J540 also adds the ±100 Nm clamp constants.
  - The regen table is unchanged.

### 3d. Temperature derates and resolver (M/L)

- Frames 0xE6 and 0xF8 on UARTC0 carry a 10-bit temperature, (b3<<1 + b4>>6)×10 − 500 in 0.1 °C. It is stored at gp+5342 and gp+5344 (probably the inverter heatsink or motor) (H for the decode).
- The derate tables use the Q12 gain maps listed above (M).
- Resolver: not identified (L).

### 3e. DMCM UARTC0, the HV-side measurement stream (H)

- 0xFFFFFA00: CTL0 0x9E (8E1), CTL1 3, CTL2 0xC0 (k=192), OPT0 0x14. Init at 0x316c2 and 0x44b52.
- About **10.4 kbps** if fXX = 32 MHz (M).
- RX only, by DMA channel 2 (0xFFFFF340–34E) from 0xFFFFFA06 into a 2×6-byte double buffer at gp+8/gp+14.
  - Handled at 0x2a71c and copied by 0x4cdbc.
- Frame: header ≥ 0x80, then 4 data bytes (7-bit), then the checksum.
- The decoder at 0x56d1c switches on the type byte: 0x80, 0x87, 0x99, 0x9E, 0xAA, 0xCB, 0xCC, 0xE6, 0xF8, 0xFF.
- Every frame carries the 11-bit DC-link voltage and 2 status bits (b2 bits 1 and 0, stored at gp+5328 and gp+5326; likely fault flags).

### 3f. UARTC2 (0xFFFFFA20)

- CTL0 0x9F (2 stop bits), CTL2 0x80.
- It is a memory-read monitor/diagnostic protocol (handler at 0x31de0). It is not relevant to power.

---

## 4. DC-DC SCIMD/SCIDM (not positively identified; L)

All three DMCM UARTs are accounted for (the HV measurement stream, the BECM link and the monitor port), so the DMCM does **not** appear to run SCIMD/SCIDM directly.

- On the current evidence, the DC-DC link is either part of UARTC0's stream or handled by the BECM's SIO3: 12-byte frames, MOD 0x26 (8E1), BAUR 119, carrying a temperature (b×10−400) and status bits. In the ZE2 the DC-DC sits in the IPU next to the BECM.
- Treat both as hypotheses until a wire capture confirms them.
- If it is a Honda framing like the others: MSB-set header, 7-bit data, and a (0x100−Σ)&0x7F checksum, 8E1.

---

## 5. Levers for more power or a lithium pack

There is no equivalent of the classic "current hack" (MCM current-sense spoof) inside the calibration. The power limits come from **three stacked caps**, and all three must be moved.

1. **The DMCM V × rpm power map** (W):
   - With a higher-voltage pack, rows at ≥ 111.7 V already give 10 kW assist and −14 kW regen.
   - So simply keeping the bus above about 112 V under load gets the full table.
   - Raising the values requires editing the table at 0x19f58 or 0x1a018 (J540), the ±100 Nm clamps at 0x1a3e0/0x1a3e2, and the gain maps.
   - A ROM checksum has not been located; check it before flashing.
2. **The BECM allowance in 0x179:**
   - Assist and regen are clamped to the BECM discharge and charge allowances: 9.5–13 kW discharge and 8.7–10.7 kW charge, from the temperature × SOC tables 0x102b0–0x10314.
   - These are also cut by the cell-voltage controllers.
   - A replacement board on the tunnel can simply publish larger allowances in 0x179 B0–3 (and plausible values in 0x169).
3. **BECM cell-voltage limits**, which assume 84 NiMH cells in 7 blocks × 12:
   - Upper limit 1.685–2.0 V/cell, i.e. 141.5–168 V. Lower floor 1.095 V/cell (92 V), or 1.0 V (84 V).
   - A 34S Li-ion pack (about 102–143 V across 3.0–4.2 V) sits largely *inside* that window. However:
     - the per-block mV checks are meaningless for the lithium cells;
     - SOC tables 0x10104 and 0x10110 assume a NiMH curve and 5.6 Ah.
   - So the stock BECM cannot manage a lithium pack. It would need the tap inputs spoofed (SIO0 frame emulation) or a full replacement.

**Recommended path (M):** keep the stock DMCM. Replace or emulate the BECM by speaking its SIO2 tunnel protocol to the DMCM, and re-emit the CAN frames the BECM builds (0x169, 0x179, 0x231, 0x261, 0x307, 0x166) plus the relayed DMCM frames. This gives full control of the allowance caps without touching the DMCM ROM. Cap the pack at about 134 V under load so the DMCM map stays at the 134.4 V row, and above 73.8 V so the DMCM never derates.

**Open items:**
- DMCM phase-current scaling and over-current trip.
- Exact UART baud rates (needs a clock check or scope).
- Byte-level semantics of the 60-byte tunnel frame beyond the CAN payload offsets.
- J550/J630 vs J060 table differences (disassemblies exist but were not compared).
- ROM checksum locations.

---

## Scripts (scripts/mcm)

- `dump.py`: word or byte dumper. Usage: `FILE ADDR LEN [fmt] [base]`; fmt is h/H/i/I/x, with a `b` prefix for big-endian.
- `v850dis.py`: V850E disassembler with movhi/movea constant tracking and `@ea`/`=const` annotations. Usage: `FILE START END [--base] [--gp]`.
- `v850_desc.py`: finds the DMCM 2-D map descriptors (signature `10 02 06 66`) and dumps their axes and tables.
- `v850cmp.py`: linear sweep that reports compares between gp variables and calibration constants. Output in `work_mcm/j540_cmps.txt`.
- `ctx.py`: prints context around an address in a .dis file.
- `m32rdis.py`: M32R disassembler (16/32-bit, parallel slots, ld24/seth/or3 tracking, memory annotations).
- `becm_tables.py`: parses BECM 1-D and 2-D table descriptors. Output in `work_mcm/becm_J060_tables.txt`.

Generated disassemblies are in local disassembly output (not committed).
