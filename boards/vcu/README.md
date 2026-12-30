# VCU board (v0.2)

> **Untested. Not ordered.** Autorouted. Every connection is made, the layout matches the circuit, and the design-rule report shows only cosmetic
> silkscreen overlaps. Nothing has been built. 12 V only: no high voltage enters this board.

Takes the MCM's place in the car: same outline, screws and one-piece 108-pin header (salvaged from the donor MCM). How it fits into the
car is in [section 11 of the design](../../docs/vcu-yaris-project.md#11-vcu-hardware).

| File | What |
|---|---|
| [`VCU_pin_map.csv`](VCU_pin_map.csv) | every processor and header pin |
| [`kicad/`](kicad) | KiCad 7 project |
| [`kicad/fab/`](kicad/fab) | gerbers, JLC BOM and placement, schematic PDF |
| [`generator/`](generator) | source of all of the above; `design.py` is the netlist |

## Header pins

There are no spare terminals for these plugs, so **every pin used has a wire in the stock plug** [from the 2010-11 ZE2 wiring manual tables, and checked on the
donor plugs for B and C]. `build.py check` enforces it.

**The numbers moulded on the plugs run the other way.** This board, its pin map and the Insight manual count each row from one end. The plug moulding and the
CR-Z manual count from the other. The wires are in the same places. When making a loom, convert first:

| Plug | Row 1 | Row 2 | Row 3 |
|---|---|---|---|
| A | 1 to 9: moulded = 10 - pin | 10 to 21: 31 - pin | 22 to 31: 53 - pin |
| B | 1 to 7: 8 - pin | 8 to 16: 24 - pin | 17 to 24: 41 - pin |
| C | 1 to 7: 8 - pin | 8 to 15: 23 - pin | 16 to 22: 38 - pin |

Example: A2, permanent 12 V, is the brown wire at moulded 8.

| Socket | Use | Wired pins left over |
|---|---|---|
| A | the car's own plug | A25 |
| B | donor plug, new loom: Captur pack, crash and emergency stop, coolant sensors, DC-DC current sensor, inverter CAN | B7 is a spare output |
| C | donor plug, new loom: inverter supply, DC-DC, interlock, brake switch | C20, C21. C7, C14, C15, C16 are spare functions |
| E | pads only, pin for pin to J2. Parts stay right of x = 47 mm, so a future board can sit behind socket E | all |

J2 and J3 aren't fitted. J3 gives a future board the inverter's switched 12 V and the private CAN.

**Pump and fan.** Honda relay 2 (coil on A6) powers both. A28 (Honda's IPU fan control wire) sets the fan speed and A26 (was the Honda DC-DC's serial
line) the pump speed. Both pull low. The relay's contacts and fuse must carry both motors: check their ratings.

**Yaris DC-DC**, connected to the inverter board:

| Wire | To | Why |
|---|---|---|
| C9, 12 V = on | CONN4 pin 2, jumper removed | started by the VCU after precharge |
| C17, PWM, pulls low | CONN10 pin 5 (VLO) | sets the output voltage. On a Prius Gen3, 19.5 Hz at 52 % gave 14.0 V, the lowest was 13.7 V, and unconnected gave 14.6 V with 15.7 V for 2 s at start [reported, openinverter.org thread 1039] |
| a separate fused wire from the 12 V battery | CONN10 pin 8 (sense), cut from the inverter board's 12 V | left on the switched 12 V it loses its reading at switch-off, and the output was measured near 24 V for 20 ms [same thread] |

**Wi-Fi.** J6 takes a plug-in 38-pin ESP32-DevKitC V4 on female headers. The right-hand row has holes for both 22.86 and 25.4 mm boards. The link is a UART
on GPIO32 (receive) and GPIO33 (transmit); all three buses need about 2 Mbaud. A metal cover will block the module's own antenna: use the version with
an antenna socket (WROOM-32U) if so.

## Contactor safety chain

```
12 V -> 3 A fuse -> crash switch + emergency stop -> master switch -> coils -> low-side drivers -> 0.47 ohm -> ground
                                                          ^
                    latch: set by the processor, cleared by a missed watchdog kick (112 to 300 ms), low 3.3 V or an open interlock (6 mA loop)
```

Firmware must:

- Kick PA4 at least every 100 ms, from the main control loop only.
- Clear PA5 as soon as PA0 (crash or emergency stop) or PA6 (interlock) reads low, and keep it clear until the next key cycle. The latch isn't
  cleared by the crash or emergency-stop loop, so closing that loop again would restore the coil supply.
- Turn the DC-DC enable off before the inverter's 12 V.
- Drive no output before its inputs have been read. Every output has a pull-down and is off in reset.

## Scales

| Signal | Scale |
|---|---|
| PC0, PC1 coil currents, PC2 spare output 1 | 470 mV per A |
| PB1 12 V, PC5 coil supply | input × 0.1754. PB1 is after a diode: add about 0.4 V |
| PB2 DC-DC current sensor | sensor output × 0.667 |
| PA1, PB0, PC3 thermistors | 10k NTC to ground, 10k pull-up to 3.3 V |

## Solder jumpers

| Jumper | As made | Close or cut when |
|---|---|---|
| IMA-CAN 120R, F-CAN 120R, private CAN 120R | closed | cut if the bus already has two terminators. The donor MCM, from a CR-Z, reads 120 ohm on both car buses. Not yet measured on the Insight's own MCM |
| F-CAN transmit | open (listen only) | close only once a capture proves which F-CAN messages are needed. Dash warnings need it closed |

## Before ordering

**Order from JLC:** upload `vcu_gerbers.zip`, then `BOM_JLC_vcu.csv` and `CPL_JLC_vcu.csv` from [`kicad/fab/`](kicad/fab). 4 layers, 1.6 mm, leaded HASL,
Economic assembly, top side, 5 boards with 2 assembled. In JLC's viewer, check part rotations and stock.

| Cost, US dollars, before shipping and VAT | 2 assembled + 3 bare |
|---|---|
| Parts, 227 a board, $12.20 each | 24 |
| Setup and stencil | 10 |
| Up to 23 extended part types at $3.07 ([JLC waives it](https://jlcpcb.com/help/article/PCB-assembly-faqs) for "preferred" ones, shown at checkout) | 71 |
| Solder joints | 2 |
| 5 bare boards, 152 x 150 mm, 4 layers | about 40 [I, scaled from other people's quotes] |
| **Total** | **about 147** |

List prices from LCSC and [JLC's fee list](https://jlcpcb.com/help/article/pcb-assembly-price), December 2026. JLC's own quote decides.

**Fit by hand:** the 108-pin header from the donor MCM, an ESP32-DevKitC V4 (38 pins) on two 1x19 female headers, and 2.54 mm pin headers.

**Changed on 30 December, for stock and cost:**

- The TPS3431 watchdog was out of stock. Now a TPS3820-33 (C130064), 200 ms typical. Same kick, so no firmware change. It also holds the latch clear when 3.3 V is low.
- The 3 A resettable fuse was down to 45. Now BORN SMD2920-300/33N (C6165175), 30 V.
- Four regulator resistors are now JLC basic values, which saves $12 an order. The 5 V rail is 4.93 V.

The rest is settled:

| Check | Result |
|---|---|
| Header pin numbers | Settled. The wire-side drawings in the Insight service manual match the donor plugs in wire colours, gaps and latch side for A, B and C. The donor MCM agrees: A4 is ground, A8/A9 and A30/A31 are CAN |
| Header fit | Pins are 0.6 mm corner to corner. Holes stay at 1.3 mm: hole positions are only print-checked to about 0.2 mm, and a 1.0 mm hole could stop the 108 pins going in. Solder fills the gap |
| Coils | main+ 22.8 ohm (0.54 A at 12 V), precharge about 56 ohm (0.2 A). Under 0.8 A on a 3 A supply, and 0.25 V and 0.10 V at the current sense |
| Donor plugs | every B and C pin used has a wire |

## Check on the car

1. **F-CAN termination.** The donor MCM is from a CR-Z, so its 120 ohm on A30 to A31 may not match the Insight's. The jumper ships closed and can be cut.
   With the battery disconnected and the MCM unplugged, OBD pin 6 to 14 at about 120 ohm means leave it closed, about 60 means cut it.
2. **Honda relays 1 and 2.** Confirm what each one powers. Both drives are the same, so a swap is a firmware change.

Never plug the car's own B connector (resolver) into this board. Sockets B and C take new looms made from the donor's plugs.

## Rebuild

Needs KiCad 7 and Freerouting 1.9.0.

```
cd generator
FREEROUTING_JAR=/path/freerouting-1.9.0.jar /usr/bin/python3 build.py check sch route finish
```

`finish` fails on any open connection, netlist difference or design-rule error.
