# ZE2 Insight MCU identification: MCM, PCM and CVT (12 Dec 2026)

How each chip was identified:
- **Photo:** marking read from J's MCM board photos (9 Dec, CR-Z RTW-G02 board, same as ZE2 NiMH IMA).
- **Firmware:** from the decrypted RWDs in `rwd-library/`: flash size from RWD start + length, ISA and endianness from disassembly, and RAM size from the spread of RAM-address literals.
- **Web:** tuning-tool ECU lists and Renesas product pages.

## Summary table

| Module | Honda HW / SW part | MCU marking | Core | Flash / RAM | Clock | Evidence | Confidence |
|---|---|---|---|---|---|---|---|
| **MCM: BECM** (battery ECU) | 1K101-RBJ (NiMH) | `M32R/ECU M32176F3TFP 103C109 U0` | Renesas M32R/ECU (M32R-FPU), big-endian | 384 KB / 24 KB | 10.000 MHz KSS crystal; 40 MHz core max | Photo. RWD 0x10000+0x50000 = 0x60000 = **384 KB**, exact match. Disassembles as M32R BE | **Confirmed** |
| **MCM: DMCM** (motor ECU) | 1K001-RBJ | `D70F3414(A2) PG2 1106EX407` | NEC/Renesas **V850E/PG2** (V850E1 core), little-endian | **496 KB** / 32 KB | 8.000 MHz KSS 115F crystal (read on photo); 64 MHz max | Photo ("PG2" is printed on the chip). Renesas V850 selection guide: µPD70F3414 = V850E/PG2, 496 KB flash, 32 KB RAM. RWD 0x10000+0x6C000 = 0x7C000 = **496 KB**, exact match | **Confirmed** |
| MCM: resolver-to-digital | n/a | `TAMAGAWA AU6802N1 13A3P8J JAPAN` | Dedicated RDC | n/a | 20.000 MHz crystal | Photo | Confirmed |
| MCM: HV-side helper | n/a | `0102N2T` (48-pin, custom) | Unknown (likely a masked or custom MCU) | n/a | ~4 MHz resonator | Photo. Sends 25-byte frames into BECM SIO0 (firmware) | Marking confirmed, core unknown |
| **PCM** (engine), ZE2 J5x0/J6x0 and 3xxx/4xxx/E7x0 lines (**J's car**, and the eBay 37820-RBJ-E76 bench unit) | 37820-RBJ, SW 37805-RBJ, diag 0x11 | Renesas **SH7058** (expected `HD64F7058…` or `R5F7058…`; exact suffix not yet photographed) | SH-2E (SH-2 + FPU), big-endian | **1 MB** / **48 KB** | 80 MHz max; crystal not yet seen | RWD 0x8000+0xF8000 = 1 MB. Disassembles as SH-2E BE (capstone). RAM literals sit only in `FFFF0000–FFFFBFFF` = 48 KB, which is SH7058's exact RAM map. Peripheral I/O at `FFFFE400–FFFFF8xx`. ecutools lists "Insight 37820-RBJ-L5X: SH7058, 1024 KB". Autotuner lists Keihin Honda as SH7058/SH72543 | **High** |
| **PCM** (engine), ZE2 early 0x0/1x0 line (A030, A120, D020/40, E040, E130, J040, L030–L130, N120, P120/130, Q120, T030) | 37820-RBJ (other HW), diag **0x0E** | Renesas **SH72543** (SH7254R group, `R5F72543R…`; not photographed) | SH-2A (+FPU), big-endian | **2 MB** / **128 KB** | 200 MHz max | RWD 0x10000+0x1F0000 = 2 MB. RAM literals at `FFF80000–FFF99xxx`, which fits SH7254R's 128 KB RAM (`FFF80000–FFF9FFFF`). Peripherals at `FFFE0000+`, which is the SH-2A layout. Renesas: R5F72543 = 2048 KB flash, 128 KB RAM. Autotuner lists SH72543 for Keihin Honda | **Medium-high** (only the 2 MB variant fits) |
| **CVT** (transmission CPU) | SW 37806-RBJ, diag 0x1D | Renesas **SH7055** / SH7055S (expected `HD64F7055…`; not photographed) | SH-2E, big-endian | **512 KB** / **32 KB** | 40 MHz max | Every 37806 RWD (ZE2, CR-Z, HCH2, Jazz/Fit hybrid, Freed) is 0x8000+0x78000 = 512 KB. RAM literals sit only in `FFFF6000–FFFFDFFF` = 32 KB, SH7055's exact RAM map. ecutools lists "AT-CVT 37806-RBJ-L5X: SH7055, 512 KB" | **High** |
| BECM, lithium CR-Z (not ZE2) | 1K101-RTW A2x0/A7x0, RTZ | Not photographed | V850 family, little-endian | 512 KB image | n/a | Firmware only (`analysis/ima-firmware/firmware-comparison.md`) | Medium |

### Is the CVT a separate box?
The CVT CPU has its own diag address (0x1D vs 0x11) and its own 512 KB image, so it is a **separate MCU**.

It is **probably inside the same 37820 PCM housing** (two CPUs in one box), which is Honda's usual layout for CVT and AT cars of this era. This is not proven: confirm when the bench PCM is opened.

## Sister cars (from the RWD library, same method)

| Car | PCM (37805) | CVT (37806) |
|---|---|---|
| CR-Z RTW (NiMH, early) | SH7058 1 MB | SH7055 512 KB |
| CR-Z RTW A2x0/A8x0, RTZ (later CR-Z) | SH72543 2 MB | SH7055 512 KB |
| Jazz/Fit hybrid RE0 (GP1), E7x0/H5x0/J5x0–J6x0/N7x0 | SH7058 1 MB | SH7055 512 KB |
| Jazz/Fit hybrid RE0 J0x0–J2x0 | SH72543 2 MB | n/a |
| Fit Shuttle / Freed hybrid RD2, R8K | SH7058 1 MB | SH7055 512 KB |
| Civic Hybrid FD3 (RMX, HCH2) | SH7058 1 MB | SH7055 512 KB |
| Civic Hybrid 2012-15 (RW0), ILX Hybrid (R9C) | SH72543 2 MB | n/a |

The IMA MCM pairing (V850E/PG2 DMCM + M32176 BECM + AU6802N1 RDC) is confirmed only for ZE2/CR-Z NiMH. All NiMH BECM images are 384 KB M32R, so the same M32176F3 is expected across that family.

## Other ICs

- **On the MCM:** the SO-8 and TSSOP-20 parts near the BECM and DMCM (likely CAN transceivers, an EEPROM, isolators and a buffer) are under conformal coating. Their markings are **unreadable** in the 9 Dec photos. No CAN transceiver or EEPROM part number is confirmed.
- **On the PCM:** nothing photographed yet.

## What would close the gaps

1. **Bench PCM (37820-RBJ-E76):** photograph both MCU markings (big QFP = SH7058, smaller one = SH7055), the crystals, the 8-pin EEPROM and the CAN transceiver. This also settles whether the CVT CPU is in the same box.
2. **MCM:** take 1:1 macro photos of the SO-8 parts next to the BECM and the TSSOP-20 by the V850, lit at a low angle. Optionally, clean the coating spot with IPA first.
3. **The F181 read on J's car** confirms which PCM family (1 MB SH7058 vs 2 MB SH72543) the car has. The memory notes say J5x0, so SH7058.

## Sources

- ecutools.eu, Honda Keihin SH7058 CAN module list (Insight 37820-RBJ-L5X SH7058 1024 KB; AT-CVT 37806-RBJ-L5X SH7055 512 KB): https://ecutools.eu/chip-tuning/ecuflash-tool/module-honda-ecu-keihin-mcu-sh7058-can-bus/
- Autotuner, Honda/Acura Keihin SH7058 / SH72543 / TC1782 / TC275 support: https://us.autotuner.com/blogs/news/honda-acura-keihin-ecus-sh7058-sh72543-tc1782-and-tc275-now-on-the-tool
- Renesas SH7254R group (R5F72543: 2048 KB flash, 128 KB RAM, 200 MHz): https://www.renesas.com/en/products/sh7254r
- Renesas V850 MCU selection guide 2012.09 (µPD70F3414 = V850E/PG2, 496 KB / 32 KB): https://www.renesas.com/en/document/bro/renesas-mpus-mcus-v850-mcu-selection-guide?r=1055531
- Renesas M32176F3TFP (384 KB flash, 24 KB RAM, 40 MHz, 144-LQFP): https://www.renesas.com/en/products/32176/part-details/m32176f3tfp-u0j
