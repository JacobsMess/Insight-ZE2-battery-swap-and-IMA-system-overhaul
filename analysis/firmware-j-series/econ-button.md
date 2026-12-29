# What the ECON button changes

Read from PCM 37805-RBJ-3150, CVT 37806-RBJ-3150, DMCM 1K001-RBJ-J040 and BECM 1K101-RBJ-J060 on 29 Dec 2026.
V = read in the code or seen in the logs, I = inferred.

## Signal

- Input: F-CAN `0x221` B2 bit 7 [V]. In the 1 Dec log it matches `0x320` in 19,879 of 19,885 frames; the other 6 are at button presses, where the slower `0x320` lags. (B2 is the third byte, D3 in the log files.)
- PCM: decoded at 0x3C574 into `6CE0`; state flag `7758`. A lost message counts as ECON off [V].
- `0x320` B2 bits 5:4 is the PCM's reply (2 = on, 1 = off), not the button itself [V].
- The CVT and the BECM read `0x221` directly. The DMCM receives neither frame, so ECON cannot reach it [V].

## PCM

| Item | ECON off | ECON on |
|---|---|---|
| Pedal map (used at 0x5AC46) | 0xE910 | 0xE8FC. Blends in over 1 s, out over 0.5 s (cal 0xE8F8/0xE8FA). 15 % pedal below 60 km/h: 7 % load instead of 14 %; same from about 70 % pedal |
| Load cap (0x5AEDA) | none | map 0xEF30. Below 3,500 rpm only; at 2,000 rpm requests of 25–48 % load are held at 25 % |
| Extra regen from brake pressure | 0x1BA58 / 0x1BA6C | 0x1BA44 / 0x1BA30: up to 1 kW more at 40–70 km/h, only above half signal |
| Cruise acceleration target | 0x1CED4 / 0x1CEC8 | 0x1CEBC |
| Cruise load steps | 0x1E928 | 0x1E93C |

- Electric cruise: no permit reads ECON. The pedal exit uses driver demand after the ECON pedal map, so the same foot position asks for less and holds electric cruise longer [V logic, not road-tested].
- Cruise and power assist are triggered by pedal load after the ECON pedal map but before the load cap [V].
- No ECON check was found in auto stop.

## CVT

0x6351C picks 0x1AF74 (off) or 0x1AF60 (on), with the same values and ramps as the PCM pedal maps [V].
**Change the PCM and CVT copies together.**

## Battery ECU (inside the MCM)

`0x221` is decoded at 0x55330 into `807FA0`. Only the battery fan functions use it (0x17B7C, 0x18C34, 0x1A4D4): the
fan level limit differs by about 3–4 points at low speed with a quiet cabin blower. State of charge and the `0x179`
power limits do not depend on ECON [V].
