# Peter Perkins (retepsnikrep) IMA work: findings for the ZE2 MCM replacement project

Written 9 Dec 2026. Scripts are in `scripts/forum/`; the forum PDFs and IMACC source are not committed.

## Sources and citation keys

| Key | File |
|---|---|
| **F1…F10, F17** | CR-Z forum thread "IMA Manual Control (IMAC&C)", pages 1–10 and 17. Text is in `/tmp/in2/forum/(1) IMA Manual Control… Page N….txt` and `/tmp/in2/pdf/1661df6e-…Page_17….txt`. Cites are given as `F7 #236 l.562`: page, post number, line in that page's .txt. On pages 2–10 the top of each PDF overlays post #1 on other posts, so some posts there are garbled. The words quoted below come from readable lines. |
| **F17img** | Page-17 PDF, rendered PDF pages 5–10. These are OBDIIC&C screen descriptions, held as images only. |
| **CK1/CK2/CK3** | Insight forum "Checksum calculation help…", pages 1–3 (`/tmp/in2/pdf/34e2c19f…`, `d4fb0c90…`, `3cabf30b…`). |
| **CRIB** | `/tmp/in2/pdf/43351679-OBDIIC_C_V03E34…txt` |
| **SRC** | `/tmp/in2/imacc/CRZ IMAC&C V1 BUTTONS 64MHZ 250626A.pbp`. Line numbers are the file's own, so `/tmp/in2/work_forum/imacc.pbp` is the same file with the CRs removed. |
| **HCH2** | `/tmp/in2/hch2/HCH2 IMA CANBUS DATA/*.csv` (2017) |
| **XL** | `/tmp/in2/ba087e56-IMACAN_ALL_IDS_190221.xlsx`, a CR-Z NiMH capture from 2021, exported to `/tmp/in2/work_forum/crz_allids.csv` |
| **OURS** | `analysis/drive-logs-2026-12-01/id_map.md`, `ima_can.dbc` and `analysis/pcm-firmware/pcm-fuelling-and-mitm.md` |

### Byte-numbering trap

- Peter numbers bytes **D0–D7** in his code and posts. His CANdo logs label them **D1–D8** (F1 #2 "I number from 0-7").
- OURS numbers them **D1–D8**, 1-indexed.
- Below, **bN = 0-indexed** and **DN = OURS 1-indexed**. So Peter's "D1,D2" of 0x115 are b1,b2, which is OURS D2D3.

### Naming trap

- In Peter's CR-Z posts, **"ECM" = the front engine ECU** (OURS "PCM").
- His **"PCM" = the rear IMA box** (MCM/BCM, OURS "IMA_B"): "ECM is the ECU at the front. PCM is the IMA in the back" (F1 #2).
- From 2021 onward he mostly says ECM and MCM.

---

## 1. IMACC: what the firmware actually does

### 1.1 Hardware and where it sits

- **Board** (SRC l.1–86):
  - One PIC18F26K80 on its internal oscillator, 16 MHz with the ×4 PLL giving 64 MHz.
  - Three MCP2515 boards (8 MHz crystals) on SPI at 8 MHz (l.135–165).
  - The later "hacked V1" board uses 2 × MCP2515 for IMA-CAN and the PIC's own ECAN for F-CAN (F17 #589 l.262, #591 l.343–347).
  - About 3.8 kB of code (HEX has 3,878 data bytes).
- **CAN0 = "IMACAN [ECM]"**, the front/PCM side. **CAN1 = "IMACAN [MCM]"**, the rear/IPU side. **CAN2 = F-CAN, listen only** (l.25–67).
- **Bit rate.** All three run at 500 kbit/s: CNF1=0x00, CNF2=0x90, CNF3=0x02, which is 8 TQ of 250 ns with the sample point at 62.5 % (l.1009–1031). Peter's CANdo used a 70 % sample point (F1 #11).
- **Physical insertion** (F1 #25 l.815–831, F7 #226 l.336–337, F6 #209 l.624–628):
  - The IMA-CAN H/L pair is **cut in the IPU harness near the battery**, not at the PCM.
  - The F-CAN H/L, +12 V and GND are tapped.
  - All eight wires go over one RJ45/Cat5 lead. An RJ45 pass-through plug restores OEM wiring.
- **So it is a true bus split at the rear.** The front segment holds the ECM (and, on a ZE2, the separate CVT node). The rear segment holds only the IPU (MCM+BCM).
- **Cars:**
  - Developed on a NiMH CR-Z 6MT (2021) and run on a Lithium CR-Z (2022–23).
  - **"Now working in my new Gen 2 Honda Insight. It's running same code as CR-Z"** (F9 #305 l.618–619). The G2 Insight is CVT-only, so it has been run on a CVT car. That CVT point is my inference, not Peter's statement.
  - "The Gen 2 Insight IMA is identical to the ZF1 CR-Z" (F8 #277 l.686).
  - HCH2 and early Fit hybrid "might also work" but were untested, and he offered a free kit to a tester (F7 #242 l.685–689).
  - On the HCH2 the MCM sits inside the MPI box and the BCM is separate. On the NiMH CR-Z the MCM is in the BCM box and the MPI is a "dumb non CAN unit" that streams temperature serially to the BCM/MCM (F9 #292 l.417–430, #294 l.450–452).

### 1.2 Data path

**Both directions are store-and-forward, and nothing is blocked:**

- **CAN0 → CAN1** (front → rear): every frame is read into a 10-frame ring (`CAN0RXBUF[130]`, 13 bytes per frame, l.305) and rewritten to whichever CAN1 TX buffer is free (l.495–604).
- **CAN1 → CAN0** (rear → front): the same, completely unmodified (l.611–688).
- **Only standard ID 0x115 is touched** (l.527 `if Sid = $115 then`).
- **No overflow or priority handling.** RXB0 accepts everything and rolls over into RXB1 (l.1060). The TX buffer is chosen from a status byte read once per loop, and the TX priority bits aren't set, so frame order can change under load. If a ring overruns, its read and write pointers become equal and ten frames are silently dropped.
- **Latency.** One frame time (~250 µs at 8 bytes) plus SPI. The later firmware polls the INT pin and quotes a "<3us" average loop time (F17 #599 l.521–525).
- **F-CAN filters** (l.1174–1345):
  - RXF0 = 0x206, an OBDIIC&C control frame. Parsing is commented out (l.714–718).
  - RXF1 = 29-bit 0x18DAF104 (MCM diagnostic responses).
  - RXF2 = **0x164 speed, b5b6 = km/h × 0.01** (l.746–751). It is read but not used: the `Speed > 500` interlock is commented out (l.541).
  - RXF3 = **0x13A throttle (b1)**.
  - RXF4 = **0x313, "Vehicle Type present = Lithium / Not present = Nimh"** (l.1325).
- **Code comments on other F-CAN IDs** (l.1460–1474):
  - 0x164 b5b6 speed.
  - **0x17C b2b3 rpm, plus gas and brake pedal**.
  - **0x13A b1 throttle**.

### 1.3 How 0x115 is decoded and rewritten

Decode (SRC l.529–539):
```
PwrLevel.highbyte = b1 & %00001111 ; PwrLevel.lowbyte = b2      '12-bit level
PwrFlags = (b1 & %11110000) >> 4                                '0000=assist 1111=regen
```

Rewrite, done only while a button is pressed (`CheckByte`, l.877–991):
```
b0 = $40          '(l.890)  force mode = 0x40 "drive"
b3 = $00 ; b4 = $00
b5 = $41          '(l.900)  force flags (bit0 = engine running in OURS)
b6 = $10          '(l.901)
Assist: b1 = AssistLevel.hi ; b2 = AssistLevel.lo             (l.919-920)
Regen:  b1 = RegenLevel.hi | %11110000 ; b2 = RegenLevel.lo   (l.936-937)
```

- **Targets.** Max Assist sets `AssistTarget = 4095` (0x0FFF). Max Regen sets `RegenTarget = 0`, which gives 0xF000 (l.826, l.848).
- **Ramp.** ±`LevelIncrement = 100` per 0x115 frame, so 0→4095 takes about 0.41 s at 10 ms per frame (l.371, l.905–934). On first engagement the ramp starts from the car's current level if it is already assisting or regenerating, otherwise from zero (l.817–843).
- **With no button pressed, or both pressed, the frame passes through untouched**, keeping the original checksum (l.801–812, l.856–869). There is no ramp back to OEM, which explains the known "jolt" (F7 #234 l.500–505).
- **Buttons.** RA0 = MaxAssist and RA1 = MaxRegen, active high in this "BUTTONS" build (l.179–180, l.801–848). The earlier slider builds used a 0–5 V input: 2.6–4.5 V assist, 0.5–2.5 V regen, out of range disables, and it must sit at centre at key-on (F7 #222 l.260, #224 l.286–295).
- **Dead code.** The "OEM +30 % assist" branch (`BoostValue con 30`, l.392, l.939–955) sits inside `CheckByte`. `CheckByte` is only called with `Assist_Flag` or `Regen_Flag` set, so that branch can never run in this build. The +30 % behaviour described in F10 #355–357 (l.587–638) lives in a different "PL" build that isn't in the bundle.

**Checksum and counter** (l.960–991):
- The 2-bit counter in b7 bits 5:4 is kept from the incoming frame.
- The check nibble is recomputed as `~(Σ nibbles of b0..b6 + (counter−2)) & 0xF`.
- **This is exactly the Honda checksum** `(8 − Σnibbles(ID) − Σnibbles(data excl. check nibble)) & 0xF`, because 0x115's ID nibbles sum to 7. See §4.

### 1.4 What the rewrite means against OURS

- **b1b2 is a signed 16-bit torque request, × 0.02 Nm** (OURS D2D3). Peter's "flag nibble 0000 / 1111" is just the sign extension.
- **His 0x0FFF "100 % assist" is +81.9 Nm and 0xF000 "100 % regen" is −81.92 Nm.**
- **HCH2 OEM frames go well beyond 12 bits.** Mode 0x21 cranks at **0x141E = +103.0 Nm**, and drive regen reaches **−5688 raw = −113.8 Nm**. That's 14 frames > 4095 and 78 frames < −4096 (HCH2 `111&115Filtered*`, script `hch2_115.py`).
- **CR-Z/ZE2 0x261 advertises ±5000 raw = ±100 Nm.** IMACC therefore caps manual control about 18 % below the motor's advertised range.
- **Misclassification bug.** An OEM value above 4095 has a non-zero high nibble, so IMACC would treat it as regen. It's harmless in practice, but don't copy the 12-bit model.
- **Forcing b0 = 0x40 and b5 = 0x41 overrides the PCM's own state.** That includes auto-stop (0x23), engine-on-stationary (0x22) and engine-running = 0. This is why Peter says the button can "launch the car through the garage wall… sat in gear not running but with the ignition on" (F1 #18 l.633–638), and why there are no brake lights under manual regen (l.650).
- **IMACC never touches 0x141, 0x231 (SOC), 0x169 or 0x179.** SOC limits are bypassed only because the PCM's SOC-based cut-back is overridden (F2 #39). The BCM still enforces hard cell limits: "BCM protection will still kick in" (F1 #14 l.538), and forced assist to 0 bars or regen to 8 bars ends "a short time later" (F4 #102).

### 1.5 Remote-control protocol on F-CAN (Aug 2026 firmware, F17 #594 l.379–421; CRIB)

- **0x210 from OBDIIC&C (or your own node) to IMAC&C.** 500 k, 11-bit, DLC1, 100 ms period. No checksum, no counter. Times out after about 250 ms. D0 values:

  | D0 | Meaning |
  |---|---|
  | 0–19 | Invalid |
  | 20–120 | Regen % = 120 − D0 |
  | 121–134 | Neutral (OEM) |
  | 135–235 | Assist % = D0 − 135 |
  | 236–255 | Invalid |

- **0x211 from IMAC&C.** A status byte, a control byte and a piezo request. The MBAR/MBRA flags are M = manual enabled, B = +30 % boost enabled, A/R = local button (F17img p.5; CRIB "Common MBRA flags").

### 1.6 Problems Peter reported

- **Start-up.** About 1 in 10 key-ons gave a synchronisation glitch, because the ECM and MCM boot at different speeds and there are about 140 ms of un-ACKed and error frames (F1 #27 l.906–908; CK1 #24). He fixed it (F2 #49 l.778).
- **The PCM integrates unmet requests.** When the ECM asks for regen and the MITM gives assist, "it ramps up the regen request… when you finally release… a sudden big kick of regen" (F2 #49 l.782–786). **Bumpless transfer is needed.**
- **IMA errors.** Some experimental firmware gave intermittent IMA errors on the move (F2 #52 l.861). Otherwise there were 1500+ heavy-use miles without errors (F5 #159 l.408).
- **Hardware failure.** The F-CAN MCP2515 shorted the 5 V rail and killed the TO-92 78L05: about 80 mA at 13.5 V is 0.68 W (F5 #163 l.474–499, #166 l.565, #167 l.574).
- **The dash gauge shows only what the car commanded** (F2 #39 l.480–488, F7 #234 l.507–513). OURS confirms the gauge frame 0x1CF comes from the PCM.

---

## 2. Peter's (and others') results on G2-era cars

**Important gap.** Peter's pack-chemistry, cell-count, current-hack and "85 V" work lives in his other CR-Z lithium and battery threads, which aren't in the bundle. These pages only mention it:
- "With the max assist I also need to bring in the WOT 85V voltage hack" (F1 #14 l.549).
- "Insight G1 & HCH1 Civic Current hack user manual" (CK1 signature).
- A user asking whether IMAC&C works "with the variable current hack and the ipu fooler": "Yes. It just modifies the IMA CAN control packet it doesn't care or know about any other stuff" (F7 #238–239 l.611, l.635–637).

### 2.1 Power and current figures in the supplied pages

| Car | Figure | Source |
|---|---|---|
| CR-Z NiMH, manual max regen > 2000 rpm | **≈100 A at ≈130 V, ≈13 kW** | F1 #18 l.648 |
| CR-Z, static generator with max regen | "up to 15 kVA" | F2 #36 l.374 |
| CR-Z, sport mode | "the 20kw assist on tap" | F2 #49 l.796 |
| IMA-modified cars in general | "even at 30kw+", with no motor or battery failures known | F1 #1 l.72 |
| FARMERGILES CR-Z NiMH (2010 6MT, 27 % battery health) with IMAC&C, max assist | **124 A peak, then ~109 A sustained**. More than 100 A even with an empty SOC gauge | F7 #236 l.562–574 |
| Same car, max regen | **95 A**, against a normal ≤ 50 A | F7 #236 l.578 |
| Same car with an HTS-edited ECM ROM ("version E"), no IMAC&C | 121 A assist at 1/3 throttle, −85 A regen, also at light brake pressure | F9 #287 l.342–346 |
| HCH2 OEM MCM regen | Below what HTS gives the CR-Z | Sondair, F9 #288 l.363 |
| OEM Lithium CR-Z cells | "will likely stand 100A or so regen". Manual control "doesn't allow/enable higher currents, just longer duration" | F5 #161 l.453–456 |

**Peter's point on current (F5 #161 l.453–454):** the MITM only changes the request and its duration. Peak current is limited by the MCM and BCM, not by the request. FARMERGILES's higher currents came while the PCM's own request was low or zero (light throttle, no gauge bars), so the MITM was supplying a request the PCM would not have made.

### 2.2 SOC and battery behaviour

- **CR-Z NiMH PCM cut-backs.** "At <40% SOC assist normally falls away and stops entirely at 30%. >75% SOC regen falls away and stops at 79%" (F2 #39 l.493–494). This matches OURS's firmware bands (≥ 80 / < 75 and ≥ 30 / < 25).
- **Lithium CR-Z** (F4 #122 l.441–462):
  - The SOC display runs from 20 to 80 %, and the car targets about 60 %.
  - Forced charge or discharge continues about 30 s past the 80 % or 20 % reading until the BMS cuts it. So the true usable range is about 10–90 % against 20–80 % indicated.
  - After forcing past the end stop, the reading stays at 80 % until the hidden extra is used up.
- **OEM Li pack capacity.** "Pathetic in it's stamina/duration" (F4 #104) and "really pathetic in terms of capacity" (F5 #159 l.415). Going fully from full to empty adds "another 40%". The best use of manual control is to **prevent forced charging** while the pack is empty (F5 #159 l.418–421).
- **Results.** A Lithium CR-Z with manual control did 58.7 mpg (UK) over 2400 miles (F5 #161 l.448). A NiMH CR-Z did 65 mpg on a 75-mile trip (F2 #49 l.789).
- **Pure EV on the IMA cars** "is hideously inefficient". The engine pumping losses take about 25 %, and "10kw… 30mph for very short periods" (F3 #72 l.489–502).
- **Temperatures.** No IPU fan activity even under abuse (F7 #236 l.583). There is an MPI over-temperature DTC, **P0A3C** (F9 #293 l.439–440). The CR-Z has no DTC for MCM over-temperature (F9 #289 l.373).
- **High-rpm cut-off** (about 6200 rpm; F5 #152, F8 #270 l.587–595 Sondair, Peter agreeing in #271 l.610):
  - The MCM PWM reaches 100 % "flat out" from about 4500 rpm, so back-EMF makes the system voltage-limited.
  - "You Indeed do need higher voltage to push the power higher up the rpm curve."
  - This is the reason for Peter's voltage hacks.

### 2.3 Sondair's HCH2 work (the most relevant to EV cruise)

- **His own PC MITM.** Three CANUSBs: one bridging ECM↔MCM, one on the OBD bus (F9 #297 l.506–510).
- **EV to 40 mph** (F9 #297 l.512–517):
  - "When the conditions are right (engine and pack temperature, SOC etc.), the MITM tool keeps pushing electric power in the IMA motor when I activate the car's cruise-control."
  - **"The ECM now thinks it's running down a hill and applies fuelcut and valves-close automatically."**
  - He reads the ECM's torque request on the OBD CAN to infer the cruise set-point and scales IMA power to match.
  - Range is 1–2 km.
  - This is the **same mechanism as the ZE2 EV cruise in OURS** (entry from decel fuel cut plus cylinder idle). It shows that **injecting motor torque beyond the PCM request keeps the PCM in fuel-cut/valve-close**.
- **0x169 b0b1 = pack power** (F8 #265 l.506–518). The ECM regulates it to about 0 W during idle and cruise ("steady-state background regen"). **Adding an offset makes the ECM settle at a steady consume (+) or regen (−) of that many watts.**
- **0x231 b2b3 = "soc for ECM use"** and **0x307 b2b3 = "soc for dashboard use"**, both % × 100 (F8 #266 l.528–539).
  - On the HCH2, forcing SOC to 80 % makes the ECM give automatic extra assist at low throttle, and regen falls to 0 as SOC goes from 77 to 80 %.
  - So he only applies the 80 % override when throttle > 1 %.
- **Throttle = 0x13A b1, 0–255** (l.541–543). This matches IMACC (SRC l.1472) and OURS 0x13A D2.
- **HCH2 brake pressure = 0x183 b2b3** (F8 #256 l.373). The value is about 0–100 released, 200–1000 mild, ~2000 holding, 5000 strong and 10000 stomping (#261 l.426–428).
- **His boost law** (F8 #262 l.438–480):
  - Boost applies only when the OEM request is > 8000 "points", speed > 20 km/h, throttle > 65 %, pack temperature > 10 °C and pack voltage > 135.5 V (132 cells).
  - It adds at most 5000 points, up to about 18000.
  - **His "points" scale is not stated and does not match 0x115 raw** (HCH2 raw peaks at 5150), so treat these numbers as relative only.
- **His suspicion:** the HCH2 MCM firmware limits max regen even when SOC is low (F9 #295 l.469).

### 2.4 CR-Z / G2 F-CAN pedal signals (FARMERGILES, F8 #249/#267 l.263–266, 552–557)

- **Brake pressure is 0x1AA "bytes 6&7"**: 00 69 released, up to 01 FF hard, with byte 6 reaching 02 at maximum. This matches OURS 0x1AA D6D7: 103 released, up to 523. So FARMERGILES counts bytes from 1.
- **Accelerator is 0x136 "bytes 4&5"**: 11 00 released, D0 C4 at WOT. OURS has 0x136 D4 throttle-like and D5 non-zero only with gas pressed. That agrees if his numbering is 1-indexed.

---

## 3. OBDIIC&C V03E34 (CRIB) and F17img: what's relevant

The OBDIIC&C is an F-CAN HDS and display "slave" to the IMAC&C. Diagnostics use 29-bit 18DAxxF1 addressing:

| Address | Module |
|---|---|
| 0x10 or 0x11 | ECM. Discovered at run time: "E10/E11" |
| 0x03 | BCM |
| 0x04 | MCM |

Useful items for us:

- **IMA SOC SET (page 8).** Sets the BCM SOC to HIGH, MEDIUM or LOW through the **Insight G2 $69 SecurityAccess** (the HDS "SOC setting" function). It is a diagnostic routine, not CAN forcing. The seed and key aren't given.
- **IMA LIMITS (page 10).** Reads **continuous and momentary assist and regen limits** ("CONT A/R", "MOM A/R") plus fan rpm from BCM data. These are the limits behind 0x141/0x179.
- **BCM Group 1 (page 16):**
  - Motor rpm, BCM speed, ECT and BCM supply.
  - Target DC/DC voltage.
  - HV insulation resistance in kΩ.
  - Three battery-temperature sensor voltages.
  - Signed battery-current sensor.
  - Inverter voltage and signed inverter current.
- **Group 2 (page 17).** DID **$2011** gives the 7 module voltages (the NiMH tap groups). DID **$1181** is 6 raw bytes, deliberately not decoded.
- **IMA fan control (page 11).** OFF/LOW/MED/HIGH by diagnostic command. Peter warns the car may raise an IMA fault if it later commands a different level (F3 #83 l.714–716).
- **Rotor-position recalibration (page 18)**, for after an MCM/motor swap:
  - **PCM 0x11:** `10 03`, `3E 80`, `31 01 02 07`, `10 03`, then poll `22 26 67` until done.
  - **MCM 0x04:** `22 21 11` to verify.
  - The slider is forced neutral during calibration.
- **Clearing DTCs.** Functional "A4 10" IMA clear (page 9), Honda physical clear (page 15), and generic Mode 04 (page 3).
- **There is no forced-SOC-over-CAN feature in the OBDIIC&C.** CAN-level SOC override (0x231) is Sondair's HCH2 technique, not something Peter ships.

---

## 4. Checksum thread: algorithm and match with ours

- **eprom's per-counter rules** (CK1 #2–#6, #28; CK2 #31, #48, #49, #52, #54):
  - 0x115: sum the nibbles of b0..b7, excluding the check nibble but including the counter nibble, then subtract 2 / 1 / 0 / +1 for counter 0 / 1 / 2 / 3, and invert.
  - He gives "add each half byte, reverse, add k" variants for 0x17D, 0x24F (IMA-CAN), 0x166 and 0x1E2 (F-CAN), and 0x501 (Li BMS).
- **All of them reduce to the single Honda nibble checksum**: `check = (8 − Σnibbles(CAN ID) − Σnibbles(payload with the check nibble zeroed)) & 0xF`, stored in the low nibble of the last byte. The rule-per-counter appearance comes from the counter sitting in the high nibble.
- **Verified with `hch2.py honda_ck`:**
  - 33 of 35 forum example frames pass. The 2 "failures" are eprom's own transcription in CK2 #39, which dropped the "6" of "06 DB…". With 06 both pass.
  - Peter's deliberately invalid "HELLOIMA" test frame fails, as expected.
  - **All 23,161 frames, 11 IDs, in XL pass.**
  - **All 61,133 frames, 24 IDs, in HCH2 pass.**
- **This is identical to OURS's "Honda nibble checksum".**
- **Counter.** 2-bit, in bits 5:4 of the last byte, incrementing by 1 per frame per ID. In HCH2, 60,368 steps of +1; the remaining steps are logger gaps. Bits 7:6 are always 0 on IMA-CAN.
- **Exception, lithium-BMS F-CAN 0x501** (500 ms, CR-Z Li; CK2 #33–#41, #53–#54, CK3 #55):
  - **Bit 6 of the last byte is a mux/page bit.** Two payloads alternate: `06 DB B8 3E 8F FF 0B` and `00 00 00 00 00 FF F0`.
  - The 2-bit counter runs across both pages.
  - The checksum is still the same formula, including bit 6 in the high nibble.
  - The second page changes (`00 20 …`, `04 F4 8E 61 …`) during **cell balancing**, so 0x501 is the Li BMS balancing/status frame.
  - That fits F-CAN 0x313 as the "lithium present" frame (SRC l.1325).
- **Why there are "4 checksum variants".** It's not anti-tamper (eprom's guess, and the AI text in F10 #330): it is just the counter feeding the sum. **Replay or modify needs only the counter kept and the nibble recomputed**, which is what IMACC does.

---

## 5. Cross-check against OURS (ZE2)

**Transmitters.** The HCH2 unplug captures split the senders cleanly. "IMCAN FRONT" = front segment only; "IMCAN REAR" = rear only; "MCM unplugged" and "BCM unplugged" as named.

| HCH2 sender | IDs |
|---|---|
| Front: PCM and CVT | 0x115 0x12F 0x13D 0x147 0x14B 0x14D 0x173 0x17D 0x229 0x24F 0x2AA 0x328 0x383 0x41B |
| **MCM** | **0x111 0x141 0x19C** |
| **BCM** | **0x169 0x179 0x231 0x261 0x307**. Still present with the MCM unplugged |
| A/C compressor driver (HCH2 only) | 0x2D5, 0x2FC. Absent in "Air con drv unplugged" |

- With the **BCM unplugged, the MCM IDs disappear too**, so on the HCH2 the MCM depends on the BCM.
- **The CR-Z (XL and F1 #2) has only 11 IDs.** Its combined PCM sends 0x115 0x17D 0x24F 0x318. This matches OURS §6 on the 2 MB A030 PCM.
- **The ZE2 has the 1 MB PCM plus a separate CVT node, like the HCH2.** The HCH2 front-segment ID set is a superset of the ZE2's.

### 5.1 Agreements (OURS vs forum, IMACC, HCH2 and XL)

| ID | Agreement |
|---|---|
| **0x115** | D1 mode **0x21 / 0x22 / 0x23 / 0x40** agrees exactly with HCH2 (0x21 engine start, 0x22 engine on and stationary, 0x23 auto-stop, 0x40 drive). D2D3 is s16 × 0.02 Nm, + = assist. **D6 bit0 = engine running**: HCH2 b5 = 0x00 in exactly the auto-stop samples (545 vs 111 D6 = 0x84 in 544). D7 = 0x10 constant once running. Peter also writes 0x10 |
| **0x111** | D1D2 motor rpm. D3D4 HV × 0.01 V: HCH2 138–203 V while driving. D5 = 1. D6 0x88 running / 0x84 stopped (HCH2 identical) |
| **0x141** | D1D2 / D3D4 / D5D6 = max / min / actual torque × 0.02 Nm. D7 = 0x01 when normal |
| **0x169** | D1D2 = battery power, s16 W, + = discharge (Sondair: "amount of power the ima pack is applying"). **D3–D6 mirror 0x179 D1–D4** (confirmed in HCH2). D7 = 4 when normal |
| **0x231** | **D3D4 = SOC × 0.01 %** (Peter F1 #2, Sondair, IMACC l.356 and l.1434). D1 = status flags (0x30 / 0x31 / 0x71), matching OURS's firmware note "B0 holds 7 status flags" |
| **0x307** | **D3D4 = SOC copy**, "for dashboard use" (Sondair). D2 temp-like: HCH2 0xBA–0xC0, OURS 181–186 |
| **0x17D** | **D4 = coolant − 40 °C** is upgraded to confirmed: HCH2 0x7B (83 °C) warm, 0x4E (38 °C) cold, and 0x00 on the CR-Z bench with no sensor. **D5 = 0x0A** when the engine is stopped at key-on, as in OURS's auto-stop value (the CR-Z bench also shows 0x3A, HCH2 0x2A) |
| **F-CAN** | **0x13A D2 = accelerator pedal 0–255** (IMACC comment, Sondair). **0x17C D3D4 rpm plus gas and brake bits** (IMACC comment l.1467). 0x1AA D6D7 brake pressure (FARMERGILES). 0x164 carries speed at about 0.01 km/h (IMACC); OURS has 0.00936 |
| **Diagnostic addresses** | 18DA03F1 BCM and 18DA04F1 MCM (IMACC l.1505–1521, CRIB). PCM 0x11 (CRIB rotor recal) |

### 5.2 Conflicts and corrections

- **0x115 is not a 12-bit field with a flag nibble** (Peter, IMACC). It is s16 (OURS). HCH2 OEM values run from +103 Nm to −114 Nm. The ZE2 MCM's advertised range is ±100 Nm (0x261).
- **0x115 D1 = 0x21 is "engine start / IMA cranking", not "active"** (the reference repo's reading).
  - HCH2 start: 0x00 (waiting for the IMA), then **0x21 with the first frame at +103 Nm (0x141E) decaying to 0 over about 0.75 s**, then 0x22 with a small negative ramp (idle charge), then 0x40 when moving.
  - This refines OURS's "0x21 restart".
- **0x261 is not ±5000 on every car.** CR-Z (XL) and ZE2 have 13 88 EC 78 = **±100 Nm**. HCH2 has **14 1E E7 FA = +103.0 / −123.0 Nm**, the HCH2 motor's rating. This supports 0x261 being the **static motor torque rating** that seeds 0x141 at ready (HCH2 0x141 starts at exactly those values).
- **0x19C exists on the HCH2 harness bus**, sent by the MCM. Its b0b1 goes 0x0BB8 → 0x09C4 → 0x0947 at start, meaning unknown. It is absent from the CR-Z (XL) and ZE2. That is consistent with OURS: on the ZE2/CR-Z the MCM↔BCM link is internal.
- **The A/C compressor IDs 0x2D5/0x2FC are HCH2-only.** The ZE2 has no electric A/C driver.

### 5.3 New field meanings (hypotheses, with evidence)

- **0x179 = BCM power limits and BCM state** (strong):
  - **D1D2 = charge-power limit, s16 W, negative.** HCH2 at ready: 0xC874 = −14,220 W; 0xC89A = −14,182 W in another capture. At early boot: 0xCF9C = −12,388 W.
  - **D3D4 = discharge-power limit, W.** HCH2 at ready: 0x2774 = +10,100 W. At early boot: 0x0A1D = +2,589 W.
  - At 1 W/LSB these fit HCH2 hardware (14 kW regen, 10 kW battery assist). The reference's "10 W/LSB" would give 142 kW, which is impossible.
  - **OURS's D1D2 of −7180…−8522, stepping about every 100 s, is the ZE2 charge limit of about −7.2…−8.5 kW, varying with temperature and SOC.** D3D4 "ramps and plateaus" is the discharge limit.
  - D5 is constant 0x40.
  - **D6 = BCM state:** 0x01 init → 0x02 precharge → 0x03 ready → **0x06 fault/disabled**. 0x06 is seen on the CR-Z bench and when the HCH2 PCM is missing.
  - **D7 = flags:** 0x00 → 0x10 → 0x17 normal, 0x91/0x97 fault. OURS reports 7 or 15 on the ZE2.
  - Test on the ZE2: D1D2 should track regen clipping in 0x169.
- **0x231 D5D6 = small signed value** (weak):
  - HCH2: +0x30 spike at contactor close decaying to 0, then −1…−4 idle. Constant 0x0578 / 0x05DC (1400 / 1500) appears only in the not-ready or MCM-missing states (HCH2 MCM unplugged, CR-Z bench).
  - OURS shows 0–600 while driving.
  - Candidates: battery current × 0.1 A, or an SOC-correction or Ah integrator. Correlate with 0x169 ÷ 0x111 V on the ZE2.
- **0x111 status:**
  - **D1 bit7 = HV not ready.** Set during precharge while D3D4 ramps from 0x0415 to 168 V, cleared at ready.
  - **D6 = MCM state:** 0x00 → 0x01 → 0x02 → 0x84 ready, engine stopped → 0x88 rotating. 0x20 when the PCM is missing (HCH2 REAR-only); 0x10/0x20/0x21 with D5 = 02/04/08 on the CR-Z bench, where it never got ready.
- **0x141 D7 flags** (OURS firmware: "B6 bits 5..0 → inverted flags"):
  - 0x01 normal (HCH2 and ZE2).
  - 0x02 on the CR-Z not-ready bench.
  - **0x21 = bit5 set after the unplug experiments**: PCM missing, or an IMA fault latched (HCH2 REAR-only and the "start and charge2" capture taken after the unplug tests).
- **0x169 D7:** 0x01 init → 0x04 normal → **0x05 when the MCM or PCM is missing**. Bit0 is probably a comms or fault flag.
- **0x115 D7 handshake byte:**
  - PCM init 0x01 → **0x02** (HV-ready request, about 0.4 s after key-on) → 0x10 normal.
  - **0x80 when the IMA never comes ready** (CR-Z bench, XL t = 0.62 s).
  - With the MCM unplugged it stays at 0x01 (HCH2).
- **0x115 D6:** HCH2 = 0x01, CR-Z = **0x41**, which is what Peter forces. Bit6 is set on the CR-Z only, meaning unknown. OURS: bit4 is an unknown flag.
- **0x307 D1:** 0x4B (75) for the first ~1 s, then 0x32 (50), on both CR-Z and HCH2. Unknown; possibly a dash-display init value.
- **0x24F / 0x318:** CR-Z 0x318 = `00 FE FF 03 FF 00` constant on the bench. Our ZE2 decode, with D6 = coolant, differs. The PCM families differ, so there's no conclusion.
- **0x173** (no help): HCH2 b2 = 0xB0 normally and 0xE9 with the MCM unplugged; OURS has D3 = 0xEE running and 0xF3 stopped. The bytes differ across platforms.

### 5.4 What the PCM does when MCM frames disappear (HCH2 "MCM unplugged", "IMCAN FRONT", "BCM unplugged")

- **0x115 freezes at mode 0x00, torque 0, D6 = 0x00, D7 = 0x01** for the whole capture. **It never moves on to 0x02 or 0x10**, so there is no start assist and no IMA request. The PCM's other frames keep running at 10 ms.
- **This is consistent with OURS firmware.** On a 0x141 timeout max, min and actual torque are zeroed, so no assist is allowed.
- **The capture is only about 1.2 s long.** DTC and MIL behaviour isn't captured. Peter's unplug experiments left 0x141 D7 bit5 set afterwards, which suggests a stored fault.

**Converse: the MCM/BCM without the PCM** (HCH2 "IMCAN REAR"):
- They come ready (0x141 = 103/−123 Nm limits).
- **About 3.5 s after boot, with no 0x115, the MCM ramps 0x141 max and min to 0 over about 80 ms.**
- 0x179 goes to state 0x06, flags 0x91/0x97.
- 0x111 D6 goes to 0x20.
- **So a replacement board or MITM must have 0x115 running within about 3 s of key-on**, and the PCM will hold IMA off until it sees a valid 0x111/0x141 handshake.

### 5.5 Logic capture `IMACAN_210221_START_ALL_DATA_2_1..logicdata`

- **What it is.** A Saleae Logic 1.x file ("Data save2", boost-serialised).
  - 8 channels; only ch0 **"From ECM"** and ch1 **"From MCM"** are named, each with a **SaleaeCANAnalyzer at 500,000 bit/s**.
  - Sample rate is 24 MS/s (0x016E3600). About 53.1 M samples, so about 2.2 s.
- **What it records.** The ECM↔MCM key-on handshake, as described in CK1 #24: "preamble and error packets with no acknowledgements… after about 140ms… routine 10ms interleaved packet transmission".
- **I did not decode it.** The transition-compressed Logic 1 format has no available parser here. HCH2 "111&115FilteredStart" and XL already cover the same start sequence at frame level.
- **To decode it,** open it in Saleae Logic 1.2.x and export the CAN analyser results to CSV.

---

## 6. Implications for the ZE2 MCM-replacement / MITM design

1. **Use the full s16 torque field.** Use 0x141 max and min, or 0x261, as the ceiling, not 4095. Recompute the Honda nibble checksum and keep the counter, as IMACC does.
2. **Where the MITM sits matters on the ZE2.**
   - IMACC cuts the bus at the IPU, so the **CVT node stays on the PCM side and still sees the PCM's original 0x115.**
   - OURS firmware shows the CVT reads 0x115, 0x141 and 0x179.
   - Any torque beyond the PCM request is invisible to the CVT's input-torque estimate. **Check belt clamping margin**, or also rewrite 0x115 towards the front segment.
   - Peter reports no problems on his G2 CVT, but gives no data.
3. **Handle the transitions:**
   - Ramp in and out (bumpless transfer).
   - The PCM winds up unmet requests (F2 #49).
   - Don't force 0x115 D1 to 0x40 or the engine-running bit in auto-stop or stationary states. **Gate on speed, the brake (0x17C bit0 / 0x1AA) and gear** (IMACC V1 has no interlocks).
4. **Levers for EV cruise and SOC on the PCM side, without PCM recalibration:**
   - 0x231 SOC banding, as in OURS §3.
   - **A 0x169 power offset** to bias the PCM's steady-state background charge (Sondair).
   - **Supplying motor torque beyond the PCM request during light-load cruise.** Sondair's HCH2 shows the PCM then holds fuel-cut and valve-close ("thinks it's running down a hill"). That directly attacks OURS's demand-triggered EV exit.
5. **For a full MCM/BCM replacement, emulate:**
   - **0x111:** rpm, HV and the state byte. Ready is 0x84/0x88, with D1 bit7 clear.
   - **0x141:** max, min and actual torque, with flags 0x01.
   - **0x169:** power, plus the 0x179 mirror, with D7 = 0x04.
   - **0x179:** charge and discharge limits in W, state 0x03, flags 0x17 (or ZE2's 0x07/0x0F).
   - **0x231 / 0x307:** SOC.
   - **0x261:** the torque rating.
   - **Rates:** 10 ms for 0x111/0x141/0x169/0x179, 40 ms for 0x231/0x261, 100 ms for 0x307.
   - **Boot order:** 111 D1 bit7 set until HV is precharged, then state 0x84. Respond before the PCM's ~0.4 s D7 = 0x02 step.
