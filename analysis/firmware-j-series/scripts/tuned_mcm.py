#!/usr/bin/env python3
"""Checks and tables for docs/tuned-mcm-design.md. Reads the committed stock files.

    python3 tuned_mcm.py                     # check stock values, IDs and frames, then print the proposed tables
    python3 tuned_mcm.py --write             # also write the 68S value files for the motor ECU and the PCM
    python3 tuned_mcm.py --write --ratio 1.37    # with the MPI sense ratio measured on the bench

The proposed power maps are model estimates (motor_model.py), not measurements. Needs numpy.
"""
import argparse
import json
import re
import struct
import sys

import numpy as np

import motor_model as m

FW = m.REPO / "firmware/stock-rwd/1_Most_important"
LOGS = m.REPO / "analysis/drive-logs-2026-12-01"
DIVIDER = 513 / 13                              # MPI sense chain, 5 x 100k + 13k
R33 = 13 * 33 / 46                              # 13k with 33k across it
SCALE = (500 + R33) / R33 / DIVIDER             # nominal; replace with the bench figure

# name: (file, byte order, {address: (format, stock values)})
STOCK = {
    "BECM": ("MCM_BECM_battery_1K101/1K101-RBJ-J060-M1.rwd", ">", {
        0x1066E: ("2h", (16500, 5600)), 0x1068A: ("3h", (801, 801, 5880)), 0x10680: ("3h", (21, 8, 6)),
        0x10694: ("h", (16500,)), 0x10B12: ("h", (200,)), 0x10B18: ("h", (1000,)), 0x10B1C: ("2h", (13800, 4400)),
        0x10B9A: ("3h", (100, 13440, 2073)), 0x10BC2: ("2h", (7400, 7000)), 0x12268: ("h", (8400,)),
        0x12270: ("h", (13440,)), 0x123B0: ("2h", (10000, -10000)), 0x104B4: ("i", (1170000,)),
        0x10ADE: ("h", (750,))}),
    "DMCM": ("MCM_DMCM_motor_1K001/1K001-RBJ-J040-M1.rwd", "<", {
        0x1890C: ("6h", (1680, 1900, 2234, 2688, 2688, 2688)), 0x18D14: ("2h", (10000, -10000)),
        0x1A03C: ("3i", (18893, 12800, 44057)), 0x1A330: ("i", (4259840,)), 0x1A338: ("2i", (2560, 2560)),
        0x18B10: ("6h", (1680, 1900, 2234, 2688, 2688, 2688)), 0x18B1C: ("6h", (1680, 2234, 2688, 2688, 2688, 2688)),
        0x1A076: ("2h", (4779, -4551)), 0x1A1E8: ("i", (14080,))}),
    "PCM": ("PCM_37805/37805-RBJ-3150-M1.RWD", ">", {
        0x18338: ("h", (13000,)), 0x18372: ("h", (-10700,)), 0x1824C: ("2h", (5000, -5000)),
        0x1820C: ("8h", (500, 1000, 1500, 3000, 3500, 6000, 6200, 6300)),
        0x1822C: ("8h", (4974, 9215, 10000, 10000, 8939, 6996, 6763, 0)),
        0x17E48 + 74: ("3h", (14000, 14000, 14000))}),
}
PACK_IDS = (0x3A0, 0x3A1, 0x3A2, 0x3A3, 0x3A4)
OUR_IDS = {0x0F5, 0x0EE, 0x133, 0x373, 0x375, 0x440, 0x4CE, 0x4FB, 0x5F8, 0x6BF, 0x03F, 0x190, 0x19A, 0x581, 0x601}
EXAMPLES = {   # a 68S pack at 250.0 V, 40.0 A discharge, 55 %, closed; 21 kW out, 10 kW in; 3.668-3.684 V, 18-21 C
    0x3A0: struct.pack(">HhHB", 25000, 400, 5500, 0x35),
    0x3A1: struct.pack(">HHBBB", 2100, 1000, 0b10010011, 0, 0x05),
    0x3A2: struct.pack(">HHBBB", 3668, 3684, 18 + 40, 21 + 40, 0x01),
    0x3A3: struct.pack(">BBHBBB", 1, 68, 500, 90, 2, 0x00),
}


def crc8(data):
    """CRC-8 SAE J1850: polynomial 0x1D, start 0xFF, final XOR 0xFF."""
    crc = 0xFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc << 1 ^ 0x1D) & 0xFF if crc & 0x80 else crc << 1
    return crc ^ 0xFF


def frame(can_id, body):
    return body + bytes([crc8(struct.pack(">H", can_id) + body)])


def check():
    n = 0
    for name, (path, order, values) in STOCK.items():
        r = m.honda_rwd.load(FW / path)
        for addr, (fmt, want) in values.items():
            got = struct.unpack_from(order + fmt, r.image, addr - r.start)
            assert got == want, f"{name} {addr:#x}: {got}, expected {want}"
            n += len(want)
    used = set()
    for dbc in ("ima_can.dbc", "fcan.dbc"):
        used |= {int(x) for x in re.findall(r"^BO_ (\d+)", (LOGS / dbc).read_text(), re.M)}
    assert len(used) > 50 and not used.intersection(PACK_IDS) and not OUR_IDS.intersection(PACK_IDS)
    assert crc8(b"123456789") == 0x4B
    print(f"{n} stock values match. {', '.join(f'{i:03X}' for i in PACK_IDS)} are free on both logged buses "
          f"({len(used)} IDs) and among our own IDs.\n")


def becm_space():
    """Spare RAM and program space in BECM J060, and who calls the SOC code the patch would replace."""
    sys.path.insert(0, str(m.REPO / "analysis/firmware-j-series/scripts/mcm"))
    import m32rdis
    r = m.honda_rwd.load(FW / STOCK["BECM"][0])
    img = r.image[0x10000 - r.start:]
    lo, hi = 0x808814, 0x808D70                 # between the two areas the RAM test covers
    soc_lo, soc_hi = 0x2BBBC, 0x2FDC8
    code = m32rdis.disasm(img, 0x16000, 0x5F2B4)
    calls = []
    for (pc, _, _, _, info), note in zip(code, m32rdis.annotate(img, code)):
        a = re.match(r"[=@](0x[0-9a-f]+)", note)
        a = int(a[1], 16) if a else 0
        assert not (lo < a < hi or soc_lo <= a < soc_hi), f"{pc:#x} uses {a:#x}"
        if soc_lo <= info.get("call", info.get("br", 0)) < soc_hi and not soc_lo <= pc < soc_hi:
            calls.append(pc)
    for o in range(0, len(img) - 3, 4):         # no pointer tables into either area
        v = struct.unpack_from(">I", img, o)[0]
        assert not (lo < v < hi or soc_lo <= v < soc_hi), f"pointer at {o + 0x10000:#x}"
    blank = img[0x5F2B4 - 0x10000:0x5FFFC - 0x10000]
    assert set(blank) == {0xFF} and calls == [0x300DC, 0x3020C, 0x30210]
    print(f"BECM J060: {hi - lo} bytes of RAM unused at {lo:#x}, {len(blank)} blank program bytes at 0x5f2b4, "
          f"{soc_hi - soc_lo} bytes of SOC code entered only from {', '.join(map(hex, calls))}\n")


def assist_map(volts, rpms, cap_w, margin=0.9, amps_rms=180):
    row = []
    for r in rpms:
        w = r * m.RAD
        t = min(m.envelope(volts, r, amps_rms * 3**.5)[0] * margin, 100) if r >= 1000 else 100
        row.append(int(min(t * w, cap_w) // 50 * 50))
    return row


def angle_needed(shaft_w, rpm):
    """Voltage-vector angle (4096 = 90 degrees) at Honda's own Id/Iq point for this torque."""
    t = min(100, shaft_w / (rpm * m.RAD))
    i_d, i_q = np.interp(t, m.TORQUE, m.ID_T), np.interp(t, m.TORQUE, m.IQ_T)
    return int(np.arctan2(i_q, i_d - m.ID0) * 16384 / 2 / np.pi)


def shaft_from_battery(p_batt, rpm):
    """Shaft power after motor loss and 0.5 kW of inverter loss, at Honda's Id/Iq point."""
    amps = np.linspace(0, 420, 841)
    shaft = np.array([m.torque_at(a) for a in amps]) * rpm * m.RAD
    total = shaft + np.array([float(loss) for loss in m.loss(rpm, amps)]) + 500
    return int(np.interp(p_batt, total, shaft))


def read(name, addr, fmt):
    path, order, _ = STOCK[name]
    r = m.honda_rwd.load(FW / path)
    return list(struct.unpack_from(order + fmt, r.image, addr - r.start))


def dmcm_68s(scale):
    """Motor ECU J040 values for the 68S pack. No new code: every change is a number Honda already reads."""
    volts = [180, 200, 220, 240, 260, 280]
    rpms = [int(x) for x in m.MAP_RPM]
    power = [w for v in volts for w in (lambda row: row + row[-1:] * 2)(assist_map(v, rpms, 24000))]
    angle_rpm = read("DMCM", 0x18CAC, "16h")
    limit = [min(4779, round(angle_needed(24000, max(a, 1000)) * 1.15 / 10) * 10) for a in angle_rpm] * 6
    lo, hi = 185, 205
    new = [("assist power map, volts x 20", 0x1890C, "6h", [v * 20 for v in volts]),
           ("assist power map, W, 6 volts x 16 rpm", 0x18924, "96h", power),
           ("upper voltage angle limit, volts x 20", 0x18B10, "6h", [v * 20 for v in volts]),
           ("upper voltage angle limit, 4096 = 90 deg", 0x18B2A, "96h", limit),
           ("undervoltage fade start, end, slope", 0x1A03C, "3i", [hi * 256, lo * 256, 2**20 // (hi - lo)]),
           ("inverter voltage gain", 0x1A330, "i", [round(4259840 * scale)]),
           ("inverter voltage lowest valid, offset", 0x1A338, "2i", [round(2560 * scale)] * 2)]
    return [{"name": n, "addr": f"0x{a:X}", "type": "s16" if f[-1] == "h" else "s32", "old": read("DMCM", a, f), "new": v}
            for n, a, f, v in new]


def pcm_68s():
    """Engine ECU 3150 values for the 68S pack, in the form tools/pcm-flash/patch_rwd.py reads."""
    new = [("battery discharge clamp, W", 0x18338, "h", [28000]),
           ("efficiency map battery power axis, last two points, W", 0x17E48 + 76, "2h", [20000, 28000]),
           ("assist power by rpm, W", 0x1822C, "8h", [5200, 9250, 14100, 24000, 24000, 24000, 24000, 0])]
    rpm = read("PCM", 0x1701A, "15h")
    top = read("PCM", 0x17998 + 37 * 30, "15h")          # Honda's 14 kW row at the highest voltage
    rows, last = [], top
    for p in (20000, 28000):                             # the model's growth from Honda's own figures, at most 93 %
        last = [max(b, min(p * 93 // 100, round(t * shaft_from_battery(p, a) / shaft_from_battery(14000, a)))) for t, a, b in zip(top, rpm, last)]
        rows += last
    new += [(f"efficiency map {i}, 20 and 28 kW rows, shaft W", a + 38 * 30, "30h", rows)
            for i, a in enumerate((0x17038, 0x174E8, 0x17998), 1)]
    return [{"name": n, "addr": f"0x{a:X}", "old": read("PCM", a, f), "new": v} for n, a, f, v in new]


def dump(path, head, patches):
    body = ",\n".join("  " + json.dumps(p) for p in patches)
    text = json.dumps(head, indent=1)[:-2] + ',\n "patches": [\n' + body + "\n ]\n}\n"
    json.loads(text)
    path.write_text(text)
    print(f"wrote {path.relative_to(m.REPO)}")


def write(scale):
    dump(m.REPO / "firmware/tuned-mcm/dmcm-68s.json",
         {"description": "Motor ECU values for the 68S Captur pack on an MPI with 33k across its 13k sense resistor. "
                         "Model figures, never run. A list of values, not a loadable file.",
          "version": "1K001-RBJ-J040", "sense_ratio": round(scale, 4),
          "open": ["measure the sense ratio, then run tuned_mcm.py --write --ratio X",
                   "the second, start-up copy of the voltage scale (0x3FF4238, 40, 44) is not traced, so it is not in this list",
                   "log the voltage angle at each power step"]}, dmcm_68s(scale))
    dump(m.REPO / "tools/pcm-flash/patches/captur-68s.json",
         {"description": "68S Captur pack on the MPI only. Needs the tuned MCM, which must report the higher limits in "
                         "0x141, 0x169 and 0x179. Raises battery discharge to 28 kW and assist to 24 kW. Regen, the 100 Nm "
                         "cap and the EV tables stay stock. The 20 and 28 kW efficiency rows are model figures: replace "
                         "them with logged data.",
          "base_ids": ["37805-RBJ-3150", "37805-RBJ-3160"]}, pcm_68s())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--ratio", type=float, default=SCALE)
    opt = ap.parse_args()
    check()
    becm_space()
    print("Example frames")
    for i, body in EXAMPLES.items():
        print(f"  {i:03X}  {frame(i, body).hex(' ').upper()}")

    k = round(4259840 * SCALE)
    print(f"\n33k scale {SCALE:.4f}: DMCM 0x1A330 = {k}, 0x1A338 and 0x1A33C = {round(2560 * SCALE)}, "
          f"C20 tops out at {(1023 * .254 + 10) * SCALE:.0f} V")
    lo, hi = 185, 205
    print(f"Undervoltage fade {hi} to {lo} V: {hi * 256}, {lo * 256}, slope {2**20 // (hi - lo)}")

    rpms = [int(x) for x in m.MAP_RPM]
    print("\n68S assist map, W (90 % of the model, 180 A RMS, 100 Nm, 24 kW)\n  V    " + "".join(f"{r:7}" for r in rpms))
    for v in (180, 200, 220, 240, 260, 280):
        print(f"  {v}  " + "".join(f"{w:7}" for w in assist_map(v, rpms, 24000)))
    print("\n34S optional assist rows, W, 12 kW cap")
    for v in (111.7, 120, 130):
        print(f"  {v:5}" + "".join(f"{w:7}" for w in assist_map(v, rpms, 12000)))

    print("\nVoltage angle, against Honda's limit in its last row (134.4 V)\n    rpm  stock map  24 kW  limit  proposed")
    r = m.honda_rwd.load(FW / STOCK["DMCM"][0])
    ax = struct.unpack_from("<14h", r.image, 0x18CAC - r.start)
    lim = struct.unpack_from("<14h", r.image, 0x18B2A + 3 * 32 - r.start)
    for a, x in list(zip(ax, lim))[1:12]:
        stock = angle_needed(m.stock_torque(134.4, a) * a * m.RAD, a)
        need = angle_needed(24000, a)
        assert stock < x                        # the method agrees with Honda: every stock point is inside
        print(f"  {a:5}  {stock:9}  {need:5}  {x:5}  {min(4779, round(need * 1.15, -1)):8.0f}")

    print("\nPCM efficiency map, two spare rows, shaft W (model)")
    axis = list(range(500, 6501, 500))
    print("  battery " + "".join(f"{a:7}" for a in axis))
    for p in (14000, 20000, 28000):
        print(f"  {p:7} " + "".join(f"{shaft_from_battery(p, a):7}" for a in axis))

    if opt.write:
        print()
        write(opt.ratio)


if __name__ == "__main__":
    main()
