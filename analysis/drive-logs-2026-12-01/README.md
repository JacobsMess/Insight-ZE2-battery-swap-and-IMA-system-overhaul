# Insight ZE2 drive logs, 2026-12-01: sync and full decode

These logs were taken with [`tools/insight-can-logger`](../../tools/insight-can-logger) while HDS polled the IMA system, filmed on a phone with spoken commentary.

- The raw SavvyCAN logs (200 MB) and the videos are not in the repo. Everything derived from them is.
- To rebuild the outputs: `python3 sync_signals.py <can1.csv> <can2.csv> synced`, then `events.py` and `plot_drives.py`.
- The scripts need `pandas`, `cantools` and `matplotlib`. `hds_indicators.py` also needs `scipy` and `ffmpeg`.

## Which log is which

| Log | Bus | Video | Offset (`video_t = log_t + offset`) | Length |
|---|---|---|---|---|
| `Insight ZE2 can1.csv` | **IMA-CAN** (PCM ↔ IMA, 19 IDs) | `20261201_162118.mp4` | **+91.0 s** | 690 s |
| `insight ze2 can2.csv` | **F-CAN** (40 IDs plus HDS UDS) | `20261201_163523.mp4` | **−14.4 s** | 801 s |

- The offsets were fitted from HDS screen readings: rpm, torque, current, voltage and VSS. They are accurate to about ±0.5 s.
- **Your narration confirms them** (`narration_aligned.csv` puts every spoken line next to the logged signals):
  - "Clearing frames" at video1 1:31 is the first logged frame (+91 s).
  - "HDS disconnected" at video2 12:51 is the last HDS reply (video 771.5 s).
  - All six gear changes in video1 match IMA-CAN 0x13D to within 0.5 s, and every P/R/N/D change in video2 matches F-CAN 0x191 to within 1 s.
  - "ECON mode on" (video2 5:14), "Handbrake on" (12:31) and every "Auto Stop" also line up.
- The wall clocks agree. can1 ran 16:22:49–16:34:19 and can2 ran 16:35:09–16:48:29.
- can2 has two logger dropouts: 1.42 s at log 222.9 s and 0.72 s at log 245.4 s.
- The HDS indicator lights (Fuel Cut Req, ENG SPD UP REQ, IDLE STOP PERMIT, Brake) were read automatically from every video frame at 5 fps with `hds_indicators.py`.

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

**HDS did not flag it.** The HDS request rows **never changed**: Fuel Cut Req and ENG SPD UP REQ stayed OFF in every frame of both videos, and IDLE STOP PERMIT stayed ON. Whatever HDS item you remember, it isn't on this data list.

| Log | Episodes (video time) | Torque | SOC sent to PCM |
|---|---|---|---|
| can1 | 414–421, 476–481, 531–533, **623–637**, 647–649, **676–684**, 688–689 s | +12 to +36 Nm, 2–5.6 kW | 69 → 52 % |
| can2 | 629–631, 652–654, 662–663 s | +13 to +29 Nm | 71–73 % |

The full list is in `events.csv`. It also lists 36 decel fuel cuts, 7 auto-stops and the SOC jumps.

**Who decides.** The PCM decides; the IMA side only enables it.

- **Every EV episode happened with the SOC the IMA reports (0x231) between 52 and 75 %.**
- None happened in 5+ minutes of driving at 30–45 % SOC before the BCM reset the SOC to 75 %. That reset happened in both logs: video1 at 255.6 s, video2 at 216.9 s.
- None happened after the SOC dropped to 25 % at video1 722–729 s.
- The threshold therefore sits somewhere between 45 and 52 %. This is a correlation from about 20 minutes of driving, not a controlled test.

**Control from the ZombieVerter.** It owns the MCM-side frames, so it has two levers:

1. **0x231 / 0x307 SOC** (× 0.01 %). Report ≥ 60 % to permit EV cruise and < 45 % to prevent it. Leave it at the real Captur SOC otherwise.
2. **0x141 max available torque** caps what the PCM will ask for, including in EV cruise.

It cannot force EV cruise on: the fuel cut and VCM flags come from the PCM. Test by replaying 0x231 at a fixed SOC through the MITM board before relying on it.

## What the narration taught us

| You said | What the logs show |
|---|---|
| P / R / N / D (both videos) | **IMA-CAN 0x13D D5 bits 7:5**: 4 = P, 2 = N, 1 = D, 0 = R. 0x147 D4 reads 0xFF in reverse. On F-CAN, 0x191 D1. A fifth position (0x191 D1 = 0x50) was used at video2 232–279, 338–524 and 694–701 s without being narrated; probably S. |
| "ECON mode on", video2 5:14 | **F-CAN 0x320 D3**: bit5 = ECON on, bit4 = off. On at 315.6 s, off 392–685 s, then on again. |
| "Handbrake on", video2 12:31 | **F-CAN 0x164 D1 bit2** at 751.8 s, and 0x405 D3 bit5 0.3 s later (probably the warning lamp). |
| Brake presses, video1 1:42–1:44 | **Not on IMA-CAN at all.** It is on F-CAN 0x17C D5 bit0, which matches the HDS brake light 98 %. |
| "Engine only", "Assist", "Regen only", "Engine charging the battery" | **F-CAN 0x1CF D6 gauge mode**: 4 engine only, 1 or 3 assist, 2 regen, 5 charging, 0 auto-stop. 0x1CF D2 holds the dash battery bars (1–6) plus the AUTO STOP lamp (bit5). |
| "Battery is full", video2 5:50 | Dash battery bars at 6; the SOC sent to the PCM is 74 %, after the jump at 216.9 s. |
| "Battery's empty", video1 12:22 | The SOC sent to the PCM had just dropped 53 → 40 → 25 % at 722–729 s. The engine then charges at about −21 Nm, which matches "engine's charging battery". |
| "[inaudible] the engine", video1 11:12 | 4 s before the 676–684 s EV-cruise episode. |

## Other events

- **Auto-stops** (engine at 0 rpm):
  - video1: 296–334, 568–583, 587–592 and 724–729 s.
  - video2: 596–597, 608–611 and 719–724 s.
  - Each restart is the PCM asking for +80 to +95 Nm at 0 rpm for about 1 s, with 0x115 mode 0x21.
- **Extremes:**
  - Torque request: −83.9 to +94.5 Nm.
  - Battery power: −6.9 to +9.1 kW. Battery current: −60 to +108 A.
  - HV bus: 81.9 to 131.6 V.
- **The OEM BCM SOC is unreliable.** It jumps 32.7 → 75.0 %, then later 53 → 40 → 25 %.
- **Gear selector** (F-CAN 0x191): reverse at video2 10–18 s and 726–738 s, neutral around 286 s, park at the end.

## Transmitters on IMA-CAN

| Group | Drift | IDs |
|---|---|---|
| PCM | −108.5 ppm | 0x115, 0x12F, 0x14B, 0x14D, 0x173, 0x17D, 0x24F, 0x318, 0x383 |
| IMA_B (MCM) | −42.2 ppm | 0x111, 0x141, 0x169, 0x179, 0x231, 0x261, 0x307 |
| CVT (third transmitter) | −148 ppm | 0x13D, 0x147, 0x41B |

**This corrects my last write-up.** The third group carries the gear position, a byte that behaves like CVT fluid temperature, and an echo of the PCM's engine torque. Honda runs the ZE2 CVT from the PCM (its service bulletins describe "PCM-CVT software", e.g. NHTSA SB-10043717), so this is most likely the CVT half of the PCM, not the BCM.

**For the ZombieVerter: transmit only the 7 IMA_B IDs.** Leave 0x13D, 0x147 and 0x41B to the car. Copy the constant bytes from the log, and keep the counter and checksum correct.

The byte-by-byte decode of every ID on both buses is in **`id_map.md`**, `ima_can.dbc` and `fcan.dbc`.

## Next capture

Key on, engine off, MCM connector unplugged, logging both buses. Only the 7 IMA_B IDs should disappear. If 0x13D, 0x147 and 0x41B also go, the third group is inside the IPU after all.

## Files

| File | Contents |
|---|---|
| `id_map.md` | Every ID and byte on both buses, and the HDS row ↔ CAN mapping |
| `ima_can.dbc`, `fcan.dbc` | Decodes for SavvyCAN and cantools; all 19 and all 40 IDs |
| `events.csv` | EV cruise, decel fuel cut, auto-stop and SOC jumps, in log and video time |
| `narration_aligned.csv`, `narration_align.py` | Each spoken line with the logged signals over the next 3 s |
| `synced/*.csv` | 10 Hz decoded signals with `video_t` and wall-clock columns |
| `can1_overview.png`, `can2_overview.png` | Overview plots; grey = engine stopped |
| `savvy_csv.py` | CSV loader: drops pre-sync frames, unwraps the timestamps, Honda checksum |
| `hds_uds_decode.py` | HDS UDS reassembly and decode |
| `hds_indicators.py` | Reads the four HDS indicator lights from the video |
| `sync_signals.py`, `events.py`, `plot_drives.py` | Rebuild the CSVs, the event list and the plots |
| `test_analysis.py` | Tests, run with `pytest -q` |
