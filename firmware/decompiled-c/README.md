# Honda Insight ZE2 firmware as C

Decompiled by Ghidra 12.2 from the stock images. Four ECUs:

| Program | ECU | Chip |
|---|---|---|
| 37805-RBJ-3150 | Engine ECU (PCM). Decides fuel cut, EV cruise and motor torque | SH7058, big-endian |
| 37806-RBJ-3150 | CVT gearbox ECU | SH7055, big-endian |
| 1K001-RBJ-J040 | Motor ECU (DMCM, inside the MCM box) | V850E, little-endian |
| 1K101-RBJ-J060 | Battery ECU (BECM, inside the MCM box). SOC, power limits, torque limits, IMA-CAN gateway | M32R, big-endian |

Each has three files:

- `X_key.c`: only the functions already identified. Start here.
- `X_calibration.c`: every table with its axes and values, and every single calibration value the code reads.
- `X.c`: the whole program (1.3 to 3.6 MB).

`parts/` holds the identified functions split into small files.


## Names

- `[verified]`: read in the code, or matched to logged CAN traffic.
- `[inferred]` and names ending `_inf`: a best guess from context. Check before relying on it.
- `FUN_`, `DAT_`, `LAB_`, `local_`, `iVar1`: Ghidra's own names, meaning unknown. The hex is the address.
- `cal_xxxxx`, `map1d_xxxxx`, `map2d_xxxxx`: calibration at that address, meaning unknown.
- `rx_` and `tx_`: decoded from, or packed into, the CAN message with that ID.

## Units

- Torque: 0.02 Nm per bit on CAN and in the PCM. 0.049 Nm (0.02 x 245/100) inside the CVT ECU. 0.01 Nm, or Nm x 256 where the name ends `_q8`, in the motor ECU.
- State of charge 0.01 %. Power W. Speed km/h. Temperature 0.1 C.
- HV voltage: 0.05 V. V x 256 where the name ends `_q8`.
- Battery ECU: voltage 0.01 V (per block of 12 cells, 7 blocks), current 0.01 A, positive = discharge. `chg_` limits are negative watts, `dis_` limits positive. Most values come with a status: 1 = valid, 0 = not received yet, 2 or 4 = not trusted now, 8 = failed.
- Positive motor torque and power is assist (discharge), negative is regen (charge).
- Gains are usually 0x8000 = 1.0 in the PCM and CVT, and 0x4000 = 1.0 in the motor ECU.

## Limits

- This is for reading. It won't build into working firmware.
- The images start at 0x8000 (PCM, CVT) and 0x10000 (motor and battery ECU). The boot code below that isn't in Honda's files.
- Types and signedness are Ghidra's guesses. Trust the table types in the calibration file more.
- A plain number such as `0x1a184` in an address sum is a calibration address: look it up in the calibration file.
- `extraout_r0` is the value the call just before it returned. `in_r0` and `unaff_r9` are registers Ghidra couldn't explain, mostly in interrupt and task-switch code.
- PCM function 0xa0b58 (operating system code) didn't decompile.
- Tables marked "no direct reference" were found by their shape and may be reached through a pointer or not be tables.
- `in_C` in the battery ECU is the carry bit of the status word, read when interrupts are switched off and on.
