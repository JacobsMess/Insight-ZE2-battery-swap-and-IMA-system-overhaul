"""Calibration viewer: descriptor decoding, and the real 3150 file when it is available."""
import struct
from pathlib import Path

import pytest

from insight_live import calib

RWD = Path("/mnt/project-files/insight/pcm-flash/37805-RBJ-3150-M1.RWD")


def synthetic() -> calib.Image:
    start, img = 0x10000, bytearray(0x400)

    def put(addr, fmt, *v):
        struct.pack_into(fmt, img, addr - start, *v)
    # 1D descriptor at 0x10000: n=3, s16, x @0x10100, y @0x10110
    put(0x10000, ">BBxxII", 3, 0x66, 0x10100, 0x10110)
    put(0x10100, ">3h", 500, 1000, 1500)
    put(0x10110, ">3h", 4974, 9215, 10000)
    # 2D descriptor at 0x10020: 2 x 2, data s16
    put(0x10020, ">BBBBBxxxIII", 2, 0x66, 2, 0x66, 0x66, 0x10200, 0x10210, 0x10220)
    put(0x10200, ">2h", 10, 20)
    put(0x10210, ">2h", 4000, 8000)
    put(0x10220, ">4h", 3000, 3000, 8000, 8000)
    return calib.Image("synthetic", start, bytes(img), [])


def test_descriptors():
    img = synthetic()
    t = calib.read(img, calib.Entry("g", "1d", "1d", 0x10000, x="rpm", z="W"))
    assert t.x == [500, 1000, 1500] and t.z == [[4974, 9215, 10000]]
    t = calib.read(img, calib.Entry("g", "2d", "2d", 0x10020, x="kmh", y="soc", z="W"))
    assert t.x == [10, 20] and t.y == [40.0, 80.0] and t.z == [[3000, 3000], [8000, 8000]]
    with pytest.raises(ValueError):
        calib.read(img, calib.Entry("g", "bad", "1d", 0x10300))


def test_gain_scaling():
    assert calib.scale([-32768, 12603, 0], "gain") == [1.0, 0.385, 0.0]


@pytest.mark.skipif(not RWD.exists(), reason="PCM RWD not available here")
def test_real_3150_matches_the_analysis():
    img = calib.load_rwd(RWD)
    assert img.accepted[-1] == "37805-RBJ-3150"
    by = {e.addr: e for e in calib.CATALOG}
    ev = calib.read(img, by[0x1BE6C])
    assert ev.y == [40, 45, 60, 70, 80] and ev.z[0][0] == 3000 and ev.z[3][0] == 6000 and ev.z[4][9] == 8000
    assert calib.read(img, by[0x18250]).z[0] == [4974, 9215, 10000, 10000, 8939, 6996, 6763, 0]
    assert calib.read(img, by[0x18286]).z[0][4:6] == [50.0, 45.0]
    assert calib.read(img, by[0x1824C]).z[0] == [100.0, -100.0]
    assert calib.read(img, by[0x1BCAE]).raw[0] == [2000, 1500]
    assert calib.read(img, by[0x189B8]).z[0] == [38.5] * 10 and calib.read(img, by[0x189C4]).z[0] == [37.0] * 10
    assert calib.read(img, by[0x1B28C]).raw == calib.read(img, by[0x1B2A0]).raw
    for e in calib.CATALOG:   # every entry decodes in the real image
        calib.read(img, e)
