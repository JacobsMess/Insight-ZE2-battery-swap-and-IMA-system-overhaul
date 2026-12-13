"""Calibration editor: edits, axis rules, undo/redo, diff, patch-set round trip and export through patch_rwd."""
import glob
import json
import os
import struct
from pathlib import Path

import pytest

from insight_live import calib, editor

honda_rwd, patch_rwd = editor.honda_rwd, editor.patch_rwd
KEY, CIPHER, START, SIZE = bytes([0x2A, 0x6C, 0xD7]), (2, 0, 1, "^", "-", "+"), 0x8000, 0x20000
EV = next(i for i, e in enumerate(calib.CATALOG) if e.addr == 0x1BE6C)
CAP = next(i for i, e in enumerate(calib.CATALOG) if e.addr == 0x1824C)
PATCHES = editor.PCM_FLASH / "patches"


def make_rwd(tmp: Path, name="37805-RBJ-3150") -> Path:
    """A 1 MB-family-shaped RWD holding the EV budget table (real 3150 layout) and the torque cap."""
    img = bytearray(b"\xff" * SIZE)
    img[0x100:0x100 + len(name)] = name.encode()

    def put(addr, fmt, *v):
        struct.pack_into(fmt, img, addr - START, *v)
    put(0x1BE6C, ">BBBBBxxxIII", 10, 0x66, 5, 0x66, 0x66, 0x1BE2E, 0x1BE56, 0x1BD66)
    put(0x1BE2E, ">10h", *range(10, 110, 10))
    put(0x1BE56, ">5h", 4000, 4500, 6000, 7000, 8000)
    put(0x1BD66, ">50h", *([3000] * 30 + [6000] * 10 + [8000] * 10))
    put(0x1BDCA, ">50h", *([3500, 5000, 5300, 6000] + [3000] * 6) * 4 + [3500, 5000, 5300] + [7000] * 7)
    put(0x1824C, ">2h", 5000, -5000)
    honda_rwd.balance(img, START)
    tbl = honda_rwd._table(KEY, CIPHER)
    inv = bytearray(256)
    for e, p in enumerate(tbl):
        inv[p] = e
    hdr = b""
    for vals in ([b"\0"], [b"\x20\x60\xc8\x58"], [b"\x11"], [b"37805-RBJ-J510\0\0", name.encode() + b"\0\0"],
                 [b"\x03\x09\x08\x01\x05\x09"] * 2, [KEY]):
        hdr += bytes([len(vals)]) + b"".join(bytes([len(v)]) + v for v in vals)
    body = b"\x5a\x0d\x0a" + hdr + struct.pack(">II", START, SIZE) + bytes(img).translate(bytes(inv))
    p = tmp / f"{name}-M1.RWD"
    p.write_bytes(body + struct.pack("<I", sum(body) & 0xFFFFFFFF))
    return p


@pytest.fixture
def s(tmp_path):
    return editor.Session(make_rwd(tmp_path))


def test_tables_and_unavailable(s):
    t = s.table(EV)
    assert t.y == [40, 45, 60, 70, 80] and t.z[4] == [8000] * 10
    assert s.table(CAP).z == [[100.0, -100.0]]
    assert not s.available(next(i for i, e in enumerate(calib.CATALOG) if e.addr == 0x18250))


def test_edit_undo_redo_and_diff(s):
    s.set(EV, "z", 4, 9, 9000)
    s.set(CAP, "z", 0, 0, 110)
    assert [(c.cell, c.stock, c.new) for c in s.changes()] == [("80 %, 100 km/h", 8000, 9000), ("max", 100, 110)]
    assert s.undo() and s.table(CAP).z[0][0] == 100
    assert s.redo() and s.table(CAP).z[0][0] == 110
    assert "above stock" in s.warnings()[0]
    s.revert_all()
    assert not s.changes() and s.undo() and len(s.changes()) == 2


def test_axis_edits_keep_order(s):
    s.set(EV, "y", 0, 0, 30)
    assert s.table(EV).y[0] == 30
    with pytest.raises(ValueError, match="increasing"):
        s.set(EV, "y", 1, 0, 90)
    assert s.table(EV).y[1] == 45          # refused edit left no trace
    s.set(EV, "x", 0, 9, 120)
    assert s.table(EV).x[9] == 120


def test_range_checks(s):
    with pytest.raises(ValueError, match="doesn't fit"):
        s.set(EV, "z", 0, 0, 40000)
    with pytest.raises(ValueError, match="doesn't fit"):
        s.set(CAP, "z", 0, 0, 700)
    assert calib.to_raw(1.0, "gain", 0x66) == -32768 and calib.to_raw(0.385, "gain", 0x02) == 12616


def test_export_goes_through_patch_rwd(s, tmp_path):
    with pytest.raises(ValueError, match="no changes"):
        s.export(tmp_path / "o.RWD")
    with pytest.raises(ValueError, match="overwrite"):
        s.set(EV, "z", 4, 9, 8001); s.export(s.path)
    report = s.export(tmp_path / "o.RWD")
    r = honda_rwd.load(tmp_path / "o.RWD")
    assert r.word(0x1BDC8) == 8001 and sum(r.image) & 0xFF == 0 and "verified" in report[-2]
    spec = json.loads((tmp_path / "o.json").read_text())
    assert spec["patches"] == [{"name": "EV power budget (main), 1BE6C (values)", "addr": "0x1BDC8",
                                "old": [8000], "new": [8001]}]
    # the saved set reproduces the same file with the CLI
    patch_rwd.main([str(tmp_path / "o.json"), str(s.path), str(tmp_path / "cli.RWD")])
    assert (tmp_path / "cli.RWD").read_bytes() == (tmp_path / "o.RWD").read_bytes()


def test_load_patch_set_matches_cli(s, tmp_path):
    s.load_patch(json.loads((PATCHES / "motor-first-stage1.json").read_text()))
    assert s.table(EV).z[4] == [12000] * 10
    s.export(tmp_path / "e.RWD")
    patch_rwd.main([str(PATCHES / "motor-first-stage1.json"), str(s.path), str(tmp_path / "c.RWD")])
    assert (tmp_path / "e.RWD").read_bytes() == (tmp_path / "c.RWD").read_bytes()
    with pytest.raises(ValueError, match="expected"):       # stock values no longer there
        s.load_patch(json.loads((PATCHES / "motor-first-stage1.json").read_text()))


def test_other_version_needs_reference(tmp_path):
    (tmp_path / "t").mkdir()
    s = editor.Session(make_rwd(tmp_path / "t", "37805-RBJ-J540"))
    assert not any(s.available(i) for i in range(len(calib.CATALOG)))


# ---- real files: every J-series version, edits located by relocation, export == patch_rwd --ref ----
RWD_DIR = Path(os.environ.get("RWD_DIR", "/mnt/project-files/insight/pcm-flash"))
REF = next(iter(glob.glob(str(RWD_DIR / "37805-RBJ-3150-M1.[Rr][Ww][Dd]*"))), None)
J_SERIES = ["J510", "J520", "J530", "J540", "J550", "J570", "J580", "J610", "J620", "J630", "J640",
            "J650", "J670", "J680", "3050", "3060", "3150", "3160"]


@pytest.mark.skipif(REF is None, reason="set RWD_DIR to the folder with the stock 37805 RWDs")
@pytest.mark.parametrize("ver", J_SERIES)
def test_real_versions(tmp_path, ver):
    src = next(iter(glob.glob(str(RWD_DIR / f"37805-RBJ-{ver}-M1.[Rr][Ww][Dd]*"))), None)
    if src is None:
        pytest.skip(f"{ver} not in RWD_DIR")
    s = editor.Session(src, REF)
    ref = editor.Session(REF)
    for i in (EV, CAP):                       # the stage-1/2 levers are found in every J-series version
        assert s.available(i) and s.table(i).raw == ref.table(i).raw
    for i in range(len(calib.CATALOG)):       # anything found reads the same values as 3150
        if s.available(i):
            assert s.table(i).raw == ref.table(i).raw and s.table(i).x == ref.table(i).x
    s.load_patch(json.loads((PATCHES / "motor-first-stage2.json").read_text()), REF)
    s.export(tmp_path / "e.RWD")
    args = [] if ver in ("3150", "3160") else ["--ref", REF]
    patch_rwd.main(args + [str(PATCHES / "motor-first-stage2.json"), src, str(tmp_path / "c.RWD")])
    assert (tmp_path / "e.RWD").read_bytes() == (tmp_path / "c.RWD").read_bytes()
