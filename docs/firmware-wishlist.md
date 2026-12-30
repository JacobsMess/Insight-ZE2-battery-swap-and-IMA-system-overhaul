# Firmware wishlist: how PCM, CVT and MCM set power, torque and EV mode

> Snapshot from 12 December 2026. `rwd-library/` and the tar and survey files are kept outside this repo.

12 Dec 2026. Goal: every firmware/calibration image worth having to understand how the ZE2's PCM (37805), CVT controller (37806), DMCM (1K001) and BECM (1K101) arrive at assist/regen power, torque limits and EV-cruise decisions, plus sister IMA cars that make that easier.

**Big change today:** bouletmarc/HondaCalibFiles also holds IMA images for the HCH2, CR-Z PCM/CVT, Jazz/Fit hybrid, 2012-15 Civic Hybrid, ILX Hybrid, HCH1, ZE1 and Accord Hybrid. I pulled all 560 of them (PCM/CVT for the IMA cars, every non-RBJ 1K0xx/1K1xx/1K2xx/1K4xx image) into `HondaCalibFiles_other_IMA_hybrids.tar`, with a decrypt survey (diag address, image size, accepted versions, table signatures) in `survey_other_IMA_hybrids.txt`. 450 decrypt with `tools/pcm-flash/honda_rwd.py`. The other 110 are the older RWD format (first byte `0x30`/`0x31`: HCH1, ZE1, Accord Hybrid) or have a bad file sum (3 CR-Z PCMs).

Tags: **V** verified here (decrypted/compared), **I** inferred (model code or role not confirmed by a Honda source), **F** from forum posts.

## 1. Model codes

| Code | Car | How known |
|---|---|---|
| RBJ | Insight ZE2 (2009-14) | V (ours) |
| RTW | CR-Z (2010-16). BECM A2xx/A7xx = later Li-ion family | V (HondaReflashTool code list) |
| RTZ | CR-Z later Li-ion (2013+, incl. 2 MB PCM) | V code list; Li-ion **I** from BECM size |
| RMX | Civic Hybrid HCH2 (FD3, 2006-11) | V code list + forum BCM 1K100-RMX |
| RE0 | **Jazz/Fit Hybrid (GP1), LDA-MF6 1.3** | **I**: PCM carries the identical ZE2 EV-budget tables, J/E/H/N region versions |
| RD2, R8K | **Fit Shuttle Hybrid (GP2) / Freed Hybrid (GP3)**, Japan only (J versions) | **I**: same ZE2 EV-budget tables; which code is which car is unconfirmed |
| RW0 | Civic Hybrid 2012-15 (FB4, LEA 1.5, Li-ion) | V code list + Honda parts sites |
| R9C | Acura ILX Hybrid 2013-14 (LEA 1.5, IMA) | V code list (the R9C PCMs may be the 2.4 petrol ILX; the 1K0xx ones are the hybrid) |
| PZA | Civic Hybrid HCH1 (ES9, 2003-05) | V code list + parts sites |
| PHM | Insight ZE1 (2000-06) | V code list (PCM only in the library) |
| RCJ | Accord Hybrid (2005-07, V6 IMA) | V parts sites |
| R9S | Acura RLX Sport Hybrid SH-AWD (3 motors: 1K001 + 1K023/1K024) | code list (RLX); hybrid **I** |
| 5K0 / 5K1 | Accord Hybrid i-MMD 2014-17 (P-HEV / HEV) | V code list |
| 51E, 55X/Y/Z, 58V, 5KP, 5K9, 5P6, RDC, RYS, RSY | Later i-MMD / i-DCD cars (ZE3 Insight, Clarity, Fit 3 / Vezel i-DCD likely among them) | **I**, not identified |

## 2. Prioritised list

"Have" means a decrypted RWD in `rwd-library/` unless noted. RWDs cover 0x8000 (PCM) / 0x10000 (IMA) upwards; the bootloader and base region are never in them.

### Priority 1: ZE2 itself and its direct siblings

| # | Module / part no. | Why it helps | Have? | Source |
|---|---|---|---|---|
| 1 | ZE2 PCM **37805-RBJ** all J5x0/J6x0, 3xxx, plus A/D/E/L/N/P/Q/T market sets; 2 MB 0x0E family | The decision-maker: EV budget 1BE6C/1BE80, assist/regen maps, 13 kW / −10.7 kW caps, EV permits | **Yes**, 67 files | HondaCalibFiles (done) |
| 2 | ZE2 CVT **37806-RBJ** J5x0-J7x0, 3150-3170, E series | Torque ceiling 0x13D (8750 = 175 Nm), CVT permit bit for EV, regen rpm floor | **Yes**, 61 (3160 bad, good copy held) | done |
| 3 | ZE2 DMCM **1K001-RBJ** J040/J530/J540 + A/D/E/H | Assist/regen P(rpm,V), 100 Nm clamp, MTPA/FW tables | **Yes**, 9 | done |
| 4 | ZE2 BECM **1K101-RBJ** J040-J630 + regional | Charge/discharge W limits (0x179), SOC model, OCV, cell limits | **Yes**, 18 | done |
| 5 | **J's own installed versions** (F181 software IDs of all four modules) | Decides which of the above is "the" binary; settles J040 vs J540 DMCM and 1BE6C vs 1BE80 | No (one ident read) | HDS or `insight-live` Discover (PR 8) |
| 6 | **Full ROM dumps** of a ZE2 PCM (SH7058, incl. 0x0-0x8000) and MCM (V850 DMCM + M32R BECM) | Bootloader, seed/key, base code below the RWD window; needed to trace any code that calls into it | No | Bench read of the eBay 37820-RBJ-E76 PCM (SH7058 boot mode); HTS "Hybrid Dumper" for V850 (F, private); M32R has no known tool |
| 7 | **Jazz/Fit Hybrid GP1 (RE0)** PCM 37805-RE0 ×12 (incl. 3 × 2 MB 0x0E), CVT 37806-RE0 ×9, DMCM 1K001-RE0 ×2, BECM 1K101-RE0 ×5 | Same LDA-MF6 + CVT + IMA. Identical EV-budget data (V). Diffing RE0 vs RBJ separates calibration (changes per car) from logic (identical), the fastest way to label unknown tables | **Yes, new today** | HondaCalibFiles |
| 8 | **Fit Shuttle / Freed hybrid (RD2, R8K)** PCM ×3, CVT ×2, DMCM ×2, BECM ×4 | Third and fourth calibrations of the same family, same EV tables (V). More diffs, heavier-car tuning of the same maps | **Yes, new** | HondaCalibFiles |
| 9 | **HCH2 (RMX)** PCM 37805-RMX ×115, CVT ×40, MCM 1K001-RMX ×6, BCM 1K101-RMX ×50 | Only car with **public labelled addresses** (Sondair: ECM 1D102 Max_ED_Power, MCM 11EB0/11ED0). The 1D102 OEM values (2500/3400/5000/6000 W) are found in 29 of the 115 RMX PCMs (V; the rest likely hold other values or a different layout, not checked), so his labels can be pinned to a binary we hold and the code that reads the table cross-located in RBJ | **Yes, new** | HondaCalibFiles; labels in crzforum thread 96496 |
| 10 | HCH2 full dumps (ECM + MCM + BCM, bench MCM) | Complete images with Sondair's labels, incl. base region | No | crzforum attachments (zips renamed .pdf), needs J's login |
| 11 | **CR-Z PCM 37805-RTW** ×18 (diag 0x10 *and* 0x11 versions; 0x10 likely the manual car, **I**) and **37805-RTZ** ×3; CVT **37806-RTW** ×11 | Same IMA motor/MCM as ZE2 (V), but 1.5 L and a manual option. HTS has CR-Z PCM definitions (assist 14000 / regen 13000, low/med/high assist tables, F), so it's the best-labelled PCM after HCH2. The CR-Z PCMs do **not** contain the ZE2 EV-budget byte pattern (V): CR-Z has no EV cruise or a different table, which is itself a useful contrast | **Yes, new** (3 fail file sum) | HondaCalibFiles; HTS defs are commercial |
| 12 | CR-Z DMCM/BECM 1K001/1K101-RTW, -RTZ | NiMH CR-Z = ZE2 maps; Li-ion family = different V axis 108-172 V | **Yes** (had) | done |

### Priority 2: Li-ion IMA (directly relevant to the Captur pack)

BECM image size splits cleanly: **0x50000 = NiMH family** (RBJ, RE0, RD2, R8K, early RTW) and **0x70000 = Li-ion family** (RTW-A2xx/A7xx, RTZ, RW0, R9C) (V). The Li-ion BECMs show how Honda set SOC window, OCV curve, charge/discharge W limits and temperature derates for lithium on IMA, which is the template for spoofing or recalibrating for the Captur cells.

| # | Module | Why | Have? |
|---|---|---|---|
| 13 | Civic Hybrid 2012-15 (RW0): BECM 1K101-RW0 ×14, DMCM 1K001-RW0 ×11, PCM 37805-RW0 ×29 | Li-ion IMA with an EV-cruise mode on a 1.5 L. DMCM is the same 0x6C000 V850 layout as ours | **Yes, new** |
| 14 | ILX Hybrid (R9C): BECM ×5, DMCM ×3, PCM ×5 (2 MB 0x0E) | Second Li-ion IMA calibration of the RW0 hardware | **Yes, new** |
| 15 | CR-Z Li-ion BECM (RTW-A2xx/A7xx, RTZ) | Same MCM box as ours with a lithium BECM | Yes (had) |
| 16 | CR-Z Li-ion BCM + MCM full dumps (V850) | Code-level reference for the Li-ion BECM | No; crzforum attachments (F) |

### Priority 3: older IMA (history, low direct value)

| # | Module | Why | Have? |
|---|---|---|---|
| 17 | HCH1 (PZA): PCM ×28 (37805-PZA 3xxx/4xxx/A), MCM 1K001-PZA ×17, BCM 1K101-PZA ×37 | Predecessor logic; no EV cruise | Yes, new, but **old 0x31 format, not decoded** |
| 18 | Insight ZE1 (PHM): PCM 37805-PHM ×5 | No EV cruise; the MCM/BCM were never reflashable, so not in any library (**I**) | Yes, new, old format |
| 19 | Accord Hybrid (RCJ): PCM ×4, AT ×2, MCM ×2, BCM ×10 | V6 IMA with cylinder deactivation; 5-speed auto, not CVT | Yes, new, old format |

### Priority 4: different architectures (reference only)

| # | Module | Why | Have? |
|---|---|---|---|
| 20 | Accord i-MMD (5K0/5K1): 1K021/1K022 generator/motor ECUs, 1K101, PCM ×7 | Honda's later torque-request structure; not IMA | Yes, new |
| 21 | RLX Sport Hybrid (R9S): 1K001, 1K023/1K024 rear twin-motor, 1K411 | Not IMA | Yes, new |
| 22 | ZE3 Insight (2019-22, i-MMD) and other 5xx/RDC/RYS codes | Not IMA; ZE3 shares nothing with the ZE2 drivetrain | Partly (unidentified 1K files in the tar) |

## 3. Not firmware, but needed to read the firmware

| Item | Why | Source |
|---|---|---|
| HDS / i-HDS database (DID and PID definitions for `22 xxxx`) | Names for the live values the PCM/MCM expose, which anchors RAM variables in the disassembly | Honda techinfo (US) or Honda Europe service portal, paid subscription; the app installs the database locally |
| HTS CR-Z PCM definitions | Labelled tables for #11 | HondaTuningSuite, commercial, slow to respond (F) |
| Sondair's HCH2 table list (1D102, 11EB0, 11ED0 and more in the thread) | Labels for #9/#10 | crzforum thread 96496 (already summarised in `crz-forum/`) |

## 4. Sources

- **bouletmarc/HondaCalibFiles** (GitHub, database dated 2022-01-20): every RWD above. Fully harvested for IMA cars now.
- **bouletmarc/HondaReflashTool**: `HondaAcuraCodesList*.txt` maps codes to models; also the flasher (old 0x31 format support lives here if we ever need #17-19).
- **Honda techinfo J2534 Control Module Update** (techinfo.honda.com, subscription): downloads the latest update for the connected car only. It adds nothing for a 2014 ZE2 beyond what the library holds, unless a newer RBJ version exists than J680 (none seen).
- **crzforum.com** thread 96496: HCH2 and Li-ion CR-Z full dumps and labels; needs J's login.
- **jamiejones85/honda-ima-reference**: decodes only, no binaries (checked).
- Insightcentral (Peter Perkins): IMAC&C and hardware notes, no firmware images; blocks automated fetch.

## 5. What to do with it (suggested order)

1. RE0 vs RBJ PCM/CVT diff: tables that differ are calibration, identical code is shared logic. Cheapest way to label the remaining EV permits (45BA, 7136/7139/713C).
2. Pin Sondair's HCH2 labels to an RMX PCM, find the code reading 1D102, and match its structure in RBJ to confirm which of 1BE6C/1BE80 is live.
3. Read the RW0/RTZ Li-ion BECM SOC/OCV/limit tables against our RBJ J550 decode, for the Captur SOC remap.
4. CR-Z PCM: find its EV or assist-budget equivalent (no ZE2 pattern match), mainly as a contrast case.
