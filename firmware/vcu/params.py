#!/usr/bin/env python3
"""Make the VCU's settings block, params.bin, for flash address 0x0800F000. It writes a file and flashes nothing.

    ./params.py --stage 1 params.bin
    ./params.py --dual --mpi 1 --mpi-v-scale 1.38 params.bin      # dual-mode board
"""
import argparse
import struct

ADDRESS = 0x0800F000


def crc32(words):    # the STM32 CRC unit's, as in src/oi.c
    crc = 0xFFFFFFFF
    for w in words:
        crc ^= w
        for _ in range(32):
            crc = (crc << 1 ^ (0x04C11DB7 if crc & 0x80000000 else 0)) & 0xFFFFFFFF
    return crc


def block(a):        # params_t in src/params.h
    b = struct.pack("<4I5f", 0x32554356, a.stage, a.commissioning, a.half_volts, a.idle_charge_w, a.max_rpm, a.dcdc_mv_per_a, a.dcdc_zero_mv, a.vlo_low_pct)
    if a.dual:
        b = struct.pack("<I", 0x31444356) + b[4:]
        b += struct.pack("<2I4f16f", a.mpi, a.nimh, a.mpi_v_scale, a.mini_full_v, a.mini_tmp_zero, a.mini_tmp_per_c, *a.tap_open, *a.tap_gain)
    return b + struct.pack("<I", crc32(struct.unpack(f"<{len(b) // 4}I", b)))


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--stage", type=int, choices=range(6), default=0, help="torque and power limits, design section 13.3")
    p.add_argument("--commissioning", type=int, choices=(0, 1), default=1, help="1: report a fixed 36 %% SOC")
    p.add_argument("--half-volts", type=int, choices=(0, 1), default=1, help="1: 0x111 carries half the real voltage")
    p.add_argument("--idle-charge-w", type=float, default=0, help="0-1000")
    p.add_argument("--max-rpm", type=float, default=3000, help="no torque above this; 500-6500")
    p.add_argument("--dcdc-mv-per-a", type=float, default=0, help="current sensor at the processor pin; 0 = none")
    p.add_argument("--dcdc-zero-mv", type=float, default=1667)
    p.add_argument("--vlo-low-pct", type=float, default=0, help="time the DC-DC's voltage input is pulled low, 0-100; 0 = left alone")
    d = p.add_argument_group("dual-mode board only")
    d.add_argument("--dual", action="store_true", help="settings for the dual-mode board; the two boards refuse each other's")
    d.add_argument("--mpi", type=int, choices=(0, 1), default=0, help="0: Yaris inverter. 1: OI mini and Honda's MPI")
    d.add_argument("--nimh", type=int, choices=(0, 1), default=0, help="1: Honda's own pack. Needs --mpi 1 --half-volts 0")
    d.add_argument("--mpi-v-scale", type=float, default=1, help="real volts per volt on C20: 1 = stock, about 1.38 with the MPI's divider changed; 0.9-1.6")
    d.add_argument("--mini-full-v", type=float, default=400, help="bus voltage at 100 %% duty to the OI mini; 200-600")
    d.add_argument("--mini-tmp-zero", type=float, default=0.6968, help="temperature duty at 0 C, for snshs 4 (PT1000)")
    d.add_argument("--mini-tmp-per-c", type=float, default=0.001162)
    d.add_argument("--tap-open", type=float, nargs=8, default=[8192] * 8, metavar="RAW", help="block monitor: raw0 to raw8 with plug E out")
    d.add_argument("--tap-gain", type=float, nargs=8, default=[3.3 / 16384 * 61] * 8, metavar="V", help="block monitor: volts per raw count")
    p.add_argument("out")
    a = p.parse_args()
    if not (0 <= a.idle_charge_w <= 1000 and 500 <= a.max_rpm <= 6500 and 0 <= a.dcdc_mv_per_a < 1000 and 0 <= a.dcdc_zero_mv < 3300 and 0 <= a.vlo_low_pct <= 100):
        p.error("a value is out of range, and the VCU would fall back to its safe defaults")
    if not (0.9 <= a.mpi_v_scale <= 1.6 and 200 <= a.mini_full_v <= 600 and 0 <= a.mini_tmp_zero <= 1 and abs(a.mini_tmp_per_c) <= 0.02 and
            all(7000 < x < 9400 for x in a.tap_open) and all(0.01 < x < 0.015 for x in a.tap_gain)):
        p.error("a dual-mode value is out of range, and the VCU would fall back to its safe defaults")
    if a.nimh and not (a.dual and a.mpi and a.half_volts == 0 and a.dcdc_mv_per_a == 0):
        p.error("--nimh 1 needs --dual --mpi 1 --half-volts 0 and no DC-DC current sensor")
    with open(a.out, "wb") as f:
        f.write(block(a))
    print(f"{a.out}: write to 0x{ADDRESS:08X}")


if __name__ == "__main__":
    main()
