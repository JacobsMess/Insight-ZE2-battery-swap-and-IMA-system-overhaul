# IMA inverter forum files: what they settle

30 December 2026. Review of J's 11 PDFs, text and photos, checked against Honda's 2012 Insight manual and our firmware work. The only readings from J's own parts are the gate line ones, on the spare CR-Z MPI and MCM.

**Labels:** **H** = Honda manual or firmware. **D** = manufacturer document. **M** = someone measured or drove it. **C** = one person's claim. **I** = our inference.

## Two different inverters

Most of the good results online are from the wrong inverter for us.

| | Civic hybrid gen 2 (1B100-RMX, 1B300-RMX) | Insight ZE2, CR-Z, Fit/Jazz (Insight: 1B210-RBJ) |
|---|---|---|
| Control logic | inside the inverter | in the MCM, the MPI only takes gate signals |
| Current sensors | built in | separate unit |
| Overvoltage shut-off | none (C) | about 240 V (C) |
| DC-link capacitor | 600 V (C) | 450 V (C) |
| Proven by users | 250 V / 40+ kW in a 1,500 kg car, later 507 V and 78 kW peak (M, one user) | **no driving result in these files** |

Lebowski, Romale, arber333, Mouse and the Chaz Fisher paper all used the Civic unit. Their voltages, pull-ups and wiring don't carry over.

## Insight / CR-Z MPI

| Finding | Source | Kind |
|---|---|---|
| Shuts off above about 240 V. Also happens without the serial line, so it's inside the MPI, not the MCM | F1 p14, p19 | C |
| Some people have removed it, "rather by soldering". The method is not given anywhere in the files | F1 p14, p19 | C |
| Runs with C20 (IPUA) disconnected. IPUA is the MPI's serial transmit line. Agrees with our firmware decode | F1 p14 | C, H |
| 12-pin plug: 2/3/4 = UH/VH/WH, 5 = IPUA, 7 = ground, 8/9/10 = UL/VL/WL, 12 = 12 V. Forum photo, Honda diagram and our C pin map all agree | F1 p9, p13 | H, M |
| Sensor plug: 1-3 ground, 4-6 output, 7-9 supply. Agrees with the Honda diagram | F1 p9, p12 | H, M |
| Honda's DC-DC works from 70 to 155 V. The Civic's is quoted as 90-220 V in one post and 220 V in another | F2 p1-2 | C |
| Continuous power: not covered for this unit | - | - |

### IGBT rating

F1 names Mitsubishi CT300DJG060. The Mitsubishi release (F3) rates it **650 V / 300 A**, not 600 V. But samples only started in **February 2015**, so it can't be what a 2010 Insight left the factory with. An early unit may use the older CT300DJH060 from the same release (I). Read the marking before relying on either.

300 A peak is about 212 A RMS, or roughly 110 Nm on our motor model. The transistors cap the torque there even with a stiffer pack.

### Gate signals

- **Active high, idle low.** Honda's diagram draws the six MCM outputs as transistors from a supply rail (F1 p9, H). The manual expects about 10 kOhm from each gate pin to ground with the MPI unplugged (P1440 step 24, H), so the MCM holds them low.
- **Not open-collector with a pull-up.** That would idle high, which would most likely command the gates on (I).
- **Most likely 5 V push-pull (I).** On the spare MCM, 30 December, J traced C22 through 220 ohm to a 20-pin logic buffer, with clamp diodes to the buffer's supply and to ground (C3, which also reaches A4) (M). The supply reaches no connector pin, so it isn't the 12 V feed directly, and a logic buffer on 12 V is unlikely. The chip marking hasn't been read, so 3.3 V isn't excluded either.
- **MPI input load.** Six large 2.2 kOhm resistors sit beside the gate pins on the MPI board (F1 p13), as loads to ground. J measured 2.13 kOhm from 12P pin 2 (UH) to pin 7 (ground) on the spare CR-Z MPI, 30 December (M). That fits a source-driven, active-high input. At 5 V the load is about 2.1 mA through the 220 ohm, leaving about 4.5 V at the MPI.
- **No fault wire.** Short circuit and overheating are only reported on C20.
- **Dead time:** nothing for this unit. Civic users run 2.5 us (Lebowski) or OpenInverter `deadtime` 160, about 2.7 us at 72 MHz (I).

### Current sensors

- Honda's firmware uses 0.226 A per 12-bit count, about **5.4 mV/A** if the ADC reference is 5 V (I).
- The Civic sensors are quoted at 5.8 mV/A, measured nearer 6.1, 2.48 V at zero, good to about 330-350 A (F5 p20, F4 p4).
- Romale's OpenInverter gain is 4.1 for the Civic. Scaling by sensor alone gives about 3.8 for ours, if the board's input divider is the same (I).

## What it means for the pack

| Pack | Full charge | MPI trip, about 240 V | Honda DC-DC, 155 V | Result |
|---|---|---|---|---|
| 34S2P | 143 V | clear | clear | works on paper with Honda's parts |
| 68S | 286 V | trips at about 3.5 V per cell | far over | needs an undisclosed MPI modification and another DC-DC |

If the trip were removed, the 450 V capacitor (C) becomes the next limit and nothing in the MPI would switch the gates off on overvoltage. The controller would have to do it.

## Failures reported (all Civic)

- arber333, 360 V, August 2026: stopped after a few seconds until the main chip was removed, then the IGBTs blew during motor measurement (F6 p7). kiwifiat put the motor not running down to settings and also said to recheck the gate wiring (F7 p8, p11).
- **Top and bottom gates are swapped in Tom de Bree's widely copied guide.** kiwifiat blew an inverter finding out (F7 p8). The Chaz Fisher paper uses the same labels: pin 6 bottom, pin 8 top (F4 p3). This doesn't affect our plug, where Honda names each wire.
- Romale never removed the main chip and had no trouble (F6 p1, p8).
- Hall current sensor offsets drift, so repeated calibration chases a moving target (F5 p24, F7 p11). Use twisted, shielded sensor wires.

## Not relevant to our MPI

Mouse's decoded serial link (F8 p2-4) is 50,000 baud and internal to the Civic unit. Ours is 10,417 baud with different frames.

## Checks this adds, on the donor, unpowered, service plug out

1. **Traced, 30 December:** C22 comes from a logic buffer on an internal rail. To confirm 5 V, read the 20-pin chip's marking, or power the MCM from 12 V and measure the buffer's supply pin.
2. **Done, 30 December.** MPI 12P pin 2 to pin 7: 2.13 kOhm, against about 2.2 expected. The other five gate pins (3, 4, 8, 9, 10) haven't been measured.
3. **MPI:** if the lid is ever off, photograph the IGBT markings and both sides of the board. That is the way to find the voltage trip.

## Sources

| | File |
|---|---|
| F1 | The honda insight IMA inverter, page 1 (openinverter.org t=6104) |
| F2 | Same thread, page 2 |
| F3 | 0212-c, Mitsubishi Electric release 2902, 12 February 2015 |
| F4 | Honda_IMA_Rev_Eng, Chaz Fisher, October 2020 |
| F5 | Yet another Lebowski + Honda IMA inverter, page 1 (Endless Sphere 119952) |
| F6 | Honda ima and his abilities, page 3 (openinverter.org t=3545). Pages 1 and 2 have the 250 V results |
| F7 | Yet another Lebowski, page 3. Page 2 has a "works up to 250 V, 30 kW" claim that doesn't say which inverter |
| F8 | Honda IMA inverter hacking (openinverter.org t=1495) |

Page numbers are PDF pages. Manual: [P1440, 2012 Insight](https://charm.li/Honda/2012/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P1440/DTC%20Troubleshooting/).
