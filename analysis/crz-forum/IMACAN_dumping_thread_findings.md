# CR-Z forum: "Need assistance with dumping data from some IMACAN Modules" (pages 1–3)

Source: crzforum.com thread 96496, #1–#97 (Dec 2022 – Feb 2025). Posters: HondaTuningSuite (HTS), PeterPerkins, Sondair (HCH2), FARMERGILES (CR-Z), nbinszky. A few nested "show more replies" posts (#41, #57–58, #81, #93, #96) weren't in the PDFs.
Cross-checked against: `Insight_plan.md`, `IMA_reference_assessment.md`, `PCM_fuelling_and_MITM_assessment.md`, repo `main` (`analysis/firmware-j-series/*`, `analysis/drive-logs-2026-12-01/*`), PR 5 (`docs/pcm-reflash-plan.md`, `tools/pcm-flash`) and PR 7 (`tools/insight-live`, logger v2).

Tags: **NEW** = not in our notes. **CONFIRMS** = independent support for something we inferred. **KNOWN** = already recorded.

## 1. Headline

1. **NEW, the big one.** Sondair's HCH2 ECM table `1D102 Max_ED_Power` (screenshot in the thread) has the same shape and units as our ZE2 EV budget table **1BE6C**. Both are 5 SOC columns × 10 speed rows (10…100 km/h), with SOC in 0.01 % and values in W. He raised it on a real car (EV 45 → 55 km/h, 6 → 7 kW, and the SOC axis remapped 3000–8000 → 5000–7900), and it **works**. nbinszky took it to 70 km/h. This is field proof of our "main lever" (raise 1BD66, the data of 1BE6C) on a sister Honda IMA PCM. It moves our units for 1BE6C from **I** to near **V**.
2. **CONFIRMS** our DMCM power→torque decode. The HCH2 MCM uses `torque_limit = table × 955 / rpm`, which is our `T = P·9549/(10·rpm)` (0.01 Nm). His tables (HCH2 11EB0 assist, 11ED0 regen) are the HCH2 SH-2 equivalent of our J040 assist/regen P(rpm,V) maps. The addresses don't transfer.
3. **NEW.** IMA module ROMs **can be read over the OBD port (F-CAN) with a J2534 OpenPort 2.0**, using HTS's private "Hybrid Dumper" with per-CPU security algorithms. Reads worked on the HCH2 BCM/MCM and the **Lithium** CR-Z BCM/MCM (both V850). The CR-Z ECM failed with "invalid security key". HTS has V850 support. **M32R support (our BECM) was "to be added" and was never confirmed.** A public upload was promised in May 2024, and there's no sign it shipped.
4. **NEW.** HTS has a debug build that does **live RAM reads of the ECM over diagnostics** (2 × 4-byte addresses, ~15 s for a full RAM dump). That is exactly the missing step in `ev-full.md` §Live values (is 1BE6C or 1BE80 active; 598A/598C, 781C/7823). So a memory-read path exists on Honda PCMs after a security unlock.
5. **NEW, a caution for regen.** On the HCH2, max regen at low rpm is held back by the MCM regen table (−15500 → −14800 between 1500 and 1150 rpm). Behind that sits CVT judder, plus Peter's point that the **motor can't generate enough voltage at low rpm**. Sondair's MITM only gained ~1 kW of regen before hitting the next MCM limit. For a higher pack voltage (our 34S, ~130 V), more regen at low rpm needs a higher CVT braking rpm first.

## 2. Diagnostic addressing

| Car | ECM/PCM | BCM | MCM | CVT | Source |
|---|---|---|---|---|---|
| HCH2 | 18DA11F1 / 18DAF111 | 18DA01F1 / F101 | 18DA02F1 / F102 | 18DA1DF1 / F11D | Sondair #33 |
| CR-Z NiMH and Li | **18DA10F1** (Peter, "asfaik") | 18DA03F1 | 18DA04F1 | – | Peter #28 |
| **ZE2 (ours)** | 0x11 assumed (insight-live, pcm_diag), not seen in logs | 03 ✔ logs | 04 ✔ logs | 1D assumed | id_map.md |

- **18DB33F1** is the functional (broadcast) request. Use it to discover every module on the bus. **NEW use.** The PR 7 logger guard already allows it.
- **CONFIRMS** Peter: I-CAN is a separate bus, so all diag and programming goes in via F-CAN at the DLC.
- **HCH2: the MCM only answered with the BCM connected** ("No ECU detected" without it). The BCM was probably acting as a gateway. That fits our finding that the BECM is the MCM's I-CAN gateway. On the ZE2 both halves are in one box, so a bench read just needs the whole MCM powered.
- **Action, small:** probe PCM at **0x10 and 0x11**, and run one 18DB33F1 discovery, before anything relies on the PCM address. (`pcm_diag.py ident` in PR 5 hard-codes 0x11.)

## 3. Hardware and CPUs

| Box | CPU | Ours? |
|---|---|---|
| HCH2 ECM | SH-4 BE ("SuperH4 BE 32-bit" in Ghidra) | – |
| HCH2 MCM | SH-2 BE (Sondair later: "same family as the ECM", SH-2) | – |
| HCH2 BCM 1K100-RMX-E01 | M32R/ECU M32176F3TFP | – |
| **CR-Z NiMH MCM box** | **BCM side M32R M32176F3TFP + MCM side V850 D70F3414(A2)**; the inverter is "fairly dumb" | **= ZE2, KNOWN** (J's photos 9 Dec) |
| CR-Z Lithium | BCM = V850 D70F3414; MCM CPU in the inverter | No |

So for the ZE2, the HTS V850 support covers the **DMCM**. The **BECM (M32R) is the gap.**

## 4. Calibration facts (other cars) and our matches

| Item | Thread | Ours | Tag |
|---|---|---|---|
| EV budget table | HCH2 1D102: W vs km/h × SOC (0.01 %). OEM 2500/3400/5000/6000 W at 10/20/30/40 km/h, 0 from 50 km/h | 1BE6C: 3000/6000/8000 W by SOC, flat over 10–100 km/h (no upper speed cutoff) | **NEW, confirms lever** |
| SOC axis remap in the table | Sondair moved the SOC breakpoints up to 5000–7900 | We planned SOC MITM 0x231 to reach the higher rows | **NEW option**: remap the SOC axis 1BE56 in the RWD instead of, or as well as, the MITM |
| ECM SOC units | 0.01 % (7500 = 75 %) | Same everywhere | CONFIRMS |
| CR-Z ECM assist/regen scalars | 14000 assist, 13000 regen | PCM cap min(0x169, 0x179, 13000) | KNOWN (CR-Z assist 1 kW higher) |
| CR-Z ECM "medium" assist/regen table | rpm × current (+140 → −130 A) axes; cells +x % → 122 A / −90 A (also low/high tables) | pcm-maps assist maps; peter-perkins-imacc.md already logs 121 A/−85 A from an HTS ROM | KNOWN, now 2 cars |
| MCM assist/regen tables | HCH2 11EB0/11ED0, value ≈ W ×1.15 (assist) / ×1.20 (regen); limits −14800 W regen; "+10–20 % assist is safe" | J040 maps, ±100 Nm clamp in 3 places | CONFIRMS method; ×1.15/1.20 is empirical (battery W vs table) |
| HCH2 charge limit | ~−60 A, rises as pack V drops; OEM max pack ~207 V | – | context |
| HCH2 low-V cutback | < 132 V → immediate power cut | Our DMCM: undervoltage derate 73.8 → 50 V | different car |
| Gear in F-CAN 0x191 B0 (HCH2) | b0 P, b1 R, b2 N, b3 D, b4 S, b5 L, b6 ? | id_map: b0–3 PRND ✔, b4 probably S, b6 forward range | **NEW: b5 = L** (DBC add) |
| Cold-start regen inhibit | HCH2 ECM blocks regen until warm (a flag); 70 °C ignition-advance switch moved to 60 °C via HTS | not looked at | NEW, low priority |
| RWD content | HTS: "RWDs only contain updates, not base calibrations", so the first-ever version isn't on any RWD | Our RWDs cover 0x8000+ | no conflict |
| HDS DIDs | SID 0x22 2xxx gives ~57-byte blocks | hds_uds_decode.py 2001/2010/2012… | KNOWN |

## 5. Tools and people

- **HondaTuningSuite (HTS)**: commercial PCM tuning for the CR-Z, incl. 2016 2 MB ECUs. It has the private Hybrid Dumper (IMA ROMs), a RAM logger and IMA table definitions (FARMERGILES's car). Per #78–80 it's slow to respond. A definition for another car is "negotiate a price".
- **Tactrix OpenPort 2.0**: the interface used for all of the above. It's the same tool PR 5 already picked for HondaReflashTool. **CONFIRMS that choice.**
- **Sondair**: wrote a Windows MITM (3 × CANUSB, F-CAN cut between ECM and AC inverter) for the HCH2 e-AC and IPU fan. That's the same architecture as our inline logger mode.
- **Forum attachments (zips renamed .pdf)**: HCH2 ECM+MCM, HCH2 bench MCM, HCH2 BCM, Lithium CR-Z BCM+MCM. **No NiMH CR-Z/ZE2 dumps were posted.** They're useful only as V850 reference code (the Li CR-Z BCM/MCM use the same D70F3414 as our DMCM). J would need to be logged in to download them.

## 6. What this changes

| Area | Change | Effort |
|---|---|---|
| **PCM reflash plan (PR 5)** | Raise confidence in the 1BD66 budget raise. Add an optional **SOC-axis remap of 1BE56** (Sondair's approach). That widens EV availability without the 0x231 MITM, and the two can be combined. Expect faster SOC drain (fine with the Captur pack). | Patch-set edit |
| **Firmware read (stalled)** | We don't have to crack seed/key ourselves for the DMCM. Options, cheapest first: (a) read the installed Program IDs with HDS (already open item, settles J040 vs J540); (b) ask HTS or Peter for the Hybrid Dumper / a NiMH CR-Z dump; (c) our own 0x27 + memory read later. The BECM (M32R) stays the hard one. | Ask |
| **Live RAM reads** | The way to settle "1BE6C vs 1BE80 active" is a PCM memory read. That needs the 0x27 unlock, so it's a deliberate relaxation of the logger's read-only guard (it currently blocks 0x27/0x23 by design). Do it only once the PR 5 `seed` test (T0) shows the PCM answers 0x27. | Decision later |
| **insight-live (PR 7)** | (1) Add 0x191 bit 5 = L to `fcan.dbc`. (2) Add a "Discover" action: 18DB33F1 `22 F1 81`, list responders, and add 0x10 alongside 0x11 for the PCM. Both are read-only and fit the existing guard. | ~30 lines, on request |
| **MITM overrides** | No change. The thread agrees with our split: MITM first (Sondair: "the first steps must be MITM solutions"); a regen gain via MITM is capped by MCM maps. | – |
| **Regen goal** | Add a note to the plan: more low-rpm regen needs a higher CVT braking rpm (CVT judder and motor back-EMF). Our 34S pack (~125–140 V) sits above the stock ZE2's 100.8 V, so Peter's back-EMF limit will bite at a higher rpm than it does today. Don't expect extra low-rpm regen from the pack swap alone. | Doc note |
| **Open-sight / MCM replacement** | Nothing new. The HCH2 "MCM only via BCM" behaviour backs the plan to answer 03/04 diag from the VCU (mcm-emulation-spec). | – |

No code was changed.

## 7. Page 4 (#105–#114, 14–16 Dec 2026)

| # | Point | Ours | Tag |
|---|---|---|---|
| 105–106 | NiMH pack main fuse **125 A** (J confirmed). Old fuses blow below rating (G1 Insight). Pack must come out to replace | Captur pack needs its own fuse sized to new peak current + margin; stock 125 A is below Open-sight 15–20 kW bursts at ~130 V (~115–155 A) | **NEW, action** |
| 112 | ECM folds CVT torque-reduce requests into `$115`; BCM/MCM has final say (temp, SOC); widening thresholds in BCM/MCM firmware should change delivery | Matches mailbox trace (CVT rx 0x141/0x179; PCM rx 0x13D/0x147). Peter calls 0x115 a "power" request; our decode is torque, 0.02 Nm | CONFIRMS; units: ours stand |
| 113 | FARMERGILES is 6MT, no CVT data. ~130 A / 10 kW question unanswered | Still open | – |
| 114 | Low-rpm ECM uses a torque limit, not power. CVT shudders before it breaks = warning sign; fix by raising rpm or cutting assist in that cell. HCH2 limit ≈ **12 kW @ 1400 rpm** (ICE+IMA combined) | New input for Open-sight burst targets | **NEW** |

Sondair's example CVT transfer capability (ICE rpm → kW, combined): 0→4, 1000→6, 1200→10, 1400→12, 1700→20, 2000→50, 3000→100. Vulnerable <1400, moderate 1400–1900, no limit >1900.

**What this changes**
- Open-sight 120–130 Nm bursts "from lower rpm" (plan row 3) exceed this curve below ~1700 rpm. Gate extra torque by rpm (stock below 1900, full above), and treat shudder in test drives as the stop signal.
- Fuse: pick an HV fuse for the Captur pack before first drive (free: size from BMS max discharge current).
