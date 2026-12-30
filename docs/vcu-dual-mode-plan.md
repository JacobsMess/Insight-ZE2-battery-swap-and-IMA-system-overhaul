# Dual-mode VCU board: draft pin map and cost (fork of v0.2)

> **Superseded.** This is the first draft. The board has since been drawn: use [`boards/vcu-dual`](../boards/vcu-dual/README.md) for pins, parts and firmware.

30 December 2026. Draft for a decision, nothing drawn. [V] = checked against a source, [I] = inferred.

One board runs either the Yaris inverter, or an OI mini mainboard driving Honda's MPI. The car's own A, B and C plugs keep every original wire on its
original function. New functions use empty positions on plug A only.

**Pin numbers here follow the Insight manual, not the numbers moulded on the plugs**, which run the other way along each row. A5 is moulded 5, A10 to A21 are
moulded 31 minus the pin, A22 to A31 are 53 minus the pin. The full table is in boards/vcu/README.md.

## Plug B and C: Honda functions only

| Pins | Goes to |
|---|---|
| B1, B2, B8, B9, B17, B18 | resolver, to the OI mini header |
| B6, B14 | precharge and main contactor, switched on the 12 V side (v0.2 switches the ground side) |
| B15 | contactor ground |
| B12, B5 | battery current sensor, fine and normal. With the Yaris inverter, B12 reads the DC-DC current sensor |
| B24, B10 | that sensor's 5 V and ground |
| B20, B21, B13, B19 | temperature sensors and ground. With the Yaris inverter, B20 and B21 read the coolant sensors |
| B7 | not connected |
| C6, C7, C14, C15, C21, C22 | gate drives, through a buffer the VCU can switch off |
| C2, C9 | U and V current, to the OI mini header. C17 (W) isn't needed |
| C1, C8, C16 and C3, C11, C19 | current sensor 5 V and grounds |
| C20 | MPI serial, to the VCU, with a pull-up on the board |

With the Yaris inverter, plug C stays unplugged. The Captur coils have no diodes, so 12 V-side switching suits them too, with Captur pin 7 to B15.

## Plug A

Original wires unchanged: A1 to A4, A6 to A9, A25 and A26 (DC-DC serial, now connected to the VCU), A28, A30, A31.

| New wire | Function | | New wire | Function |
|---|---|---|---|---|
| A5 | inverter 12 V | | A18 | Captur 12 V |
| A11 | ground | | A19 | 12 V out to crash switch and e-stop |
| A13 | interlock return | | A20, A21 | private CAN high, low |
| A15 | interlock out | | A22, A24 | ground |
| A16 | Yaris DC-DC enable | | A23 | return from crash switch and e-stop |
| A17 | Yaris DC-DC voltage | | A27 | pump PWM |

That is 14 new wires. In moulded numbers: 5, 20, 18, 16, 15, 14, 13, 12, 11, 10, 31, 30, 29 and 26. A10, A12, A14 and A29 stay empty as spacing round the two safety returns and F-CAN.
Everything v0.2 needs fits, including the DC-DC current sensor and both coolant sensors. The brake switch comes from CAN. The two spare outputs and two spare
inputs go, because their processor pins are needed for the MPI side.

## Packs

| Pack | Contactors | Current and temperature | Cell or block voltages |
|---|---|---|---|
| Captur | B6, B14, B15 re-joined at the pack end | Captur BMS over CAN | Captur BMS over CAN |
| Stock NiMH | original wires | original wires: current on B5 and B12, temperatures on B13, B20, B21 | plug E, through the block monitor below |

### Block monitor for the stock pack

Plug E carries nine battery taps and no temperature sensors [V, Insight manual].

| Block | 1 | 2 | 3 | 4 | service switch | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| Between | E22, E10 | E10, E11 | E11, E1 | E1, E2 | E2, E18 | E18, E19 | E19, E8 | E8, E9 |

- **How:** resistor dividers from each tap into a small processor on the battery side. It sends readings to the VCU through an isolator, and gets power through an
  isolated 5 V converter. Battery side and 12 V side share no connection.
- **Accuracy:** about 0.1 to 0.2 V a block after one calibration against a meter [I]. Enough to spot a weak block. No balancing.
- **Where:** in the corner behind socket E, about 47 x 30 mm, with the OI mini behind it [I, to be proven in layout]. At least 6 mm clear between battery side and 12 V side.
- **Risk:** up to about 130 V on that corner whenever plug E is in and the pack's service switch is on. v0.2 has no high voltage at all.
- **Left to do:** firmware for state of charge, limits and fan control. The VCU has none of this for NiMH.

| Part | LCSC price |
|---|---|
| STM32G030F6P6 | $0.89 |
| Isolated 5 V converter, B0505S-1W | $0.39 |
| Isolator, pi121U31 | $0.15 |
| Regulator, resistors, capacitors, clamps | about $0.60 [I] |
| **Per board** | **about $2** |

Three new part types add up to about $9 per order in JLC fees. A separate plug-in board would keep high voltage off the VCU, but needs its own board and assembly
order, roughly $20 to $30 more [I].

## Terminals

AMP, all one size [V, seen on the donor plugs]. **None need buying:** the donor B and C plugs are spare in this design and hold 34 terminals with wire attached.
Plug A needs 14. Release one and try it in an empty position on the donor A plug first.

If more are needed, the likely type is TE (AMP) 175180-1, 0.3 to 0.5 mm2, RS 712-1886, 50 for £6.55 + VAT. It is listed for the matching Honda K-series ECU
plugs, and isn't confirmed on these. Compare one with a donor terminal before buying a pack.

## Interlock

- The Captur BMS reports its interlock in DID 901A, 2 = closed [V]. It has to be asked. The firmware reads it every 0.72 s now, and could read it about every 0.1 s.
- J has seen it change on the BMS web page as the interlock connections were made and broken [V].
- Over CAN only, opening a connector no longer clears the hardware latch. The contactors then depend on the BMS, CAN and firmware all working.
- So CAN is the main reading and the two-wire loop stays as an option. It uses parts already on v0.2. If unused, link A15 to A13.

## Honda serial links (A25, A26, C20)

Decoded from the firmware, not yet seen on a wire [I]. Details: [dcdc-mpi-serial-links.md](../analysis/firmware-j-series/dcdc-mpi-serial-links.md).

| Pin | Direction | Stage on the VCU | Processor pin |
|---|---|---|---|
| A26 | to the DC-DC | open drain, no pull-up (the DC-DC has one) | PB3, USART2 transmit |
| A25 | from the DC-DC | pull-up to 12 V, inverting input stage | PB4, USART2 receive |
| C20 | from the MPI | pull-up, inverting input stage that accepts 5 V or 12 V. Start with 5 V until measured | PA10, USART1 receive |

- All three run at 10,417 baud, 8 data bits, even parity, 1 stop.
- The VCU sends the DC-DC its target voltage every 50 ms. Whether it keeps charging without that is unknown, so the transmit line stays.
- C20 carries the MPI's DC-link voltage, temperature and fault bits, at least 6.3 ms apart, and reads up to 270 V.
- **Open:** that is too slow for the OI mini's bus voltage and over-current trip. MPI mode needs a faster bus voltage input. It isn't in the cost below.

## Cost against v0.2

| Item | Extra per board |
|---|---|
| Three more high-side switches (BTS5090, $0.56 each at LCSC) | $1.70 |
| Gate buffer (74HCT244) | about $0.40 [I] |
| Resistors, capacitors, small transistors, less the removed spare drivers | about $0.30 [I] |
| Two 20-way sockets for the OI mini, hand fitted | about $1 [I] |
| Bare board: same outline and layers | none |
| Larger processor | not needed, 6 pins freed and 2 unused ones cover the 8 new signals |
| Block monitor for the stock pack | about $2 |
| **Total** | **about $5 to $6** |

JLC charges about $3 per order for each new "extended" part type. The main additions are types already on v0.2, so allow $0 to $6, plus $9 for the block monitor. These are list prices, not a JLC
quote, and leave out the OI mini, VAT and shipping.

## Checks before building it

1. The MPI's safe voltage. It's proven to about 170 V and the 68S Captur pack is about 240 V.
2. MPI gate input type (measurement 3 in docs/measurements.md). The buffer assumes 5 V push-pull.
3. With the Yaris inverter, the resolver wires still arrive on plug B, so they need a short link from the OI mini header to the inverter board.

Sources: [CR-Z manual](https://jdmfsm.info/Auto/Japan/Honda/CR-Z/ZF1%20CR-Z%20(2011-2012)/2011-2012%20CR-Z%20ZF1%20Service%20Manual%20USDM/04b%20IMA%20Hybrid%20System.pdf),
[RS 175180-1](http://uk.rs-online.com/web/p/pcb-connector-contacts/7121886/),
[Insight manual, plugs A](https://charm.li/Honda/2012/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/U%20Code%20Charts/U1221/DTC%20Troubleshooting/) and [B and E](https://charm.li/Honda/2012/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P1575/DTC%20Troubleshooting/), [Honda ECU connectors](https://github.com/rusefi/rusefi/wiki/OEM-connectors),
[BTS5090](https://www.lcsc.com/product-detail/C534811.html).
