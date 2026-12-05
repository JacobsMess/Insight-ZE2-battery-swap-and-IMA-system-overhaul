# Oversight: MCM replacement board (option B)

> **Status: v0.2, routed, unbuilt.** No boards have been made. The four harness connectors, the board outline and
> the mounting holes are placeholders until the real MCM PCB is measured (see [Before ordering](#before-ordering)).
> The design was produced with an AI assistant from my brief and is up for review.

A board that takes the place of the Insight ZE2's motor control module (MCM). It plugs into the MCM's own harness
connectors, which are desoldered from a donor MCM, and keeps the rest of the stock IMA hardware: the MPI (inverter
power stage), the DC-DC converter, the junction board and contactors, and the IG hold relays. Two things do the
MCM's job:

- **The OpenInverter mini mainboard circuit**, built into the board, does motor control only. It drives the MPI's
  six gate lines and reads two phase currents and the resolver, running stock OI firmware (stm32-sine). It is the
  [upstream mini mainboard](https://github.com/jsphuebner/inverter-hardware) part for part, generated from its
  Eagle schematic, not a redraw (see [The integrated OI circuit](#the-integrated-oi-circuit)).
- **A controller** handles everything the car sees. It emulates the MCM on IMA-CAN and F-CAN, reads the Captur
  BMS, drives the OEM contactors, relays and pump, talks to the DC-DC, and feeds the OI circuit the analogue values it
  expects (DC-link voltage, heatsink and motor temperature).

Motor control stays on proven OI hardware and firmware; nothing safety-relevant depends on new motor-control code.

<p align="center"><img src="docs/img/architecture.png" width="100%" alt="Signal flow: car buses to the controller, controller to the I/O and the OI circuit, OI circuit to the MPI"></p>

v0.1 carried the OI mini as a plug-in module on two 1x20 sockets. v0.2 builds the same circuit into the board:
one assembled part instead of two boards and 40 header pins, nothing to buy separately, and nothing to rattle loose.

There are two versions with the same circuit apart from the controller: **STM32G474** (recommended) and
**ESP32-C6**. Both are generated from one netlist ([`generator/design.py`](generator/design.py)), so they can't
drift apart.

| | STM32 version | ESP32-C6 version |
|---|---|---|
| Board | 150 x 150 mm, 4 layers (F signals + GND pour, In1 GND plane, In2 signals, B signals + GND pour) | same |
| Assembled parts | 307 SMD (JLC, OI circuit included) + 8 hand-fitted connectors | 321 SMD (JLC, OI circuit included) + 6 hand-fitted connectors |
| CAN | 3 native FDCAN | 2 native TWAI + MCP2518FD |
| Analogue | on-chip ADCs and DACs | ADS7828 ADC + MCP4728 DAC |
| Wi-Fi | none on board; UART header for a bridge | built in (u.FL antenna) |
| Programming | SWD | USB-C |
| DRC (0.15 mm) | 0 unrouted, no clearance/width errors; 8 one-spoke thermals on connector GND pins | 0 unrouted, no clearance/width errors; 6 one-spoke thermals on connector GND pins |

## How it works

| Block | Parts | Notes |
|---|---|---|
| Supply | PTC fuse, B540C reverse diode, SMBJ24A, TPS54360 buck (60 V in) to 5 V, AMS1117 to 3.3 V, ferrite-filtered 5 V for the sensors | The buck is enabled by IG1 or IGA (diode-OR), or by the controller's HOLD line for the run-on after key-off |
| High-side outputs | 4 x BTS5090-1EJA | CNT, PRE, OI 12 V, Captur BMS 12 V. Inputs pulled down: off by default |
| Low-side outputs | 2N7002 + flyback | IGHLD, IGHLD2, FANCTL (now the pump PWM), SCIMD (DC-DC serial out) |
| CAN | 3 x TJA1051T/3, NUP2105L ESD, split 120 ohm on solder jumpers | IMA-CAN and private bus terminated by default, F-CAN not |
| Gate interface | 74HCT244 + per-channel solder jumpers | 5 V push-pull by default, 2N7002 open-collector option with a 5 V / 12 V pull-up selector. Outputs stay tri-stated until GATE_EN, with 10 k pull-downs |
| Sensing | dividers and RC filters | U/V phase currents go straight to the OI, which scales 0-5 V itself; W phase, ISOC/ISOCF and three TBATT inputs (spare temperature inputs) go to the controller; IPUA and SCIDM through NPN level shifters |
| OI circuit | STM32F103RCT6, TDA2822 resolver exciter, LM2901 over-current comparators + 74LVC1G10 trip gate, SN65HVD230 CAN, RT8259 buck + XC6206 LDO | Its own 12 V input (switched by the controller, so a power-cycle resets it), own 5 V and 3.3 V, own SWD header |
| ESP32 only | MCP2518FD + 40 MHz crystal, TCA9535 expander, MCP4728 DAC, ADS7828 ADC, USB-C | makes up for one fewer CAN controller, no DAC, a weak ADC and too few pins |

**Buses.** IMA-CAN goes to the PCM, F-CAN to the gauge cluster, and a private bus carries the OI circuit and the
Captur BMS. The BMS reaches the board through the old battery tap wires on connector E, which are no longer needed
for cell sensing.

**What the controller emulates.** The seven IMA-CAN IDs the MCM sends (`0x111 0x141 0x169 0x179 0x231 0x261 0x307`,
from the [2026-12-01 drive logs](../../analysis/drive-logs-2026-12-01)), with the Honda checksum and counter. It
turns the PCM's `0x115` torque request into an OI torque command, and works out `0x141` max/min torque from the
Captur BMS charge and discharge limits. The F-CAN frames it must send come from the MCM-unplugged capture (still
to do; `0x1CF`, the gauge and battery bars, is the likely one).

**DC-link voltage for the OI circuit** comes from a controller DAC (so do heatsink and motor temperature). The plan is to decode the MPI's IPUA serial line;
if that doesn't carry voltage, the same DAC can output the Captur pack voltage instead, with no hardware change.

**Failsafe.** Contactor and relay outputs are off unless driven. The OI circuit has its own hardware over-current trip,
and its torque goes to zero if the private CAN goes quiet.

## Pin map

[`MCM_pin_map.csv`](MCM_pin_map.csv) maps every pin of the four MCM connectors to its board circuit, controller pin
(both versions) and the OI signal it reaches. It comes from the 2010-11 ZE2 ETM connector tables:

| Connector | Carries |
|---|---|
| A (31-pin grey) | power, wake (IG1, IGA), IMA-CAN, F-CAN, IG hold relays, DC-DC serial, fan (now pump) PWM |
| B (24-pin white) | resolver, battery current sensor, contactor drives (CNT, PRE, CNTPG), battery temperatures |
| C (22-pin black) | MPI gate lines, phase current sensors, IPUA |
| E (31-pin white) | old battery taps, repurposed: Captur BMS CAN, 12 V and ground, two spare I/O, one spare analogue input |

Pins not in the ETM tables are left open. NFAN (B7) is left open until it's clear what the MCM did with it.

## The integrated OI circuit

[`generator/oi_mini.py`](generator/oi_mini.py) is the upstream mini mainboard netlist, every part and pad,
generated by [`import_oi_mini.py`](generator/import_oi_mini.py) from `mainboard-mini.sch` in
[jsphuebner/inverter-hardware](https://github.com/jsphuebner/inverter-hardware) (commit `355c9b6`).
[`check_oi.py`](generator/check_oi.py) proves the board carries that circuit unchanged: all 99 parts present, every
upstream net mapped one-to-one, and the only nets shared with the rest of the board are the old JP1/JP2 header
signals (gate PWM, resolver, current inputs, UDC/TMPHS/motor temperature, e-stop, error, UART, private CAN, 12 V).

Deliberate differences from upstream, all part substitutions or pin-compatible:

| Upstream | Here | Why |
|---|---|---|
| STM32F103RBT6 | STM32F103RCT6 | Same pinout, more flash, in stock at JLC; runs the same stm32-sine build |
| NC7SZ10 (SC70-6) | SN74LVC1G10DCKR | Same function; A/B inputs swapped, irrelevant on a 3-input NAND; stocked |
| TXC 7A 8 MHz crystal, 20 pF caps | 3225 8 MHz (10 pF CL), 12 pF caps | Same crystal as the controller; caps matched to its load capacitance |
| 4.7 uH L2825P | YNR4018-4R7M (4 x 4 mm, 1.2 A) | Stocked, rated for the RT8259 |
| 10 uF 0603 | 10 uF 25 V 0603 | Some sit on the 12 V input |
| Tag-Connect TC2030 SWD | 1x5 2.54 mm header | Same as the controller's SWD; no special cable |
| JP1/JP2 headers | gone | Their signals are board nets now |

Motor temperature: the controller DAC drives the OI's motor-temperature ADC node through 1 k (the OI's own sensor
divider stays fitted, so the reading is about 0.91 x the DAC voltage). The OI's spare digital inputs, throttle
inputs and switched outputs are left unconnected, as they were with the module.
## STM32 or ESP32-C6

**Use the STM32G474.** It has three CAN controllers, DACs and decent ADCs built in, so the ESP32 version's four
extra ICs and crystal aren't needed. Contactor and gate enables are direct pins, not I²C expander outputs, so a
stuck I²C bus can't leave an output in its last state. It's also the same family as the OI circuit and the
ZombieVerter, so their firmware building blocks carry over. Add Wi-Fi logging later with an ESP32-C3 on the UART
header, which keeps a radio stack off the chip that controls the contactors.

The ESP32-C6 works too. Neither chip is safety-certified; the board's safety comes from its architecture, which is
the same in both.

<p align="center">
  <img src="docs/img/board_stm32.png" width="49%" alt="STM32 version, routed">
  <img src="docs/img/board_esp32.png" width="49%" alt="ESP32-C6 version, routed">
</p>

## Before ordering

The measurements are in [`docs/measurements.md`](../../docs/measurements.md). The ones that can change the board:

1. **MCM PCB outline, mounting holes and the four header positions, pitches and pin numbering.** The board,
   holes and harness connector footprints are placeholders (2.54 mm two-row headers).
2. **MPI gate inputs** (optocoupler LED or logic input), which sets the gate jumpers.
3. **Contactor coil current and drive polarity.** The board assumes the MCM switched CNT/PRE on the 12 V side with
   CNTPG as the return; if it was low-side, the BTS5090 stages change to low-side switches.
4. **Resolver winding pairs.** 0 ohm links route S1 to ENC_A, S2 to ENC_B, and S3/S4 to RES_BIAS; move links if
   the pairing differs.

Also check the buck converter area (U1, L1, D5 and the input caps) and the contactor output tracks in KiCad. The
board is autorouted, not hand-polished; the buck compensation values are a first pass to confirm in TI WEBENCH.

## Ordering at JLCPCB

Each version's `fab/` folder has the gerber zip (JLC's KiCad export settings), `BOM_JLC_*.csv`, `CPL_JLC_*.csv`
and a schematic PDF. Every BOM line carries an LCSC number from [`generator/lcsc.py`](generator/lcsc.py), so JLC's
matcher has nothing to guess; Basic parts are used wherever one exists. Upload the zip, pick 4 layers / 1.6 mm, then
add the BOM and CPL and check rotations in the placement preview (SOT-23, SOIC and the module are the usual
offenders).

Left out of assembly and fitted by hand: the solder jumpers (bare copper), unfitted resistors, the four MCM
headers salvaged from a donor MCM, the 2.54 mm headers (OI SWD and OI Wi-Fi on both versions, plus the controller's
SWD and UART headers on the STM32 version) and, on the ESP32 version, the BOOT/RESET buttons (TL3342 has no LCSC stock, and the C6's native USB
resets into the bootloader without them).

Parts worth a second look on JLC's preview: the STM32 is a G474**RBT3** (128 KB flash, 125 C grade), pin-identical
to the RET6, which JLC only has on pre-order. F1 is a KUU
KLSMD300/33 (33 V, 3 A hold). Stock moves daily, so re-match on the day you order.

**First power-up of the OI circuit.** Its STM32F103 arrives blank. Flash the OpenInverter bootloader and
stm32-sine over the OI SWD header once (ST-Link), then updates go over CAN or the OI Wi-Fi header as usual.

## Building from source

Edit [`generator/design.py`](generator/design.py), not the KiCad files. With KiCad 7's Python (`pcbnew`
importable), Java 21, `xvfb-run` and [Freerouting 1.9.0](https://github.com/freerouting/freerouting/releases/tag/v1.9.0):

```
cd generator
python3 gen_sch.py stm32                                   # schematic (7 sheets) + uuids.json
FREEROUTING_JAR=/path/freerouting-1.9.0.jar MP=12 python3 gen_pcb.py stm32   # place, fan out GND, route twice (~10 min)
python3 export_quote.py stm32                              # finish last nets, widen power tracks, pour, DRC, JLC files
kicad-cli sch export netlist -o /tmp/stm32.net ../stm32/mcm_replacement_stm32.kicad_sch
python3 check_netlist.py stm32 /tmp/stm32.net              # schematic matches design.py
python3 check_oi.py                                        # OI circuit matches the upstream mini mainboard
STM32_PIN_XML=<STM32_open_pin_data>/mcu/STM32G474R\(B-C-E\)Tx.xml python3 check_design.py   # STM32 pin functions
python3 gen_pinmap.py                                      # MCM_pin_map.csv
```

Replace `stm32` with `esp32` for the other version. `route2.ses` in each project folder is the routing used for
v0.2, so `export_quote.py` rebuilds the committed board without re-routing. `gen_sch.py` reuses `uuids.json`, so a
regenerated schematic stays linked to the routed PCB. To refresh only the order files from the committed board:

```
python3 jlc_bom.py stm32                                   # BOM + CPL
python3 jlc_gerbers.py ../stm32/mcm_replacement_stm32.kicad_pcb ../stm32/fab stm32
```

| File | Job |
|---|---|
| `design.py` | the netlist: parts, footprints, nets, pin maps for both controllers |
| `oi_mini.py`, `import_oi_mini.py` | the upstream OI mini mainboard netlist, and the script that regenerates it from Eagle |
| `gen_sch.py` | hierarchical KiCad schematic (one global label per connected pin) |
| `gen_pcb.py` | placement (hand-placed buck, packed blocks), GND fan-out, Freerouting runs |
| `export_quote.py` | imports routing, `maze2.py` finishes the last nets, widens power tracks, pours, DRC, then the two below |
| `jlc_gerbers.py` / `jlc_bom.py` | JLC-format gerber zip; BOM + CPL with LCSC numbers from `lcsc.py` |
| `check_*.py` | STM32 alternate-function check, KiCad netlist against `design.py`, OI circuit against upstream |
| `silk.py` | bottom-silkscreen name and the OI attribution |

## Licence

This board contains the OpenInverter mini mainboard circuit by Johannes Huebner / openinverter.org, which is
licensed [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). The board is a derivative of it, so the
board design (the KiCad projects, fab files, `oi_mini.py`, `lib/OI.kicad_sym` and the generator that produces
them) is released under **CC BY-SA 4.0** too, with that attribution; the bottom silkscreen carries it. The
project-local Espressif symbol and footprint come from
[espressif/kicad-libraries](https://github.com/espressif/kicad-libraries) (CC-BY-SA 4.0 with the KiCad library
exception). See the [root licence](../../LICENSE).
