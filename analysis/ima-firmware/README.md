# Insight ZE2 IMA research and firmware targets

Updated 2026-12-09. This is the working index for the stock-MCM investigation. The vehicle is a 2010 Japanese-market Insight ZE2 CVT. The Captur battery conversion and standalone motor-control prototype have yet to be tested on the vehicle.

- [Firmware inventory, checksums and comparison](firmware-comparison.md)
- [Drive logs and firmware correlation](drive-firmware-correlation.md)
- [Existing CAN captures and signal maps](../drive-logs-2026-12-01/)
- [External Honda IMA reference and diagnostic tools](https://github.com/jamiejones85/honda-ima-reference)

## Firmware to inspect next

| Priority | Program | Images to read | What to trace |
|---|---|---|---|
| 1 | PGM-FI / engine PCM | Installed `37805-RBJ-…` ID first. Known early JDM comparison `37805-RBJ-J540-M1.rwd` and `37805-RBJ-3150-M1.RWD`. The supplied `37805-RBJ-3090-M1.RWD` is a usable early Insight comparison from the A610–A650 branch. | Actual fuel cut, all-cylinder idle, electric-cruise entry and exit, and interaction with the outgoing I-CAN torque request `0x115`. |
| 2 | IMA Motor / MCM (DMCM) | Installed `1K001-RBJ-…` ID first. Supplied `1K001-RBJ-J540-M1.rwd` is the best current JDM reference, with `1K001-RBJ-A040-M1.rwd` as an early comparison and `1K001-RBJ-A530-M1.rwd` as a close map comparison. | Assist/regen torque envelopes versus measured bus voltage and motor speed, limit arbitration, battery input consumption, and resolver initialisation or learned offset storage. The resolver offset remains unverified. |
| 3 | IMA Battery / BECM | `1K101-RBJ-J040-M1` is the program ID seen on this car. Compare with its documented successor `1K101-RBJ-J060-M1`. Use the supplied `1K101-RBJ-J550-M1.rwd` as a separate branch reference. | Battery allowance selection, SOC corrections, derating, and the values/status sent to the MCM. Six corresponding J040/J060 maps and axes are identical. |
| 4 | CVT program | Installed `37806-RBJ-…` ID first. Early JDM comparison `37806-RBJ-J540-M1.rwd` and `37806-RBJ-3150-M1.RWD`. The supplied `37806-RBJ-3090-M1.RWD` is the matching A610–A650 branch comparison. | CVT state, ratio, and any enable conditions that the PCM uses to resume fuelling. Compare engine and CVT programs as a matched pair. |
| 5 | CR-Z comparison | NiMH `1K001-RTW-A110-M1.rwd` and `1K101-RTW-A540-M1.rwd`. Lithium CVT `1K001-RTW-A720-M1.rwd` and `1K101-RTW-A730-M1.rwd`. Lithium manual `A220`/`A230` is useful for identifying CVT-specific changes. | Compare voltage-indexed motor maps and battery limits across chemistries. The CR-Z images are reference binaries for this investigation. |

A [workshop report on another early JDM ZE2](https://auto56.pro/blog/obnovlenie-po-honda-pgm-fi-cvt-ima/) identifies the `37805` program as PGM-FI and `37806` as CVT. It documents both J540-to-3150 transitions alongside the battery J040-to-J060 update. The public [Honda calibration archive](https://github.com/bouletmarc/HondaCalibFiles) lists the 3090, J540 and 3150 engine/CVT files. Read the exact installed Program IDs and check the RWD predecessor metadata before treating any comparison image as a match. The earlier archive of 18 supplied IMA images contains motor and battery files. The extra archive now supplies the 3090 engine and CVT pair.

## Extra firmware archive

The archive contains nine RWD containers. Seven IMA Motor and IMA Battery files are byte-for-byte copies of previously inventoried files. The two new images decoded successfully and matched their stored verification numbers.

| New image | Diagnostic target | Load address | Decoded bytes | CVN |
|---|---|---:|---:|---|
| `37805-RBJ-3090-M1.RWD` | PGM-FI / engine, `0x11` | `0x8000` | 1,015,808 | `CBE4B1F4` |
| `37806-RBJ-3090-M1.RWD` | CVT, `0x1D` | `0x8000` | 491,520 | `ECB22CD8` |

Both headers list `A610`, `A620`, `A630`, `A640`, `A650` and `3090` under their respective `37805-RBJ` and `37806-RBJ` prefixes. The files form a matched comparison pair. The headers contain no J5xx entry, so the documented JDM `J540` → `3150` pair is a separate comparison. Verify the installed IDs through HDS before assuming that either pair matches the car. The PCM fuel-resume logic is still to be identified.

Original container SHA-256:

- `37805-RBJ-3090-M1.RWD` — `79ac81ba945d196cc04feb27fa31617010fbd5e2fef2a82b2dff0dad1b4c38eb`
- `37806-RBJ-3090-M1.RWD` — `b5bec94eb1f7b3f8bff0aa1bf39408f30c8ffa11cbedd5e00c40ef2296574c51`

## Latest drive and bench evidence

- **Peak assist:** At video 2 around 06:59, the HDS available torque and motor speed correspond to a median **8.36 kW at the shaft**. Interpolating the J540 reference table at the logged speed and inverter bus voltage predicts **8.34 kW**. The median absolute difference was **39 W** over 58 samples. About **10 kW** was measured on the battery side during the pull. The installed MCM revision and any simultaneous independent limit remain open.
- **Electric cruise:** The I-CAN drive contains about **14 seconds** of motor propulsion with fuel cut, using roughly **19 Wh** by integration of recorded battery power. Near the exit, the inverter bus sagged into the low 80s. The other drive has exits with approximately **47 Nm** and **63 Nm** of remaining motor-torque headroom. A healthier pack may extend battery-limited episodes. The higher-headroom exits make the PCM's fuel-resume conditions the priority.
- **CAN definitions:** `0x115` carries the ECM torque request, and `0x141` reports positive and negative available torque and actual torque. Battery `0x179` carries two signed bounds candidates. Field units and the winning limit in the installed MCM remain open. The raw I-CAN capture includes **69,021** `0x169` frames before time trimming, and `1K001-RBJ-J540` registers that input. The earlier `A040` reference lacks that registration. The Honda nibble checksum invariant passed for the reviewed captured frame types and the reference examples.
- **External bench script:** [`motor_control.py`](https://github.com/jamiejones85/honda-ima-reference/blob/b34be91b24fe4d66195544235fe1209f20a15229/diag_tools/motor_control.py) ran in both offline mock profiles. The Insight capture differs from the script in battery-frame coverage and encoding, ECM message cadence, and the meaning of its mocked motor feedback. The mock does not establish that the stock inverter will enable or turn the motor. The diagnostic scripts implement fault reads and clears and provide a generic ISO-TP client. A live-data DID decoder remains open.

## Captur pack and stock control

The stock-MCM route under investigation keeps the Honda PCM and motor control, with a gateway reporting verified pack SOC, charge/discharge allowances, readiness and faults from battery supervision. The PCM retains the fuel-cut and torque-request decisions. Capture actual fuel cut, requested/available/actual torque, battery allowances, voltage and current together to distinguish a battery-limited exit from a PCM eligibility decision.

The 34S pack configuration is the candidate for evaluation. Renault rates the complete pack at **230 V nominal**, so for this pack **130 V** and **260 V** describe operating points, not its half- and full-pack nominal ratings. The maximum charged voltage, regen headroom and Honda hardware ratings still require verification. There is no verified basis for connecting the full 68S pack directly to the stock ZE2 HV bus. The Renault BMS must be shown to supervise every cell and provide valid current, SOC, limits and fault response in the reconfigured topology. A BMS designed for that topology remains an option if the original Renault unit requires 68S.

Sources: [Honda JDM Insight fact book](https://www.honda.co.jp/factbook/auto/INSIGHT/200902/090205INSIGHT.pdf#page=14) · [Honda ZE2 rescue guide](https://www.honda.co.jp/rescue-auto/pdf/insight2009.pdf) · [Renault Captur E-Tech pack specification](https://www.renaultgroup.com/en/magazine/energy-and-powertrains/new-captur-e-tech-hybrid/).
