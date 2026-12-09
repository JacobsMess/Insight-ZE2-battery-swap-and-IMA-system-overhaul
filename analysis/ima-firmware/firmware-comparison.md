# Honda IMA firmware comparison

Analysis of the 18 update files supplied in CRZ-lithium, CRZ-nimh and Insight. The uploads contain RAR v5 archives. All 18 containers passed their archive and container checks, and all 18 decoded payloads match their header verification numbers using the appropriate checksum byte order. All images start at address `0x10000`. Addresses below are firmware addresses. Subtract `0x10000` for offsets in the extracted binary.

For the current target list and subsequent road correlation, see the [research index](README.md).

## Findings

- **The NiMH battery programs and the lithium battery programs use different instruction sets.** The tested NiMH IMA Battery images decode as big-endian M32R. The lithium IMA Battery images decode as little-endian V850-family code. All supplied IMA Motor images also decode as little-endian V850-family code. The J120 motor image uses big-endian words for its checksum despite its little-endian instruction encoding.
- **The uploaded JDM Insight Battery J550 header explicitly lists J530, J540 and J550.** The JDM Insight Motor J540 header explicitly lists J510, J520, J530 and J540 for the motor program. Read the two complete Program IDs independently to establish which branches your car has. Motor J540 and Battery J540 refer to different programs.
- **Insight J550 and US Insight A550 differ by 16 bytes in their decoded 327,680-byte images.** The battery-control map and reader routines identified below are identical between them. The differences are at `0x147C0–0x14937` and `0x15523–0x15528`.
- **Insight J550 and 2012 NiMH CR-Z CVT A540 share a substantial common code layout.** Only 409 bytes differ in their decoded 327,680-byte images. A temperature and likely SOC table uses the same addresses, axes and lookup code, with vehicle-specific values.
- **Same-year manual/CVT battery program revisions are much closer than the cross-chemistry revisions.** NiMH A120/A620 differ by 7 bytes, NiMH A040/A540 by 8, and lithium A230/A730 by 11. The lithium motor manual/CVT pair A220/A720 differs by 140 bytes, including changes in a signed table at `0x1A17C–0x1A236` and an increasing axis at `0x1A2B2–0x1A2CB`. The latter looks like a speed axis from its values. Its physical input and the table output are unverified.

## NiMH two-dimensional map

This map has 8 rows and 16 columns of signed 16-bit values. The descriptor at `0x103A8` points to `0x11440`, `0x114A0` and `0x1113E`. In both A540 and J550, routine `0x23C34` calls the lookup at `0x5ED9C`, including the descriptor loads at `0x23C78` and `0x23CC4`. It also evaluates the map at a fixed second-axis value of 2500. Callers apply additional conditions and write derived values to RAM locations including `0x8047B0`, `0x8047B2` and `0x8047B4`.

- **First axis, likely battery temperature in tenths of a degree Celsius.** Raw values `-400, -300, -290, -250, -200, -100, -50, 0, 100, 150, 250, 450, 500, 540, 550, 600`.
- **Second axis, strongly consistent with SOC in hundredths of a percentage point.** Raw values `2000, 2200, 2300, 2500, 3000, 3500, 4000, 8000`. The physical axis assignments remain hypotheses until the input producers or live diagnostic signals establish scaling.
- **Output is an internal quantity with unverified units.** These examples compare exactly the same row and columns in both binaries.

| Raw second axis | Raw first axis | Insight J550 map value | NiMH CR-Z A540 map value |
|---:|---:|---:|---:|
| 4000 | -50 | 2600 | 2300 |
| 4000 | 0 | 3700 | 3300 |
| 4000 | 100 | 6000 | 5900 |
| 4000 | 250 | 9500 | 9500 |
| 4000 | 500 | 1200 | 1200 |
| 4000 | 550 | 0 | 0 |

At fixed second-axis value 4000 the map rises through the cold region, levels off, then tapers sharply above raw 450. This is direct evidence of a derating-shaped map. The output values alone do not establish an amp or watt limit, an assist versus regen assignment, or the final commanded torque.

## Cross-chemistry routine traced

Equivalent signed calibration factors feed analogous state-dependent calculations. Loads, branches and scalar operations are confirmed in disassembly. The identity and units of the underlying value are unverified.

| Image | Calibration address | Signed value | Main read site |
|---|---:|---:|---:|
| CR-Z NiMH A120, manual | `0x10D62` | -360 | `0x21450` |
| CR-Z NiMH A620, CVT | `0x10D62` | 0 | `0x21450` |
| CR-Z NiMH A040, manual | `0x10DA8` | -360 | `0x211CC` |
| CR-Z NiMH A540, CVT | `0x10DA8` | 0 | `0x211CC` |
| Insight J550 and A550 | `0x10DA8` | +60 | `0x211CC` |
| CR-Z lithium A230, manual | `0x11B18` | -360 | `0x3CA32` |
| CR-Z lithium A730, CVT | `0x11B18` | 0 | `0x3CA32` |

In A540 and J550 the routine reads a 32-bit value with a separate status byte, branches on status and a latch, and scales using `(10000 + calibration) / 10000` for the values present here. The result is combined with a working value and saved at `0x808004`. The analogous lithium routine uses `gp+24564` and sets status bytes at `gp+13977` and `gp+13976`. As scalar factors, -360, 0 and +60 correspond to 0.964, 1.000 and 1.006. This establishes a variant-dependent correction, not the magnitude of any pack-current or voltage ceiling.

## Lithium CVT-specific accumulator

The lithium battery programs share a routine at `0x43F30–0x440E8`. In the active path, code at `0x44048–0x44096` updates a signed accumulator at `gp+25008`. It floors the result against the signed 32-bit calibration at `0x12B20` and tests the result against the signed 32-bit calibration at `0x12B1C`. The comparison sets the state byte at `gp+15321`. Separate state flags and a signed condition also control entry to this path.

| Calibration | A230 manual | A730 CVT |
|---|---:|---:|
| `0x12B1C`, comparison value | 0 | +15200 |
| `0x12B20`, accumulator floor | 0 | -15200 |

I verified the constants, the arithmetic path and the state-byte write. The accumulator's input and timebase still need to be labelled. In particular, +15200 and -15200 cannot be reported as 152 A, 15.2 kW or voltage thresholds from this routine alone.

## What is established about voltage limits

Honda's 2010 Insight P1575 description specifies a fault when the absolute difference between pack voltage and inverter voltage exceeds 10 V for at least two seconds. This is an independently documented **sensor plausibility check**. An absolute pack-voltage limit or normal charge/assist taper has a different role. I haven't independently labelled the P1575 routine in these binaries, measured the normal overvoltage or undervoltage cut-offs, or proved a final DC-current ceiling. A 144 V CR-Z nominal pack rating also cannot establish a safe voltage range for Insight inverter or DC-DC hardware.

References
- [Honda 2011 CR-Z IMA system and battery output control](https://charm.li/Honda/2011/CR-Z%20L4-1.5L%20Hybrid/Repair%20and%20Diagnosis/Hybrid%20Drive%20Systems/Description%20and%20Operation/)
- [Honda 2010 Insight P1575 advanced diagnostics](https://charm.li/Honda/2010/Insight%20L4-1.3L%20Hybrid/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P1575/Advanced%20Diagnostics/)
- [Honda service bulletin 14-064](https://static.nhtsa.gov/odi/tsbs/2014/MC-10118170-9999.pdf)
- [Honda 2013 CR-Z specifications](https://hondanews.com/en-US/honda-automobiles/releases/release-390491635b5f458fbdac50db8012a01f-2013-honda-cr-z-specifications-features)

## Firmware inventory

The architecture labels were selected by decoding representative instruction sequences and checking pointers. The verification numbers are the values in the file headers, checked against the decoded payloads. The inventory records the original container SHA-256 so that results can be reproduced with the same file.

| Archive | Firmware | Payload bytes | Instruction family | Checksum order | Header verification number |
|---|---|---:|---|---|---|
| CRZ-lithium | `1K001-RTW-A220-M1.rwd` | 442,368 | V850 family LE | little | `12A20728` |
| CRZ-lithium | `1K001-RTW-A720-M1.rwd` | 442,368 | V850 family LE | little | `1A3ADDAE` |
| CRZ-lithium | `1K101-RTW-A230-M1.rwd` | 458,752 | V850 family LE | little | `EF7ADB88` |
| CRZ-lithium | `1K101-RTW-A730-M1.rwd` | 458,752 | V850 family LE | little | `DE38EECA` |
| CRZ-nimh | `1K001-RTW-A110-M1.rwd` | 442,368 | V850 family LE | little | `8C16BB76` |
| CRZ-nimh | `1K001-RTW-J120-M1.rwd` | 442,368 | V850 family LE | big | `C3281B62` |
| CRZ-nimh | `1K101-RTW-A040-M1.rwd` | 327,680 | M32R BE | big | `25BA4D0E` |
| CRZ-nimh | `1K101-RTW-A120-M1.rwd` | 327,680 | M32R BE | big | `E2A877C6` |
| CRZ-nimh | `1K101-RTW-A540-M1.rwd` | 327,680 | M32R BE | big | `546E175E` |
| CRZ-nimh | `1K101-RTW-A620-M1.rwd` | 327,680 | M32R BE | big | `6F48E42A` |
| CRZ-nimh | `1K101-RTW-J110-M1.rwd` | 327,680 | M32R BE | big | `30505D52` |
| Insight | `1K001-RBJ-A040-M1.rwd` | 442,368 | V850 family LE | little | `3460B96A` |
| Insight | `1K001-RBJ-A530-M1.rwd` | 442,368 | V850 family LE | little | `1AC6251A` |
| Insight | `1K001-RBJ-J540-M1.rwd` | 442,368 | V850 family LE | little | `20BC350E` |
| Insight | `1K101-RBJ-A060-M1.rwd` | 327,680 | M32R BE | big | `589A59A8` |
| Insight | `1K101-RBJ-A550-M1.rwd` | 327,680 | M32R BE | big | `66B0E452` |
| Insight | `1K101-RBJ-A620-M1.rwd` | 327,680 | M32R BE | big | `84360500` |
| Insight | `1K101-RBJ-J550-M1.rwd` | 327,680 | M32R BE | big | `80EA9A48` |

### Original container SHA-256

```text
35ddc820ef1fa9b1dcfa78082abac7007301b61877d5fcae920502a35bfda9d3  CRZ-lithium/1K001-RTW-A220-M1.rwd
241b52d7ed9a6b12c0bbbacb952fff82b2ba93035c49f87835871a80f5bd5158  CRZ-lithium/1K001-RTW-A720-M1.rwd
6646ff131c6c28949334115f0628b94513ba0ec116876c64202be1d5352ffcdc  CRZ-lithium/1K101-RTW-A230-M1.rwd
23911aeb4f8ef882a9d63e421414aa771d71e5e301f03191dee44e10bd5a427a  CRZ-lithium/1K101-RTW-A730-M1.rwd
063e3a9cf2d8ce40c0a745ac245fb900d3daca228181bf44432dc732c420aea5  CRZ-nimh/1K001-RTW-A110-M1.rwd
63806717448f6b9b1f4c74132b433c03cc2bcde8142659f117f284bc403dbd1d  CRZ-nimh/1K001-RTW-J120-M1.rwd
5c3d9d63822cffc09f9c1e0c76d8984c40e9dd62753ef4a33b31a134762bf509  CRZ-nimh/1K101-RTW-A040-M1.rwd
c5ab0d0eacee61ad013a55d231cdbe12e462a309b0baf395046e04f378eabdec  CRZ-nimh/1K101-RTW-A120-M1.rwd
f03772cdad5be656922bf7ac77f0ef2df376a4eb3175dc3333cf8cec4bca45a2  CRZ-nimh/1K101-RTW-A540-M1.rwd
cb72cc23d56e73933c58409150f5cc79fa8c2440e6b6e62a7937974f6472a87f  CRZ-nimh/1K101-RTW-A620-M1.rwd
552f57f88fa4cd66f663d68c9ab0077fad1747d1faa86b12db36090842f76255  CRZ-nimh/1K101-RTW-J110-M1.rwd
fe475d2679431e156f2afd77bcdd94cb46585dd6bf78d09d52c861ad7451c34f  Insight/1K001-RBJ-A040-M1.rwd
db23b0a8e91bcf69508c2b17f68f7d43a6d400a13bc7255219b267218e7fa9a0  Insight/1K001-RBJ-A530-M1.rwd
d0bd5f73552f21a411fab1d7b10100e64a6b2fbc2a5630a244434640a04aee6c  Insight/1K001-RBJ-J540-M1.rwd
1b3967b0552bd344ca6329ab3c21275d606df9b631a85fc9cd67b1993cedebe9  Insight/1K101-RBJ-A060-M1.rwd
89bb157c59d8f7feb5e7c7d14cd804f0dd54906fa6127217f12f266c177048a1  Insight/1K101-RBJ-A550-M1.rwd
b2c50fb3262056de479aa887dda7e34fd8fb046cc1c04e77328a0114038a6e6e  Insight/1K101-RBJ-A620-M1.rwd
290d32a92480a7fdebf185668b21f8763eb8afdc136ef77de26e73da3c9a9ec2  Insight/1K101-RBJ-J550-M1.rwd
```
