#!/usr/bin/env python3
"""Make the VCU's settings block, params.bin, for flash address 0x0800F000. It writes a file and flashes nothing.

    ./params.py --stage 1 params.bin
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
    return b + struct.pack("<I", crc32(struct.unpack("<9I", b)))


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
    p.add_argument("out")
    a = p.parse_args()
    if not (0 <= a.idle_charge_w <= 1000 and 500 <= a.max_rpm <= 6500 and 0 <= a.dcdc_mv_per_a < 1000 and 0 <= a.dcdc_zero_mv < 3300 and 0 <= a.vlo_low_pct <= 100):
        p.error("a value is out of range, and the VCU would fall back to its safe defaults")
    with open(a.out, "wb") as f:
        f.write(block(a))
    print(f"{a.out}: write to 0x{ADDRESS:08X}")


if __name__ == "__main__":
    main()
