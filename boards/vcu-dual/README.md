# Dual-mode VCU board (v0.1)

> **Untested. Not ordered.** A fork of [`boards/vcu`](../vcu) v0.2, which stays as it is. Order one or the other, not both.
>
> **High voltage:** the corner behind socket E carries up to about 130 V whenever the stock pack's plug E is in and its service switch is on.

One board, same outline and header, no solder jumpers to change:

| Mode | What drives the motor | Fitted |
|---|---|---|
| Yaris | Yaris inverter with its OpenInverter board | plug C out, OI mini out |
| MPI | an [OI mini mainboard](https://github.com/jsphuebner/inverter-hardware) driving Honda's own MPI | plug C in, OI mini on J5 and J6 |

It works with the Captur pack or the stock NiMH pack.

| File | What |
|---|---|
| [`VCU_dual_pin_map.csv`](VCU_dual_pin_map.csv) | every processor and header pin |
| [`kicad/`](kicad), [`kicad/fab/`](kicad/fab) | KiCad 7 project; gerbers, JLC BOM and placement, schematic PDF |
| [`generator/`](generator) | source. `design.py` holds only what differs from v0.2 |

[V] = checked against a source, [I] = inferred.

## Against v0.2

| | v0.2 | This board |
|---|---|---|
| Honda's wires on A, B, C | A only; B and C need new looms | all three plugs go in unchanged |
| New wires | two looms on donor plugs B and C | 14 terminals in empty plug A positions |
| Contactor coils | switched on the ground side | switched on the 12 V side, as Honda does |
| Inverter | Yaris | Yaris, or MPI through an OI mini |
| Pack | Captur | Captur, or stock NiMH with block voltages |
| Honda DC-DC | not connected | serial link, both directions |
| Brake switch input, spare inputs and outputs, spare thermistor | yes | none, their processor pins are used |
| High voltage on the board | none | one isolated corner |

## Cost against v0.2

US dollars before shipping and VAT, for 5 bare boards with 2 assembled. Same basis as the [v0.2 list](../vcu/README.md#before-ordering). Without the OI mini and ESP32 module.

| | v0.2 | This board |
|---|---|---|
| Assembled parts a board | 227 | 325 |
| Parts, 2 boards | 24 | 28 |
| Setup and stencil | 10 | 10 |
| Extended part types, up to | 23: 71 | 26: 80 |
| Solder joints | 2 | 3 |
| Bare boards | about 40 [I] | about 40 [I] |
| **Total** | **about 147** | **about 161**, plus about 6 for the isolated converter and sockets |

This board also runs the Yaris inverter, so it can stand in for v0.2. Its firmware isn't written.

## Header pins

Numbers follow the Insight manual. The numbers moulded on the plugs run the other way: convert with the table in the
[v0.2 README](../vcu/README.md#header-pins). Honda's wires keep Honda's functions, so only the new wires are listed.

| Pin | Moulded | Function | | Pin | Moulded | Function |
|---|---|---|---|---|---|---|
| A5 | 5 | inverter 12 V | | A19 | 12 | 12 V out to crash switch and e-stop |
| A11 | 20 | inverter ground | | A20 | 11 | private CAN high |
| A12 | 19 | interlock return | | A21 | 10 | private CAN low |
| A15 | 16 | interlock out | | A22 | 31 | return from crash switch and e-stop |
| A16 | 15 | Yaris DC-DC enable | | A23 | 30 | Captur ground |
| A17 | 14 | Yaris DC-DC voltage | | A24 | 29 | spare ground |
| A18 | 13 | Captur 12 V | | A27 | 26 | pump PWM |

- Terminals come from the donor's spare B and C plugs. Try one in an empty position of plug A first.
- If a loop isn't used, link it: A15 to A12 (interlock), A19 to A22 (crash and e-stop). The contactors stay off without them.
- Captur coils: + sides to B6 (precharge) and B14 (main), common to B15.
- Yaris mode: the resolver wires still arrive on plug B. They come out on J5 pins 12 to 16 and need a short link to the inverter board.

## MPI mode

**Gate pins.** Active high, 5 V push-pull through 220 ohm, 10 k pull-downs.

- Honda's circuit drawing agrees with this board's C pins and shows the MCM pulling each gate line up [V, drawing posted in openinverter.org thread 6104].
- On the donor MCM, C22 goes through a 220 ohm network and past clamp diodes to a 20-pin chip whose supply reaches no connector pin [V, measured]. That fits a 5 V
  logic buffer [I, chip marking not read].
- An MPI gate input reads 2.13 k to ground [V, measured], so it rests low and draws about 2 mA at 5 V.

**Gate shut-off.** The buffer needs both the VCU's enable (PB5) and the watchdog latch. A stalled VCU or an open interlock stops the gates along with the contactors.

**Pack voltage.** Reported in the same thread, mostly by one member, not from a datasheet:

- The capacitors are 450 V, and the IGBT modules (Mitsubishi CT300DJG060) are 600 V, 300 A.
- The MPI shuts itself off at about 240 V. Some people have removed that, without saying how.
- It runs without its serial line.

So the power parts look able to take a 68S Captur pack, but the trip comes at about 3.5 V per cell, below the pack's normal range. **As it stands the MPI doesn't suit the
68S pack.** It does suit the stock pack. One user puts the Honda DC-DC's range at 70 to 155 V.

**Bus voltage for the OI mini.** The VCU passes it on from the MPI's serial line, the Captur BMS or the block monitor. That is as fast as Honda's own link (6 ms or
more), not a direct measurement. Over-current is fast: the mini trips on its own current inputs. The VCU must stop the gates before it opens the contactors.

**No fault wire.** The MPI reports short circuits only on its serial line, C20. Current sensors: about 2.5 V at zero and about 5.4 mV per A [I, from Honda's firmware
scale]. Dead time isn't known for this MPI: Civic users run 2.5 to 2.7 us, so start there and check with a scope.

**Serial lines**, decoded in `analysis/firmware-j-series/dcdc-mpi-serial-links.md` (PR 40): 10,417 baud, 8E1. Every stage on this board inverts once.

| Pin | Processor pin | Board side |
|---|---|---|
| A25 from DC-DC | PB4, USART2 | 4.7 k to ignition 12 V |
| A26 to DC-DC | PB3, USART2 | open drain, the DC-DC has the pull-up |
| C20 from MPI | PA10, USART1 | 4.7 k to 5 V. The input also accepts 12 V |

## Block monitor

Reads the seven blocks of the stock pack from the nine taps on plug E. A small processor (U19) sits on the pack side, with its own isolated supply and an
opto-coupler to PD2 at 2,400 baud.

- Each tap goes through 3 M ohm, the reference tap (E2) through 1 k. Range is -100 to +100 V about E2, so either end of the pack can be positive.
- Expect 0.1 to 0.2 V a block after one calibration against a meter [I]. It only monitors: no balancing.
- Battery temperatures and current arrive on plug B and go to the main processor.
- Drain on the pack is under 0.2 mA.
- **J8 programs U19 and is on the pack side.** Unplug E before connecting anything to it.
- Not needed with the Captur pack: leave plug E out.

## Scales

| Signal | Scale |
|---|---|
| PC0, PC1 coil currents | about 2 V per A, varies between parts. Good for "coil present", not for measuring |
| PB2, PC2 battery current | sensor output x 0.667 |
| PA1, PC3, PB0 temperatures | NTC to ground, 10 k to 3.3 V |
| Taps (U19) | 0.0164 x tap voltage + half the supply |
| PB15, PB6 to the mini | 3.3 V PWM through 1 k and 1 uF, 20 kHz or more. Loaded by the mini's own divider: calibrate |

The rest, and the safety chain, are as in the [v0.2 README](../vcu/README.md#contactor-safety-chain).

## Before ordering

**Order from JLC:** as v0.2, with `vcu_dual_gerbers.zip`, `BOM_JLC_vcu_dual.csv` and `CPL_JLC_vcu_dual.csv` from `kicad/fab/`. In JLC's viewer, check part rotations and stock.

**Fit by hand:** everything on the v0.2 list, plus:

- U21, the isolated converter: Traco TMA 0505S or YLPTEC B0505LS-1W (C7418875). Both datasheets give 1 = +in, 2 = -in, 4 = -out, 6 = +out, as on this board
  [V, [Traco](https://www.tracopower.com/sites/default/files/products/datasheets/tma_datasheet.pdf), [YLPTEC](https://www.lcsc.com/datasheet/C7418875.pdf)]. Only needed for the stock pack's block monitor.
- J5 and J6, two 1x20 female sockets for the OI mini. Only needed for MPI mode.

**MPI with the 68S Captur pack.** From the design, nothing on this board has to change: the contactor and precharge drives are the same, the bus voltage to the mini is
a PWM scaled in firmware, and A16/A17 can control a separate DC-DC. The car would also need:

- the MPI's 240 V shut-off raised (untested, see the [inverter review](../../docs/ima-inverter-forum-review.md)), and its capacitor rating confirmed
- a DC-DC rated for the pack's 285 V: one user puts the Honda one at 70 to 155 V
- an OI mini and this board's firmware

## Firmware still to write

The v0.2 firmware needs new pins and high-side contactor drive. New: DC-DC serial, MPI serial, OI mini commands, the block monitor's own program, and
state of charge, limits and fan control for NiMH.

## Rebuild

As v0.2, from this folder's `generator`. `placement.json` pins the parts where they routed: the watchdog swap kept the earlier tracks and re-routed only four nets, and a full
autoroute from other placements left one or two nets open. `finish` also measures the copper gap between the pack side and everything else and fails under 5.0 mm, or 3.0 mm at the converter's own pins. This layout: 5.4 mm and 3.6 mm.

Checks on this layout: circuit rules pass, no open connections, the layout matches the schematic (345 parts, 225 nets). The design-rule report has silkscreen overlaps and one
ground pin (J8 pin 3) with a single thermal spoke, which also joins the inner plane.
