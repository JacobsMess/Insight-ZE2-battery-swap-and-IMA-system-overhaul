# Insight ZE2 drive logs, 2026-12-01: sync and full decode

These logs were taken with [`tools/insight-can-logger`](../../tools/insight-can-logger) while HDS polled the IMA system, filmed on a phone with spoken commentary.

- The raw SavvyCAN logs (200 MB) and the videos are not in the repo. Everything derived from them is.
- To rebuild the outputs: `python3 sync_signals.py <can1.csv> <can2.csv> synced`, then `events.py` and `plot_drives.py`.
- An independent review of this analysis (ChatGPT, 2026-12-01) was checked against the logs and folded in. It found the P0A7F code, five extra HDS fields and four F-CAN signals. It also showed where earlier claims went further than the data; those claims are corrected below. Its remaining claims are noted where they stand.
- [`TODO.md`](../../TODO.md) (repo root) lists what to capture, decode and build next.
- The scripts need `pandas`, `cantools` and `matplotlib`. `hds_indicators.py` also needs `scipy` and `ffmpeg`.

## Which log is which

| Log | Bus | Video | Offset (`video_t = log_t + offset`) | Length |
|---|---|---|---|---|
| `Insight ZE2 can1.csv` | **IMA-CAN** (PCM ↔ IMA, 19 IDs) | `20261201_162118.mp4` | **+91.0 s** | 690 s |
| `insight ze2 can2.csv` | **F-CAN** (40 standard IDs plus 4 HDS diagnostic IDs) | `20261201_163523.mp4` | **−14.4 s** | 801 s |

- The offsets were fitted from HDS screen readings: rpm, torque, current, voltage and VSS. They are accurate to about ±0.5 s.
- **Your narration confirms them** (`narration_aligned.csv` puts every spoken line next to the logged signals):
  - "Clearing frames" at video1 1:31 is the first logged frame (+91 s).
  - "HDS disconnected" at video2 12:51 is the last HDS reply (video 771.5 s).
  - All six gear changes in video1 match IMA-CAN 0x13D to within 0.5 s, and every P/R/N/D change in video2 matches F-CAN 0x191 to within 1 s.
  - "ECON mode on" (video2 5:14), "Handbrake on" (12:31) and every "Auto Stop" also line up.
- The wall clocks agree. can1 ran 16:22:49–16:34:19 and can2 ran 16:35:09–16:48:29.
- can2 has three logger dropouts: 0.16 s at log 218.0 s, 1.42 s at 222.9 s and 0.72 s at 245.4 s.
- The HDS indicator lights (Fuel Cut Req, ENG SPD UP REQ, IDLE STOP PERMIT, Brake) were read automatically at 5 fps with `hds_indicators.py`. They were legible in about 71 % of video 1 and 42 % of video 2; the rest is off-screen or blurred.
- Both logs came in on the logger's bus 0, because its bus 1 wasn't receiving. The logger firmware now diagnoses that (see `tools/insight-can-logger`).

## Engine off, motor driving ("EV cruise")

**What it is.** This is the ZE2's all-cylinder-idle cruise.

- The PCM cuts fuel and closes the valves on every cylinder (VCM).
- It asks the IMA motor for positive torque to hold speed.
- The crank still turns, but no fuel is burned.

**How to see it on IMA-CAN.** All three PCM signals below are present at once:

| Signal | Location |
|---|---|
| Fuel cut | 0x17D D3 bit0 (also 0x14B D1 bit1, and 0x14D D2 = 0) |
| All-cylinder idle | 0x173 D2 bit7 |
| Positive torque request | 0x115 D2D3 > 0 |

**How to see it in HDS UDS (can2).** Module 04, DID 2112 byte p28 bit0 shows fuel cut. It is combined with a positive torque target.

**HDS did not flag it.** The HDS request rows never changed in any frame where they were legible: Fuel Cut Req and ENG SPD UP REQ stayed OFF and IDLE STOP PERMIT stayed ON. These are requests from the IMA side, not the PCM's actual fuel cut.

| Log | Episodes (video time) | Torque | SOC sent to PCM |
|---|---|---|---|
| can1 | 414–421, 476–481, 531–533, **623–637**, 647–649, **676–684**, 688–689 s | +12 to +36 Nm, 2–5.6 kW | 69 → 52 % |
| can2 | 629–631, 652–654, 662–663 s | +13 to +29 Nm | 71–73 % |

The full list is in `events.csv`. It also lists 36 decel fuel cuts, 7 auto-stops and the SOC jumps.

**Who decides.** The PCM decides.

- Every EV episode happened while the IMA-reported SOC (0x231) was between 51.7 and 72 %.
- None happened in 5+ minutes of driving at 30–45 % SOC before the SOC jumped to 75 %, or after it fell to 25 %.
- **This does not establish a threshold.** The low-SOC and high-SOC stretches also differ in:
  - charge management
  - recent load
  - road
  - the battery fault state (P0A7F, below, set at the jump in video 2)

  The capture can't separate these, so there is no measured threshold, hysteresis or proof of cause.

**What the ZombieVerter could try.** It will own the MCM-side frames, so the SOC in **0x231 / 0x307** (× 0.01 %) and the **0x141 available torque** are the obvious things to vary. It cannot force EV cruise: the fuel cut and VCM flags come from the PCM. Treat SOC spoofing as an experiment. Replay 0x231 at fixed values through the MITM board and watch fuel cut before building on it.

## Battery fault code: pending P0A7F

HDS also polled DTCs: `19 02 04` (pending) and `19 02 08` (confirmed).

- **Address 03 reports `59 02 4E 0A 7F 03 06`**: P0A7F (hybrid battery pack deterioration), failure type 03, status 06. That status means pending, and failed this operation cycle, but not confirmed.
- It appears in 109 replies, from **video 2 3:41.6** on. The poll just before (about 3:36.5) was clean.
- The SOC jumped 45 → 75 % at **3:36.9**, between those two polls.
- No confirmed DTCs. Address 04 reported none, and HDS stopped polling 04 for DTCs at video 216.5 s.

**What it means here.** The OEM NiMH pack is worn. Its controller has seen it deteriorate, and that explains the SOC jumps in both drives. Everything after the jump was recorded with the IMA controller in that state, so these logs are not a reference for healthy charge management.

**What it means for stage 2.** The code lives in the IMA controller that the ZombieVerter replaces, and the pack goes with it. Honda bulletin 14-064 covers the same code on 2010–12 Insights; whether it applies to this JDM car is unchecked.

Every reply, with video time, is in `synced/can2_hds_dtc_replies.csv`.

## What the narration taught us

| You said | What the logs show |
|---|---|
| P / R / N / D (both videos) | **IMA-CAN 0x13D D5 bits 7:5**: 4 = P, 2 = N, 1 = D, 0 = R. 0x147 D4 reads 0xFF in reverse. On F-CAN, 0x191 D1. A fifth position (0x191 D1 = 0x50) was used at video2 232–279, 338–524 and 694–701 s without being narrated; probably S. |
| "ECON mode on", video2 5:14 | **F-CAN 0x320 D3**: bit5 = ECON on, bit4 = off. On at 315.6 s, off 392–685 s, then on again. |
| "Handbrake on", video2 12:31 | **F-CAN 0x164 D1 bit2** at 751.8 s, and 0x405 D3 bit5 0.3 s later (probably the warning lamp). |
| Brake presses, video1 1:42–1:44 | **No dedicated brake bit on IMA-CAN.** 0x115 mode and 0x147 state correlate only because they change as the car stops. On F-CAN, brake is 0x17C D5 bit0, matching the HDS brake light 99.6 %. F-CAN 0x1AA D6D7 looks like brake pressure. |
| "Engine only", "Assist", "Regen only", "Engine charging the battery" | **F-CAN 0x1CF D6 dash display mode**: 4 engine only, 1 or 3 assist, 2 regen, 5 charging, 0 auto-stop. It is a display state that lags transitions; mode 5 has fuel cut in 45 % of samples. Use rpm, fuel cut, torque and power for the real energy flow. 0x1CF D2 holds the dash battery bars (1–6) plus the AUTO STOP lamp (bit5). |
| "Battery is full", video2 5:50 | Dash battery bars at 6; the SOC sent to the PCM is 74 %, after the jump at 216.9 s. |
| "Battery's empty", video1 12:22 | The SOC sent to the PCM had just dropped 53 → 40 → 25 % at 722–729 s. The engine then charges at about −21 Nm, which matches "engine's charging battery". |
| "[inaudible] the engine", video1 11:12 | 4 s before the 676–684 s EV-cruise episode. |

## Other events

- **Auto-stops** (engine at 0 rpm):
  - video1: 296–334, 568–583, 587–592 and 724–729 s.
  - video2: 596–597, 608–611 and 719–724 s.
  - Each restart is the PCM asking for +80 to +95 Nm at 0 rpm for about 1 s, with 0x115 mode 0x21.
- **Extremes.** Separate drives, so the columns aren't comparable sample-for-sample:

  | Quantity | can1, IMA-CAN | can2, HDS replies |
  |---|---|---|
  | Torque request | −83.9 to +94.5 Nm | −56.0 to +80.8 Nm |
  | Inverter DC voltage | 81.9 to 131.6 V | 90.2 to 130.4 V |
  | Battery voltage | — | 90.8 to 130.7 V |
  | Battery power | −6.9 to +9.1 kW | −7.3 to +10.1 kW |
  | Battery current | about −53 to +111 A (power ÷ voltage) | −60.2 to +108.3 A (sensor) |
- **The OEM BCM SOC is unreliable.** It jumps 32.7 → 75.0 %, then later 53 → 40 → 25 %.
- **Gear selector** (F-CAN 0x191): reverse at video2 10–18 s and 726–738 s, neutral around 286 s, park at the end.

## Transmitters on IMA-CAN

| Group | Drift | IDs |
|---|---|---|
| PCM | −108.5 ppm | 0x115, 0x12F, 0x14B, 0x14D, 0x173, 0x17D, 0x24F, 0x318, 0x383 |
| IMA_B (MCM) | −42.2 ppm | 0x111, 0x141, 0x169, 0x179, 0x231, 0x261, 0x307 |
| CVT (third transmitter) | −148 ppm | 0x13D, 0x147, 0x41B |

The third group carries the gear position, a slowly warming byte, and an echo of the PCM's engine torque. Honda runs the ZE2 CVT from the PCM (its bulletins describe "PCM-CVT software", e.g. NHTSA SB-10043717), so it is probably the CVT side of the PCM. **Which board physically sends it is unverified:** clock grouping shows three oscillators, not where they live.

**Working assumption for the ZombieVerter:** transmit the 7 IMA_B IDs, and leave 0x13D, 0x147 and 0x41B to the car. Copy the constant bytes from the log, and keep the counter and checksum correct. The unplugged-MCM capture ([`TODO.md`](../../TODO.md)) settles it.

The byte-by-byte decode of every ID on both buses is in **`id_map.md`**, `ima_can.dbc` and `fcan.dbc`.

## Next capture

Key on, engine off, MCM connector unplugged, logging both buses. Only the 7 IMA_B IDs should disappear. If 0x13D, 0x147 and 0x41B also go, the third group is inside the IPU after all.

## Files

| File | Contents |
|---|---|
| `id_map.md` | Every ID and byte on both buses, and the HDS row ↔ CAN mapping |
| `ima_can.dbc`, `fcan.dbc` | Decodes for SavvyCAN and cantools; all 19 and all 40 IDs |
| `events.csv` | EV cruise, decel fuel cut, auto-stop and SOC jumps, in log and video time |
| `synced/can2_hds_dtc_replies.csv` | Every HDS DTC reply, with video time |
| `narration_aligned.csv`, `narration_align.py` | Each spoken line with the logged signals over the next 3 s |
| `synced/*.csv` | 10 Hz decoded signals with `video_t` and wall-clock columns |
| `can1_overview.png`, `can2_overview.png` | Overview plots; grey = engine stopped |
| `savvy_csv.py` | CSV loader: drops pre-sync frames, unwraps the timestamps, Honda checksum |
| `hds_uds_decode.py` | HDS UDS reassembly, data-list and DTC decode |
| `hds_indicators.py` | Reads the four HDS indicator lights from the video |
| `sync_signals.py`, `events.py`, `plot_drives.py` | Rebuild the CSVs, the event list and the plots |
| `test_analysis.py` | Tests, run with `pytest -q` |
