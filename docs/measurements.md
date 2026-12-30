# Measurements before the swap

A donor IPU (a CR-Z unit, believed to share the ZE2's NiMH IMA hardware) lets most of these be done on the bench.
The car keeps its own MCM until swap day, and the donor's MCM supplies the harness connectors.

**First, check the donor matches the car.** Compare the MCM/PCU part-number labels, and check the donor MCM's
connectors against the ETM: A 31-pin grey, B 24-pin white, C 22-pin black, E 31-pin white. If the part numbers
differ, take the board dimensions (item 1) from the car's MCM instead.

**Kit:** multimeter, calipers, flatbed scanner, T-pins or sewing needles for back-probing, a 12 V bench supply, and a
cheap 8-channel USB logic analyser with PulseView. Feed every 12 V signal to the analyser through a 10 k / 4.7 k
divider (12 V becomes about 3.8 V) and connect its ground to chassis.

**HV safety on the donor:** pull the service plug and check the MPI's DC link has fallen below 5 V before touching
anything. Everything on the car is low-voltage back-probing.

The last column says which board it affects: **S** the spoof board, **R** the MCM replacement board.

## Bench, donor unpowered

| # | Measure | How | Decides | Board |
|---|---|---|---|---|
| 1 | MCM PCB outline, mounting holes, connector positions | Scan at 600 dpi with a steel rule in the frame; import into KiCad as a 1:1 reference image and trace it | Outline, holes, connector placement | R |
| 2 | Header pitch, row spacing, pin diameter, board thickness, height under the lid | Calipers. Pitch = distance across 10 pins / 9. Note pin 1 against the ETM connector views | Real connector footprints; component height under the lid (tallest parts ~8 mm: the 12.5 mm inductor and 47 uF capacitor) | R |
| 3 | MPI gate inputs (C22, C15, C7, C21, C6, C14) | Diode test from each gate pin to the MPI's 12 V-side ground, both directions | ~1.0-1.3 V one way: optocoupler LED, keep push-pull. Kilohms both ways: logic input. **Read 30 Dec:** 2.13 kOhm to ground at the MPI, and the MCM drives it from a logic buffer through 220 ohm, so push-pull, most likely 5 V ([why](ima-inverter-forum-review.md#gate-signals)) | R |
| 4 | Contactor coils (main, precharge) | Resistance; diode test for a built-in suppression diode | Coil current (13.5 V / R) against the high-side switch rating | S, R |
| 5 | IG hold relay coils 1 and 2 | Resistance | Low-side driver sizing (2N7002 fine to ~200 mA) | R |
| 6 | NFAN (B7) | Continuity: trace it in the donor harness | Whether B7 needs connecting | R |

## Bench, donor MPI on 12 V

| # | Measure | How | Decides | Board |
|---|---|---|---|---|
| 7 | Phase current sensors | 5 V on VCCIU/V/W, ground SGIU/V/W, read IUPH/IVPH/IWPH at zero current | Confirms the ~2.5 V zero the dividers assume | R |

## Car, key off, MCM unplugged

| # | Measure | How | Decides | Board |
|---|---|---|---|---|
| 8 | Resolver windings | Resistance B1-B2, B8-B9, B17-B18 and the cross pairs (B8-B17 etc.) | Which S pins form each winding: which 0 ohm links to fit | R |
| 9 | CAN with the MCM unplugged | Logger, both buses, key on (see [TODO](../TODO.md)) | F-CAN frames to emulate; who sends what on IMA-CAN | R, ZV |

## Car running, stock MCM fitted (back-probing)

| # | Measure | How | Decides | Board |
|---|---|---|---|---|
| 10 | CNT (B14), PRE (B6) | Analyser through dividers over a key-on, or a meter to ground | High-side or low-side drive; precharge timing | R |
| 11 | Gate idle level | Meter on two gate pins with the IMA idle | Pull-up or pull-down fit; OI `pwmpol` | R |
| 12 | IPUA (C20) | Meter for the idle level, then the analyser during assist and regen; PulseView's UART decoder finds the baud rate | Whether IPUA can supply the DC-link voltage | R |
| 13 | SCIMD/SCIDM (A26/A25) | Analyser, two channels, key-on, drive, key-off | DC-DC emulation firmware | R |
| 14 | Resolver excitation (B1-B2) | Meter on AC volts plus Hz | OI resolver settings | R |
| 15 | IGHLD/IGHLD2 (A7/A6) | Meter at key-off: how long they stay low | Run-on timing | R |

Items 1-4 and 8 are the only ones that could force a board change; the rest set jumpers and firmware.
