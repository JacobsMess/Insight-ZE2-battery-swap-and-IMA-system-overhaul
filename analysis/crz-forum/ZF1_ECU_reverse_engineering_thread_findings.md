# CR-Z forum: "Full Honda CR-Z ZF1 ECU reverse engineering project" (thread 99395, #1–#15)

Read 13 Dec 2026 from J's PDF. Posters: Dodo (OP, CR-Z ZF1 MT, NiMH, PCM 37805-RTW-E060), FARMERGILES, PeterPerkins. The two preview screenshots in #15 did not render in the PDF, and the attachment in #11 (`volunteer_logging_r…`, 18.5 KB) is not in it.
Checked against: repo PR 14 (`insight-live` calibration editor, 22 tables), `IMACAN_dumping_thread_findings.md`, `PCM_fuelling_and_MITM_assessment.md`, `rwd-library/`.

Tags: **NEW**, **VERIFIED** (checked in our 3150 image here), **KNOWN**.

## 1. Headline

1. **NEW, the big one: a near-complete CR-Z PCM definition exists, but it isn't public.** Dodo reversed the whole RTW-E060 PCM image (Ghidra + LLMs + car logs): 3,394 functions, 11,113 RAM variables, 1,275 tables (850 tested on a car), 3,356 settings. He says the entire IMA flow is traceable from the PCM side. It's a TunerPro `.xtf` (HTS-like), shared only with volunteers so far. Security-check function, checksum and bootloader parts are still open on his side.
2. **NEW: the CR-Z RTW PCM shares code with our RBJ PCM.** RTW-E060 decrypts with the same cipher, has the same 1 MB layout (start 0x8000) and RTW-3060 accepts J510–J550, exactly like RBJ-3150. Of our 24 catalog tables, the SOC bands, torque cap, SOC-factor and auto-stop tables sit in the same block, shifted +0x1D4/+0x1D8. **The EV budget (1BE6C/1BE80), cruise-assist, regen-vs-speed and EV permit data are not present with our values**, which fits the CR-Z not EV-cruising. So his RAM and function names should mostly carry over to the ZE2 by relocation, but his table *values* and some IMA tables won't.
3. **VERIFIED and added: the auto-stop SOC permit.** Dodo: CR-Z header 0x18B90, values 0x18A48, 38.5 %. In our 3150 it is at **0x189B8 (enter, 38.5 %)** and **0x189C4 (stay, 37.0 %)**: two 1D tables of 10 points, x = internal index 0–9, s16 SOC × 0.01 %. Code at 0x84B78 looks each up and compares it with the SOC word `FFFF4646` (`>=` keeps the flag). It relocates cleanly in all 19 J-series and 3xxx images. Now in the calibration editor (PR below).
   - To disable auto-stop: set both to 100.00 % or higher. Dodo's "> 75 %" is not safe on the Insight, because our SOC reaches 80 %.
   - Useful for the Captur pack: with SOC remapped, auto-stop can be moved or turned off without the MITM.
4. **NEW, unconfirmed:** Dodo says the minimum speed for auto-stop is also a PCM constant (a negative value turns auto-stop off). No address given. Not located here.

## 2. Tools and flashing

| Item | What it is | Relevance |
|---|---|---|
| FARMERGILES' thread **"Flashing the ecu without HTS"** (#3) | CR-Z PCM flashing without an HTS licence | Matches our HondaReflashTool route (docs/pcm-flash-guide.md). Worth a PDF: it may answer the header-1 / checksum question with a real flash report. |
| Dodo's OBD logger | PowerShell script, ELM327 (Vgate iCar Pro, Bluetooth/Wi-Fi), "HTS datalogger on steroids", logs RAM variables | **Implies PCM RAM reads over plain OBD with an ELM.** If so, the open "which EV table is live" check (598A/598C, 781C/7823) needs no HTS. Service and unlock used are unknown: ask. |
| FARMERGILES' SM2 Pro script | Claude-written, reads MCM and BCM (battery temps, block voltages) | KNOWN; insight-live does this. SM2 Pro is a cheap J2534 clone. Whether it flashes reliably is not stated. |

## 3. Other content (no plan impact)

- Drive-cycle conditions: 10 min run, 5 min > 40 km/h, 30 s idle at 0 km/h, ambient ≥ −7 °C, baro ≥ 76 kPa.
- Oil life model and an oil level sensor input exist in the PCM (level fault at 72 raw).
- Ignition coil 5/6 fault flags: shared code with other Honda engines.

## 4. What it changes for the plan

| Area | Change |
|---|---|
| PCM recal (PR 5/9/14) | Nothing to correct. Auto-stop SOC permit added as tables 23–24. |
| Label confidence | Dodo's `.xtf` is the fastest way to name the remaining RAM words (598A/598C, 781C/7823, 45BA) and check our 22 IMA labels. **Ask him for it.** We have something he wants: he needs **CVT** volunteers, and every ZE2 is a CVT, on a sister image. |
| Live check of EV table | Ask Dodo which service his ELM logger uses for RAM reads. If it's unauthenticated, add it to insight-live's diag mode. |
| Flashing | Get FARMERGILES' "Flashing the ecu without HTS" thread as a PDF. |
