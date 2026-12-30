# Honda Insight ZE2: lithium IMA conversion

Replacing the Insight ZE2's tired NiMH IMA pack with a Renault Captur E-Tech 1.2 kWh lithium pack, and working out
how far the stock IMA system can be kept or replaced along the way. This repository holds the design options, the
CAN analysis they rest on, and the tools used to get it.

| | |
|---|---|
| Car | Honda Insight ZE2 (JDM), stock IMA: PCM, MCM, MPI (inverter power stage), DC-DC, junction board and contactors |
| Pack | Renault Captur E-Tech 1.2 kWh, 2 x 34S modules (removable), own master/satellite BMS |
| Configurations | 34S2P, about 130 V (close to the stock 100.8 V NiMH window); or 68S, about 260 V |

> Nothing here has been built or tested on a car yet. Each design folder carries its own status and warnings.

## The options

| | A. MCM spoof board | B. MCM replacement board ("Open-sight") | C. ZombieVerter + Toyota/Lexus inverter |
|---|---|---|---|
| Folder | [`boards/mcm-spoof`](boards/mcm-spoof) | [`boards/mcm-replacement`](boards/mcm-replacement) | stage 2 of A; plan in [`TODO.md`](TODO.md) |
| Idea | Keep the stock MCM; feed it believable cell taps, temperatures and current-sensor offset from the real pack | Replace the MCM: an on-board OpenInverter mini mainboard circuit drives the stock MPI, a controller speaks for the MCM on IMA-CAN and F-CAN | Replace the MCM and MPI: ZombieVerter VCU plus a Toyota/Lexus inverter with an OpenInverter logic board |
| Pack | 34S2P, ~130 V | 34S2P, ~130 V now; higher with a new DC-DC, if the MPI allows | 68S, ~260 V |
| Stock parts kept | everything | harness, MPI, DC-DC, junction board and contactors, relays | harness, PCM, dash |
| Power | stock MCM limits (~10 kW), more with voltage spoofing | set by the MPI, motor and fuse, not by MCM calibration | up to ~40 kW target |
| What's hard | the MCM's hidden logic: SoC resets, voltage cross-checks | motor control on OI firmware; MPI interface details | new inverter and DC-DC packaging; more wiring |
| Status | v0.11 design, firmware and tests; unbuilt | v0.2 routed with the OI mini built in, v0.1 with it socketed; STM32 and ESP32-C6 of each; unbuilt | planning, CAN groundwork done |

**Current plan (28 December 2026): option C with a custom VCU.** The stock MCM, MPI and DC-DC come out. An STM32G474 VCU speaks
for the MCM on IMA-CAN and F-CAN, a Gen3 Toyota Yaris inverter with an OpenInverter board drives the Honda motor, and the Captur
pack stays in its original 68S arrangement (about 240 V). The full outline, modifications and VCU design are in
[`docs/vcu-yaris-project.md`](docs/vcu-yaris-project.md). It is a design only.

Options A and B stay as reference. Their boards, firmware and tests supply parts of the VCU. The earlier recommendations in
[`docs/route-recommendation.md`](docs/route-recommendation.md) and [`docs/open-sight-integration.md`](docs/open-sight-integration.md)
predate this choice.

## Shared groundwork

| Folder | Contents |
|---|---|
| [`analysis/drive-logs-2026-12-01`](analysis/drive-logs-2026-12-01) | IMA-CAN and F-CAN drive logs synced to HDS video and narration; every ID decoded, DBC files for SavvyCAN; the 7 IMA-CAN frames the MCM sends |
| [`analysis/becm-can-map`](analysis/becm-can-map) | Contributed BECM (J550) per-byte CAN map, checked against the 1 Dec logs: `0x179` = charge then discharge limit at 1 W/LSB, `0x169` targets, `0x261` ±100 Nm, `0x231` B4–5 is not current |
| [`analysis/pcm-firmware`](analysis/pcm-firmware) | PCM/CVT firmware CAN tables, SOC bands gating EV cruise, EV-exit sequence from raw logs, MITM and MCM-recal assessment |
| [`analysis/firmware-j-series`](analysis/firmware-j-series) | JDM J-series PCM/CVT/DMCM/BECM firmware: BECM is the I-CAN gateway, `0x179` = BECM power limits, PCM torque clamp, EV rpm floor, CVT clamp torque; Peter Perkins' IMAC&C and HCH2 cross-check |
| [`analysis/ima-firmware`](analysis/ima-firmware) | firmware comparisons and target Program IDs, measured assist envelope, electric-cruise findings and stock-MCM pack integration |
| [`tools/insight-can-logger`](tools/insight-can-logger) | ESP32VWMITM firmware that logs F-CAN and IMA-CAN together and streams to SavvyCAN over Wi-Fi; tap (listen-only), diag and inline (MITM) modes |
| [`tools/insight-live`](tools/insight-live) | Desktop GUI for that board: live decoded data, OBD/UDS reads, PCM calibration viewer, override control with instant off |
| [`tools/ghidra`](tools/ghidra) | One command that decrypts every stock RWD and builds an analysed Ghidra 12.2 project from them (`python3 tools/ghidra/import_all.py`), and one that labels the PCM, CVT, motor ECU and battery ECU programs and exports them as C with their calibration tables (`python3 tools/ghidra/export_c.py`) |
| [`docs/route-recommendation.md`](docs/route-recommendation.md) | 9 Dec comparison of all routes against the firmware findings and the ~170 V MPI ceiling; recommends the stock MCM with a pack-input spoof and `0x231` SOC MITM |
| [`docs/measurements.md`](docs/measurements.md) | the measurements still needed before the swap, using a donor IPU on the bench and back-probing the running car |
| [`docs/vcu-yaris-project.md`](docs/vcu-yaris-project.md) | **Current plan:** project outline, modifications, VCU design and in-car test plan |
| [`docs/handover-2026-12-28.md`](docs/handover-2026-12-28.md) | Handover: current state, corrected facts and next steps |
| [`firmware/inverter`](firmware/inverter) | Patch for the OpenInverter firmware: signed current command with counter, CRC and timeout. PC-tested only |
| [`firmware/tuned-mcm`](firmware/tuned-mcm) | Battery logic, pack translator and 68S values for the tuned Honda MCM. PC-tested only, no loadable MCM file |
| [`firmware/vcu`](firmware/vcu) | VCU firmware, apart from the key-on exchange. PC-tested only |
| [`docs/tuned-mcm-design.md`](docs/tuned-mcm-design.md) | Design for keeping Honda's MCM with a 34S or 68S pack: standard pack CAN messages, stock and proposed values, fault behaviour. Nothing tested |
| [`docs/oi-motor-parameters.md`](docs/oi-motor-parameters.md) | OpenInverter motor settings from Honda's firmware, and how to find the resolver offset |
| [`TODO.md`](TODO.md) | the running list of captures, decode work and build steps |

## Layout

```
README.md               this overview
TODO.md                 running list
docs/                   shared write-ups (measurements)
analysis/               CAN log analysis
tools/                  logger firmware
boards/
  mcm-spoof/            option A: hw/ (KiCad + generators), firmware/, docs/, tests/
  mcm-replacement/      option B, "Open-sight": stm32/ and esp32/ (OI built in), socketed/ (OI mini plug-in), generator/, pin map
  vcu/                  option C, current plan: the VCU that takes the MCM's place
```

Each board folder is self-contained: its README covers how it works, ordering and building from source.

## Feedback

Issues and pull requests welcome, especially from anyone who has done IMA or OpenInverter work. Criticism of the
whole approach is fine too.

## Licence

The spoof board's hardware is [CERN-OHL-P-2.0](LICENSES/CERN-OHL-P-2.0.txt) and its tests and image scripts are
[MIT](LICENSES/MIT.txt). The replacement board is
[CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/), because it contains the OpenInverter mini mainboard
circuit by Johannes Huebner / openinverter.org, which is CC BY-SA. The inverter firmware patch is
[GPL-3.0-or-later](LICENSES/GPL-3.0-or-later.txt), like OpenInverter itself. [`LICENSE`](LICENSE) lists which folders fall
under which.
