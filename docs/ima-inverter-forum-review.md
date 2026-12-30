# IMA inverter forum files: what they settle

30 December 2026. Review of J's 11 PDFs, text and photos, checked against Honda's 2012 Insight manual and our firmware work. Readings from J's own parts, the spare CR-Z MPI and MCM, are marked as J's.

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
| 68S | 286 V | trips at about 3.5 V per cell | far over | needs the MPI trip raised, proof of the capacitor rating, and another DC-DC |

The trip can probably be raised rather than removed: see [Raising the voltage trip](#raising-the-voltage-trip-plan-only). That keeps the MPI's own overvoltage protection.

## Raising the voltage trip (plan only)

J is considering the stock MPI on the 68S pack (30 December). Nothing has been changed or tested, and J hasn't agreed to change any parts.

### The sensing circuit

![Voltage sensing on the spare CR-Z MPI](images/mpi-voltage-sensing-marked.jpg)

Five 100 kOhm resistors and one 13 kOhm in series across the DC link (yellow box; pink circle = 13 kOhm end). J measured 0.3 and 0.4 ohm from the ends to the two HV terminals, 13 kOhm on the small one and 89 kOhm on each large one in circuit (M). The 13 k / 100 k junction goes under the board to an 8-pin chip, then probably to the processor (I).

It isn't proven that the trip uses this chain. It is the only DC-link divider visible in the photos.

**Shock risk:** this whole corner is at pack voltage when the pack is connected. The 513 kOhm chain is also the only discharge path seen, so the capacitor could stay dangerous for tens of minutes. Discharge it through a resistor and measure under 5 V every time.

### Best change: one resistor added, none removed

Solder **33 kOhm across the 13 kOhm**. Scale = (500 + Rb) / Rb against the stock 39.5, where Rb is the bottom resistance.

| Change | Scale | Trip, if stock is 240 V | C20 tops out at | 285 V pack reads |
|---|---|---|---|---|
| one 100 k to 200 k | 1.19 | 287 V, too close | 323 V | 239 V |
| 39 k across the 13 k | 1.32 | 318 V | 358 V | 215 V |
| **33 k across the 13 k** | **1.38** | **332 V** | **374 V** | **206 V** |
| two 100 k to 200 k | 1.39 | 334 V | 375 V | 205 V |
| three 100 k to 200 k | 1.59 | 380 V, little margin | 428 V | 180 V |

The 33 k does the same job as two 200 k parts, and is better:

- It sits on the low-voltage end, so it needs no voltage rating and any small 1 % part will do. A 200 k part would carry 80 V at 285 V and 126 V at 450 V.
- **If it falls off, the trip drops back to about 240 V.** If a 200 k joint fails, the MPI reads zero and loses its protection.
- Nothing has to be desoldered, and it can be undone.

The original 100 k parts then carry about 56 V and 31 mW each at 285 V, up from about 47 V at 240 V.

**One uncertainty:** the chain alone would give 6.8 V at C20's 270 V limit, too much for a 5 V converter, so the 8-pin chip must scale it down. If that chip loads the junction, 33 k gives less than 1.38, perhaps 1.29. Step 4 measures it. Aim for 1.35 to 1.42.

### Does the rest of the maths hold?

- **The 10 V offset scales too.** Honda's formula is `raw x 0.254 + 10`. Everything after the junction sees only the junction voltage, so real volts = scale x the whole C20 figure, or about `raw x 0.351 + 13.8` at 1.38.
- **Low-voltage cut-out:** none is known inside the MPI. If one exists, it moves up by the same ratio. A 68S pack at 200 to 285 V would read 145 to 206 V, above the stock pack's normal range, so it shouldn't trip.
- **Honda's own voltage checks** are in the MCM, which this build replaces. Our controller has to apply the scale. A stock MCM would misread the voltage.

### Why 332 V

- It must clear 285 V at full charge, and about 310 V if the contactors open at high engine speed ([plan](vcu-yaris-project.md)).
- It must stay well under the part ratings below, including switching spikes.
- Honda's engineers say they halved this unit's capacitor partly by speeding up overvoltage detection (D1). So the trip is part of the design, and shouldn't be bypassed.
- The trip only turns the transistors off. Above about 4,000 rpm the motor still charges the DC link through the diodes.

### Part ratings: the open question

| Part | Evidence | What would settle it |
|---|---|---|
| Transistors | The two likely modules are both 300 A. CT300DJH060: 600 V, and **500 V maximum on the DC link including spikes** (D2, a tentative 2011 datasheet read through a text extract). CT300DJG060: 650 V (F3). Honda's paper describes the same bonding method but gives no rating (D1) | the module marking |
| Capacitor | 450 V is one person's claim (C). J's says only "Panasonic SH Film Capacitor". Panasonic's hybrid car parts span 200 to 750 V (D3), so the maker's name proves nothing | a marking or part number from someone who has removed one |

Ask Ryclanmoto for photos of both. **Don't connect a 68S pack until the capacitor rating is known.** A low-voltage test can't show it.

### Staged test

Steps 1 to 4 stay under 60 V and need no pack: a 12 V supply, 9 V batteries, a meter and an ESP32 to read C20 (10,417 baud, 8E1, 4.7 kOhm pull-up to 3.3 V). Keep the pack disconnected throughout.

| Step | Do | Pass |
|---|---|---|
| 1. Polarity and capacitance | Diode test across the HV terminals: it reads a diode drop only with red on negative. Confirm the 13 k end is negative. Then charge the link from 9 V through 10 k and time it to 5.7 V. Seconds / 10,000 = farads | 13 k end is negative. The capacitance sizes the precharge and discharge resistors |
| 2. Stock scale | MPI on 12 V. Put 18, 36, then 54 V (9 V batteries in series, through 1 k) on the link. Compare a meter with C20 | C20 within about 2 V. This also proves the decode |
| 3. Stock trip, simulated | Link at 18 V. Hold one top gate on (pin 2 at 5 V) with 10 k from U to negative, so U reads about 18 V. Feed the 13 k / 100 k junction from a 9 V battery and a 1 k pot, through 1 k. Its minus goes to HV negative, not 12 V ground. Raise it slowly with the MPI powered, **never above 7 V at the junction** | U drops to 0 near 6.1 V at the junction. Note the C20 figure: that is the real trip, replacing the forum's 240 V |
| 4. Fit the 33 k, repeat 2 and 3 | Scale = meter / C20 | Scale 1.35 to 1.42. Trips at the same C20 figure as step 3 |
| 5. Pack voltage | Only once the capacitor rating is known. Needs its own written procedure: DC fuse, precharge, discharge resistor, gates off, no motor, nobody touching it | C20 x scale agrees with the BMS |

- **Real trip = step 3's C20 figure x step 4's scale.** Go ahead only if that is 320 to 345 V.
- If step 3 doesn't trip by 7 V, the trip isn't on this divider. Stop there, and don't fit the 33 k.
- Never turn on a top and bottom gate of the same phase together. Cycle the 12 V after a trip, as it may latch.

### Still needed even if this works

Another DC-DC, as Honda's is reported to stop at 155 V (C).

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
3. **MPI ratings:** the transistor marking and a capacitor rating are still needed. Neither shows from the top, and J can't reach the underside.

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
| D1 | [Development of Power Control Unit for 2009 Model Year INSIGHT](https://global.honda/en/technical-review/PDF/021-1/21-1_90e.pdf), Honda R&D, p97-100. Read through a summarising tool, not in full |
| D2 | [CT300DJH060 datasheet](https://dtsheet.com/doc/1406914/t-pm-j-series-ct300djh060-data), Mitsubishi, April 2011, marked tentative |
| D3 | [Panasonic film capacitors for hybrid cars](https://tech.panasonic.com/jp/phd/pdf/technology-journal/v5703/p0205.pdf), 2011 |

Page numbers are PDF pages. Manual: [P1440, 2012 Insight](https://charm.li/Honda/2012/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P1440/DTC%20Troubleshooting/).
