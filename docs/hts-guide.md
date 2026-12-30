# Honda Tuning Suite (HTS) on the ZE2 PCM: what it is and how to use it (12 Dec 2026)

HTS ([hondatuningsuite.com](https://hondatuningsuite.com/vip/)) is a commercial Windows tuner for Honda ECUs. Its CANBus side ("VIP") flashes K/J/R/L-engine PCMs from 2006–08 on through a J2534 adapter. J's search of its definition list returned 34 RBJ (Insight ZE2) PCM part numbers, so **HTS can edit and flash our PCM family**. This note says what that buys us, what it costs, and where it fits in [pcm-reflash-plan.md](pcm-reflash-plan.md).

Nothing has been bought or registered. Facts marked *unverified* come from forum posts or are inferred, and should be asked of HTS before paying.

## 1. Short answer

- **Use HTS as the flasher, and keep our own tools for the IMA calibration.** HTS gives a supported, checksum-correct write path with a recovery mode, which removes the biggest unknown in our plan (whether HondaReflashTool will write a modified file to an RBJ PCM, the header-1 question).
- **Its definitions are engine-tuning tables first.** Fuel, ignition, VTEC, throttle and some IMA tables are labelled. Whether our EV budget table (1BE80, and 1BE6C for descents), the SOC bands at 0x18286 and the assist/regen/battery caps are labelled for RBJ is *unverified*. Our `patch_rwd.py` already knows exactly where they are in every 1 MB J-series version.
- **It covers the PCM (37805) only.** Not the CVT (37806, SH7055), not the MCM (BECM M32R / DMCM V850). The "Hybrid Dumper" that read V850 IMA modules is a private HTS tool, read-only, and not part of the licence.
- **Cost:** Tactrix OpenPort 2.0 (genuine, roughly £150–180) plus an HTS licence. The Dealer licence is **$500** (unlimited cars). The Single Car licence price is behind a Cloudflare check and wasn't visible here. **No refunds.**

## 2. What HTS supports for RBJ

J's search result (definitions available):

| Group | Versions in HTS | Our library (`insight/rwd-library/survey.txt`) |
|---|---|---|
| JDM J-series (J's car) | J570, J580, J670, J680, **3050, 3060, 3150, 3160** | All 1 MB, diag 0x11. 3150 installs over J510–J550 and 3050; 3160 over J610–J650 and 3060 |
| Other 1 MB markets | 3090, 4050–4070, A420/A430, A550/A560, A650, D520/D530, E560/E570, E660, E760, E780/E790, L420–L440, L550/L560, L650, N720, Q720, T520 | All 1 MB, diag 0x11 |
| 2 MB family (diag 0x0E: J040, A030, E040, L030…) | **none listed** | Exists; different layout |

Two things follow:

1. **Every listed definition is the latest version of a line (the one Honda's update installs).** J510–J550 and J610–J650 aren't listed on their own. If F181 reports one of those, the HTS route is to flash the stock 3150 (or 3160) first, which is a normal Honda update, then tune from that. Our tools patch J's exact version instead, so they don't need the upgrade.
2. **If the car turns out to be a 2 MB (0x0E) PCM, HTS has no definition for it.** HTS sells an "Emergency ECU Definition Request" (end of day / next day) and says unlisted ECUs take "several days". Price not visible here.

## 3. Hardware, licence and software

| Item | Detail | Source |
|---|---|---|
| Interface | **Tactrix OpenPort 2.0.** The Dealer page also accepts SM2 Pro or "other J2534 device that can apply voltage to pin 12" (the Honda programming line). Buy a genuine OpenPort: clones drop out mid-flash. It's the same adapter `pcm-reflash-plan.md` already specifies, so nothing is wasted | [Dealer licence](https://hondatuningsuite.com/product/vip-membership), [Single car](https://hondatuningsuite.com/product/single-car-license) |
| Licence | **Single Car** (price not visible; one car) or **Dealer $500** (no per-car limit). VIP membership unlocks CANBus flashing, Discord VIP/CANBus rooms and private builds. Instructions are emailed after ordering. **No refunds** | same |
| Computers | One activation per licence; a second PC is a paid add-on | [Additional computer](https://hondatuningsuite.com/product/additional-computer-activation/) |
| PC | Windows, .NET 3.5/4 | [HTS wiki](https://hondatuningsuite.com/wiki/getting-started-the-basics-of-honda-tuning-suite/) |
| Write time | < 90 s for 1 MB ECUs (ours), < 120 s for 2 MB | [VIP page](https://hondatuningsuite.com/vip/) |
| Other features | Fuel/ignition, VTEC, drive-by-wire remap, **immobiliser bypass**, recovery mode, J2534 datalogging at ~9 ms per update | same |

**Licence choice.** Ask HTS first whether "single car" is locked to the VIN or to one PCM serial. The plan uses two PCMs (the eBay bench unit 37820-RBJ-E76 and the car's own). If the licence locks to one PCM, the bench-first workflow needs either two single-car licences or the Dealer licence.

## 4. "Definitions": what they are and how they compare with our labelled tables

A definition is HTS's map of one ROM version: where each table and scalar sits, its axes, units and name. It's the HTS equivalent of an ECUFlash/RomRaider XML. Our equivalent is the patch JSON plus the relocation in `patch_rwd.py --ref` (PR 9).

| Table (our names, 3150 addresses) | In HTS? | Notes |
|---|---|---|
| EV power budget for high SOC on a descent, 1BD66 data / 1BE6C table, axes 1BE2E speed × 1BE56 SOC | *Unverified for RBJ.* The HCH2 table of the same shape shows on the CR-Z forum as `1D102 Max_ED_Power`, which reads like a definition name, and HCH2 owners edited it | One of the two stage-1 tables. Must be labelled, or HTS must offer a raw/hex table editor, for HTS alone to do stage 1 |
| EV budget, normal: 1BDCA data / 1BE80 table | *Unverified* | The main stage-1 lever: this is the table used in normal driving |
| SOC bands 80/75, 50/45, 30/25 at 0x18286 | *Unverified* | |
| Motor torque cap 1824C, assist/regen power vs rpm 1822C/1823C, battery caps 18338/18372 | CR-Z users edited "IMA slope" and assist/regen current tables (rpm × current axes) with HTS, so some IMA tables are labelled on the CR-Z. *RBJ unverified* | Stage 2 only |
| Fuel, ignition, VTEC, lambda, knock, throttle | Yes, this is HTS's core | Not needed for our plan |

**The question to ask HTS before buying:** "For 37805-RBJ-3150 (or J's exact line), does the definition include the IMA EV power budget table (5 SOC columns × 10 speed rows, W), its SOC axis, and the assist/regen/battery power limits? Can I open or flash a .bin I edited elsewhere?"

- **If yes to both**, HTS can do stage 1 by itself, and our `patch_rwd.py` becomes the cross-check: the values HTS shows must match our expected stock values (3000/3000/3000/6000/8000 W) before editing.
- **If the IMA tables aren't labelled but .bin import works**, apply our patch set to the decrypted image (`honda_rwd.py decrypt`, then `patch_rwd.py`), and let HTS write it and fix the checksum.
- **If neither**, HTS is only useful as a known-good flasher for stock files and engine tables, and stage 1 stays with HondaReflashTool.

The definition list doesn't settle relocation across versions. HTS has a separate definition per version, which is the same problem PR 9 solves by pattern matching. Our tests show every patch target holds identical stock values across J510–J680 and 3050/3060, only at shifted addresses, so cross-checking HTS's addresses for J's version against `patch_rwd.py --ref` output is a cheap sanity test.

## 5. What it doesn't cover

| Module | HTS? | Our route |
|---|---|---|
| CVT 37806 (SH7055, diag 0x1D) | No definitions listed | Not needed: the CVT's 175 Nm ceiling (0x13D) is fine for stages 1–2 |
| DMCM 1K001 (V850) | No, except the private Hybrid Dumper, which read V850 BCM/MCMs on HCH2 and Li CR-Z (read only) | Read-only research; the ±100 Nm / 10 kW limits are the same in every NiMH image anyway |
| BECM 1K101 (M32R) | No. M32R support was "to be added" in 2024, never confirmed | Open-sight replaces it |
| PCM 2 MB family (0x0E) | No definitions listed | Our tools also refuse it |

## 6. Live data and logging

- **Datalogging:** J2534 at ~9 ms per update for the engine channels HTS defines (rpm, MAP, AFR, ignition, ECT…). Useful for checking that a reflash didn't upset fuelling.
- **IMA channels:** *unverified.* Our `tools/insight-live` already decodes 0x115, 0x141, 0x169, 0x179, 0x231 and 0x261 from the bus, which HTS won't.
- **Live PCM RAM reads:** the CR-Z dumping thread mentions an HTS **debug** build that reads ECM RAM after security unlock (2 × 4-byte addresses, ~15 s for a full RAM dump). That would confirm the EV table switch (watch 598A/598C and 781C/7823 while driving). It isn't an advertised feature, so ask whether VIP builds include it. Our logger deliberately blocks 0x27/0x23.

## 7. Workflow with HTS (bench first, as in the reflash plan)

Kit: genuine OpenPort 2.0, Windows laptop with HTS, CANable for `pcm_diag.py`, 13.5 V ≥ 5 A bench PSU, bench harness (pinout still TODO), and a battery charger on the car for the car steps.

| Step | Do | Pass |
|---|---|---|
| 0 | **Ask HTS** the questions in §3 and §4 before paying | Answers in writing |
| 1 | Bench PCM: `pcm_diag.py ident` (try `--addr 0x11`, then `0x10`, or PR 8's Discover) | F181 reports 37805-RBJ-xxxx in the 1 MB family |
| 2 | `pcm_diag.py backup --rwd-dir …` stores the exact stock RWD + SHA-256 | Backup file present |
| 3 | HTS: connect, identify the ECU, and **save/read the stock ROM** if HTS offers it (a full read also captures the bootloader, which our RWD backup can't) | Bin saved, plus a copy off the laptop |
| 4 | If F181 is J510–J550 or J610–J650: flash stock 3150 / 3160 (HTS, HDS or HondaReflashTool) so a definition exists | ident = 3150/3160 |
| 5 | **T1:** write the unmodified stock ROM back with HTS | Write completes; ident unchanged |
| 6 | **T2 canary:** change one EV budget cell 8000 → 8001 W (in HTS, or via our `canary` patch on a .bin) and write | Write completes; ident OK; read-back shows 8001 |
| 7 | **T3:** stage 1 EV budget (3000/5000/8000/10000/12000 W by SOC), then write stock back | Both complete: the return path works |
| 8 | Car: charger on, ignition on, engine off. `ident` + `backup`, HTS read/save, write stage 1 | Engine starts, no DTCs |
| 9 | Drive and log with insight-live (and HTS logging for fuelling) | EV holds longer at high SOC, up to the MCM's ~10 kW |
| Recovery | HTS recovery mode, or flash the stock RWD from step 2 | Car back to stock |

Rules: never interrupt a write; keep the car's own PCM in the car (a swapped PCM needs immobiliser pairing; HTS's immobiliser bypass would avoid that, but it removes theft protection, so don't use it on the road car).

## 8. Risks

| Risk | Mitigation |
|---|---|
| Paying for a licence that doesn't label the IMA tables | Ask first (§4). No refunds |
| Licence locked to the bench PCM | Ask whether it's VIN- or PCM-locked; Dealer licence if needed |
| Clone adapter drops mid-write | Genuine OpenPort, bench PSU, charger on the car |
| Wrong definition for the version | Match F181 to the definition exactly; cross-check stock table values with `patch_rwd.py` |
| PCM left in boot mode | HTS recovery mode; the RWD write area starts at 0x8000, so the bootloader survives |
| Emissions/MOT | Fuel and ignition untouched in stages 1–2; only IMA power numbers change |

## 9. What HTS adds over our tooling

| Capability | Ours | HTS |
|---|---|---|
| Locate and patch IMA tables in every J-series version | Yes (`patch_rwd.py --ref`) | Only if labelled; one definition per latest version |
| Build a valid RWD (cipher, 0x8400 balance, file sum) | Yes | Not needed: it writes directly |
| **Write a modified image to the PCM** | No: relies on HondaReflashTool, unproven on RBJ (header-1 unknown) | **Yes, supported, with recovery** |
| Full ROM read (incl. bootloader) | No | Probably (*unverified*) |
| Live PCM RAM read | No (blocked by design) | Debug build only (*unverified*) |
| IMA CAN decode and overrides | Yes (insight-live, logger v2) | No |
| CVT, DMCM, BECM | Read-only research | No (Hybrid Dumper is private) |

**Recommendation:** ask HTS the §3/§4 questions. If the RBJ definition labels the EV budget and the licence works for bench + car, buy the OpenPort (needed anyway) and an HTS licence, and use HTS for steps 3–7. Otherwise, buy only the OpenPort and run the plan with HondaReflashTool, keeping HTS as the fallback flasher if the canary fails.

## Sources

- [HTS VIP / CANBus flashing features](https://hondatuningsuite.com/vip/)
- [HTS Dealer licence ($500)](https://hondatuningsuite.com/product/vip-membership) · [Single Car licence](https://hondatuningsuite.com/product/single-car-license) · [Emergency definition request](https://hondatuningsuite.com/product/emergency-ecu-definition-request/) · [Additional computer](https://hondatuningsuite.com/product/additional-computer-activation/)
- [HTS getting started](https://hondatuningsuite.com/wiki/getting-started-the-basics-of-honda-tuning-suite/)
- [CR-Z forum: ZF1 ECU/IMA tweaking using HTS](https://www.crzforum.com/threads/zf1-ecu-ima-tweaking-using-hts.97488/) (engine + IMA slope edits on a CR-Z ECM)
- Project notes: [IMACAN_dumping_thread_findings.md](../analysis/crz-forum/IMACAN_dumping_thread_findings.md) (Hybrid Dumper, RAM reads, 0x10 vs 0x11), `insight/rwd-library/survey.txt`
