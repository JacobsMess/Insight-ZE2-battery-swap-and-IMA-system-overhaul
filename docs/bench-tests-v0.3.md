# Bench tests on the spare CR-Z IPU before the v0.3 layout

9 December 2026. Each test answers one entry in `BENCH` in [`generator/design.py`](../boards/mcm-replacement/generator/design.py). Setting that entry removes the solder jumper and the circuit option that isn't needed. The CR-Z IPU has the same IMA as the ZE2 (Peter Perkins, and our firmware cross-check). Check the MCM/MPI part labels against the car first.

**Kit:** multimeter, 12 V bench supply (current-limited, 2 A), oscilloscope or 8-channel logic analyser (PulseView), and 10 k / 4.7 k dividers for 12 V signals.

**HV:** tests T1–T5 need **no HV**. Leave the service plug out and confirm the MPI DC link is below 5 V before touching anything. T6–T7 run the stock MCM on 12 V with the pack connected through its own contactors, and the motor stays stationary.

| # | Test | How | Result → `BENCH` | Removes |
|---|---|---|---|---|
| T1 | **MPI gate inputs** (connector C pins 6, 7, 14, 15, 21, 22) | MCM unplugged. Diode test from each gate pin to the MPI's 12 V-side ground, both ways. Then, on the MCM board, follow each gate trace to its driver: a push-pull IC, or a transistor with a pull-up (note the rail). | ≈1.0–1.3 V one way = opto LED, so **`gate='pp'`**. Kilohms both ways = logic input; use whatever the MCM uses. OC with a pull-up gives `gate='oc'` plus `gate_pu` = '5V' or '12V'. | 12 jumpers + JP3 and 6 FETs + 18 resistors (pp), or 6 resistors (oc) |
| T2 | **CAN termination** | IPU unplugged from the car harness: ohms across IMA-CAN H/L (A8/A9) and F-CAN H/L (A30/A31) at the harness side, ignition off. Repeat at the MCM's own pins. | Harness ≈120 Ω means the MCM is an end node, so **`ima_term=True`**. ≈60 Ω means it isn't. F-CAN is expected at 60 Ω, so `fcan_term=False`. | 2 jumpers (+3 parts if F-CAN isn't terminated) |
| T3 | **SCIMD drive** (A26, MCM → DC-DC) | Follow the MCM trace: transistor with or without a pull-up, and which side the pull-up is on. Or measure the DC-DC input resistance to its 12 V and to ground. | DC-DC input has no internal pull-up → **`scimd_pu=True`**. Has one → False. Honda's U1220 test reads 8-12 V on A26 with the MCM removed, so expect **False**. A25 is the opposite: the MCM supplies its pull-up to 12 V, and this board has none yet. | 1 jumper (±1 resistor) |
| T4 | **IPUA** (C20, MPI → MCM serial) | As T3: is there a pull-up on the MCM side or inside the MPI? With the MCM on 12 V (T6), scope its idle level. | MPI open-collector with the pull-up on the MCM → **`ipua_pu=True`**. | 1 jumper (±1 resistor) |
| T5 | **Resolver windings** (B1/B2 excitation, B8/B9/B17/B18 S1–S4) | MCM unplugged. Ohms between all of B8/B9/B17/B18 to find the two sine/cosine pairs, and B1–B2 for the excitation. | `resolver = {'S1': ..., 'S2': ..., 'S3': ..., 'S4': ...}` matched to the OI mini's ENC_A/ENC_B/RES_BIAS | 4 × 0 Ω links |
| T6 | **IPUA and SCIMD/SCIDM captures** (firmware, not layout) | Stock MCM and DC-DC on 12 V, pack connected and contactors closed by the stock MCM (key on, engine off, CR-Z IPU harness on a bench loom). Logic analyser on A25, A26 and C20 through dividers. | Baud and frame layout for the VCU firmware. The MCM firmware says IPUA is a ~10.4 kbps 8E1 stream with DC-link volts (raw × 0.254 + 10) and temperatures. Both links are decoded in [dcdc-mpi-serial-links.md](../analysis/firmware-j-series/dcdc-mpi-serial-links.md), so this confirms them. | Decides the inverting NPN level shifters (kept unless polarity says otherwise) |
| T7 | **Phase and battery current sensor gain** (C2/C9/C17, B5) | Sensors powered from 5 V on the bench (VCCIU/V/W, VCCISOC). Pass a known DC current (or N turns × a small current) through each sensor window and record volts against amps. | Gain and offset for the OI mini (`il1gain`, `il2gain`) and for the VCU's ISOC reading. No layout change. | — |

**Outcome:**

| | Parts | Solder jumpers |
|---|---|---|
| Today (all unknown) | 234 | 17 |
| Resolved, push-pull gates | 185 | 0 |
| Resolved, open-collector gates | 203 | 0 |

All three exclude DNP parts, counted from `design.build('socket')`.

Send the T1–T5 readings and the `BENCH` dict gets filled in. Then the v0.3 layout and JLC files are generated once, together with the measured connector footprints and outline.
