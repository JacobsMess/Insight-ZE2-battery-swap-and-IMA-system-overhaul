# VCU board (v0.1)

> **Untested. Not ordered.** Autorouted. Every connection is made, the layout matches the circuit, and the design-rule report shows only cosmetic
> silkscreen overlaps and four thin ground spokes on pins that also join the inner ground plane. Nothing has been built. 12 V only: no high voltage enters this board.

Takes the MCM's place in the car: same outline, screws and one-piece 108-pin header (salvaged from the donor MCM). How it fits into the
car is in [section 11 of the design](../../docs/vcu-yaris-project.md#11-vcu-hardware).

| File | What |
|---|---|
| [`VCU_pin_map.csv`](VCU_pin_map.csv) | every processor and header pin |
| [`kicad/`](kicad) | KiCad 7 project |
| [`kicad/fab/`](kicad/fab) | gerbers, JLC BOM and placement, schematic PDF |
| [`generator/`](generator) | source of all of the above; `design.py` is the netlist |

## Contactor safety chain

```
12 V -> 3 A fuse -> crash switch + emergency stop -> master switch -> coils -> three low-side drivers -> 0.47 ohm -> ground
                                                          ^
                    latch: set by the processor, cleared by a missed watchdog kick (200 ms) or an open interlock (6 mA loop)
```

Firmware must:

- Kick PA4 faster than every 170 ms, from the main control loop only.
- Clear PA5 as soon as PA0 (crash or emergency stop) or PA6 (interlock) reads low, and keep it clear until the next key cycle. The latch isn't
  cleared by the crash or emergency-stop loop, so closing that loop again would restore the coil supply.
- Drive no output before its inputs have been read. Every output has a pull-down and is off in reset.

## Scales

| Signal | Scale |
|---|---|
| PC0, PC1, PC2 coil currents | 470 mV per A |
| PB1 12 V, PC5 coil supply | input × 0.1754. PB1 is after a diode: add about 0.4 V |
| PB2 DC-DC current sensor | sensor output × 0.667 |
| PA1, PB0, PC3 thermistors | 10k NTC to ground, 10k pull-up to 3.3 V |

## Solder jumpers

| Jumper | As made | Close or cut when |
|---|---|---|
| IMA-CAN 120R, private CAN 120R | closed | cut if the bus already has two terminators |
| F-CAN 120R | open | close if A30 to A31 on the stock MCM reads about 124 ohm |
| F-CAN transmit | open (listen only) | close only once a capture proves which F-CAN messages are needed |

## Before ordering

1. **Header pin numbers.** Worked out from solder-side photos of the donor MCM, not measured [I]. With the donor MCM unpowered, check that A4 goes
   to its ground plane, and that A8/A9 and A30/A31 go to the two CAN circuits.
2. **F-CAN termination.** Resistance from A30 to A31 on the unplugged MCM.
3. **Header fit.** Holes are 1.3 mm. Measure the diagonal of a header pin.
4. **Coil currents.** The coil supply switch and fuse are sized for 3 A in total, and each sense resistor for about 1.5 A. Measure all three coils' resistance.
5. **Buzzer and lamp.** Low side, 2N7002: up to about 200 mA each.
6. **Honda relays 1 and 2.** Confirm on the car what each one powers.
7. **Placement preview.** Check rotations in JLC's viewer. LCSC stock changes daily.

Never plug the car's own B connector (resolver) into this board. Sockets B and C take new looms made from the donor's plugs.

## Rebuild

Needs KiCad 7 and Freerouting 1.9.0.

```
cd generator
FREEROUTING_JAR=/path/freerouting-1.9.0.jar /usr/bin/python3 build.py check sch route finish
```

`finish` fails on any open connection, netlist difference or design-rule error.
