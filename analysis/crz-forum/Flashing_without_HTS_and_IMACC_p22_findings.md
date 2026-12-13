# CR-Z forum: "Flashing your ECU without needing HTS" (#1–#18) and IMAC&C page 22 (#757–#794)

Read 13 Dec 2026 from J's PDFs. Checked against PR 14/15 (calibration editor, preflight, Flash/Recover tab), PR 16, docs/pcm-flash-guide.md, docs/hts-guide.md.

## 1. Flashing route: PCMFlash module 12 (NEW)

FARMERGILES flashes his CR-Z PCM (37805-RTW-E060) with **PCMFlash + module 12 + a Scanmatik SM2 Pro**. His costs: dongle $40 and module 12 $185. A genuine SM2 Pro is the expensive part. He uses a **clone** SM2 Pro and doesn't know whether genuine PCMFlash works with it. He also mentions claims that clones can brick.

Module 12 support list ([scanmatik.ru PCM_module_list.pdf](https://scanmatik.ru/downloads/PCM_module_list.pdf)), Honda/Acura CAN:

| ECU | Ours? | Module 12 |
|---|---|---|
| Keihin PGM-FI SH7058 1 MB | **our J5x0/J6x0/3xxx PCM** | read / write / checksum |
| Keihin PGM-FI SH72543 2 MB | the 0x0E family | read / write / checksum |
| Keihin AT/CVT 512 KB | **our CVT 37806 (SH7055 512 KB)**, likely | read / write / checksum |
| Matsushita SH7058 / SH72543 | alt supplier | read / write / checksum |

### PCMFlash compared with our HondaReflashTool route (PR 15)

| | HondaReflashTool + OpenPort 2.0 (current) | PCMFlash 12 + SM2 Pro |
|---|---|---|
| Reads the car's ROM | **No.** Backup = the stock RWD for the exact cal ID | **Yes, full read**: a true backup of J's own PCM |
| Write input | Encrypted RWD built by patch_rwd.py | Raw .bin; fixes the checksum itself |
| Header-1 / "will it accept a modified file" | Unproven (canary test) | Proven on CR-Z with tuned ROMs |
| CVT | Not addressable (0x1D) | Listed (AT/CVT 512 KB) |
| Cost | Free + genuine OpenPort (~£150–180) | ~$225 software + SM2 Pro (genuine unknown here; clone risky) |
| Recovery | Re-flash stock RWD | Re-flash own read |

**Recommendation:** if J is buying an interface anyway, PCMFlash 12 is the better primary route: it gives a real read-back and a proven modified-ROM write. Keep HRT as a free fallback. Buy a **genuine** SM2 Pro (or check that PCMFlash accepts the OpenPort 2.0 before buying, *unverified*). Try it on the bench PCM first, as planned.

**Code impact (not built yet, YAGNI until J picks this route):** the calibration editor reads RWDs only. For PCMFlash it needs to (a) open a raw 1 MB .bin read (start 0x0, so cal at file offset = address), and (b) export a patched .bin. preflight.py would compare the read against the stock RWD's 0x8000+ area instead of a SHA backup. That's about 60 lines in calib.py/editor.py plus a flasher.py mode.

## 2. Other facts from the flashing thread

- **HTS single-user licence is withdrawn**; the dealer licence is now ~$700, and HTS needs internet ("server offline" otherwise). That updates docs/hts-guide.md ($500). HTS is now poor value for one car.
- **.khts files are plain zips**: rom .bin (uncompressed, unencrypted) + `clog` + `calid` text files. Any HTS tune shared on the forum can be read directly.
- FARMERGILES' Claude-built SM2 Pro command-line reader for MCM/BCM, and an ESP32-S3 telemetry display: known pattern, insight-live does the same.

## 3. FARMERGILES' tuned CR-Z ROM diff (IMAC&C #790), mapped onto our 3150

His HTS tune on E060 changed 42 regions. The IMA ones match our tables exactly (same axes and stock values; checked here):

| His (E060) | Ours (3150) | What it is | His change |
|---|---|---|---|
| 0x1B956 "power limit" 20×10 | **1B2A0** cruise assist map | rpm × intake vacuum, 1.5/3 kW-shaped torque | +21–28 % light rows, +54–86 % heavy rows, 1000–4000 rpm |
| 0x1BAE6 20×10 | **1B28C** cruise assist map (alternate) | same; chosen when flag 781C is set (same flag as EV budget 1BE80) | same |
| 0x1BCBC / 0x1BCC6 Q15 "ramps" | **1B268 / 1B25C** cruise assist SOC gain | gain vs SOC 40–75 % | [0, .33, .65, 1, 1] → [.35, .75, .90, 1, 1] (assist at lower SOC) |

- He read them as "assist power limits". They're actually the **light-load cruise assist request**, and his tune is field evidence that raising them gives more assist on a car with stock MCM limits.
- **Added to the editor (PR 16):** 1B28C and its SOC gain 1B25C. The editor previously had only the 1B2A0 half, so an edit could silently not apply when 781C is set. Now 26 tables. All four cruise-assist tables relocate in all 19 J-series and 3xxx images.
- The engine-side edits (torque→air ×1.10, MAF curve, flat byte tables, two thresholds → 32767) are CR-Z MT engine tuning. They aren't relevant to us.
- Caution from his diff: HTS's save changes 56 values by ±1 and clamps 62 Q15 0x8000 to 0x7FFF. Our patch_rwd only touches edited cells, so it doesn't do this.

## 4. IMAC&C page 22 (#757–#794), other items

- Peter's ESP32 MITM: 2 × MCP2515 (transceivers swapped for 3.3 V), firmware V03N (Wi-Fi AP, web UI). He wants someone to design the PCB. That matches our logger v2 inline mode; nothing to change.
- Peter reconfirms that manual IMA control needs an IMA-CAN harness splice (no plug-and-play). Same as our inline note.
- Ayshin's AI summary of the whole IMAC&C thread ("IMA Manual Control …", 327 KB attachment in #785) is the quickest prior-art read if J can download it.
- FARMERGILES: real one-pedal isn't possible on the stock ~5–6 Ah pack. Not relevant to a Captur pack.
