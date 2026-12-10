import json
import os
import struct
import sys
import threading
from pathlib import Path

import pytest

HERE = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(HERE))
import honda_rwd  # noqa: E402
import patch_rwd  # noqa: E402

KEY = bytes([0x2A, 0x6C, 0xD7])
CIPHER = (2, 0, 1, "^", "-", "+")
SIZE = 0x20000


def make_rwd(tmp: Path, name="37805-RBJ-3150") -> Path:
    img = bytearray(b"\xff" * SIZE)
    img[0x100:0x100 + len(name)] = name.encode()
    struct.pack_into(">5h", img, 0x1BD66 - 0x8000, 3000, 3000, 6000, 8000, -100)
    honda_rwd.balance(img, 0x8000)
    tbl = honda_rwd._table(KEY, CIPHER)
    inv = bytearray(256)
    for e, p in enumerate(tbl):
        inv[p] = e
    hdr = b""
    for vals in ([b"\0"], [b"\x20\x60\xc8\x58"], [b"\x11"], [b"37805-RBJ-J510\0\0", name.encode() + b"\0\0"],
                 [b"\x03\x09\x08\x01\x05\x09"] * 2, [KEY]):
        hdr += bytes([len(vals)]) + b"".join(bytes([len(v)]) + v for v in vals)
    body = b"\x5a\x0d\x0a" + hdr + struct.pack(">II", 0x8000, SIZE) + bytes(img).translate(bytes(inv))
    p = tmp / f"{name}-M1.RWD"
    p.write_bytes(body + struct.pack("<I", sum(body) & 0xFFFFFFFF))
    return p


def test_load_and_identity_rebuild(tmp_path):
    p = make_rwd(tmp_path)
    r = honda_rwd.load(p)
    assert r.cipher == CIPHER and r.accepted_ids[-1] == "37805-RBJ-3150"
    assert sum(r.image) & 0xFF == 0
    assert honda_rwd.build(r, r.image) == p.read_bytes()


def test_build_rejects_unbalanced(tmp_path):
    r = honda_rwd.load(make_rwd(tmp_path))
    img = bytearray(r.image); img[0x5000] ^= 1
    with pytest.raises(ValueError, match="byte sum"):
        honda_rwd.build(r, bytes(img))


def spec(addr="0x1BD66", old=(3000, 3000), new=(4000, 4000), base=("37805-RBJ-3150",)):
    return {"base_ids": list(base), "patches": [{"name": "t", "addr": addr, "old": list(old), "new": list(new)}]}


def test_patch_roundtrip(tmp_path):
    src = make_rwd(tmp_path)
    pf = tmp_path / "p.json"; pf.write_text(json.dumps(spec()))
    out = tmp_path / "out.RWD"
    patch_rwd.main([str(pf), str(src), str(out)])
    r = honda_rwd.load(out)
    assert r.word(0x1BD66) == 4000 and r.word(0x1BD68) == 4000
    assert sum(r.image) & 0xFF == 0
    assert sum(a != b for a, b in zip(r.image, honda_rwd.load(src).image)) <= 5


@pytest.mark.parametrize("kw,msg", [
    (dict(old=(1, 2)), "expected"),
    (dict(addr="0x20000", old=(-1,), new=(0,)), "outside"),
    (dict(addr="0x8000", old=(-1,), new=(0,)), "outside"),
    (dict(addr="0x83FF", old=(-1,), new=(0,)), "outside"),
    (dict(base=("37805-RBJ-J580",)), "patch set is for"),
    (dict(new=(40000, 0)), "s16"),
])
def test_patch_guards(tmp_path, kw, msg):
    r = honda_rwd.load(make_rwd(tmp_path))
    with pytest.raises(ValueError, match=msg):
        patch_rwd.apply(r, spec(**kw))


RWD_DIR = os.environ.get("RWD_DIR")


@pytest.mark.skipif(not RWD_DIR, reason="set RWD_DIR to the folder with the stock 37805 RWDs")
@pytest.mark.parametrize("ver", ["3150", "3160"])
@pytest.mark.parametrize("patch", sorted((HERE / "patches").glob("*.json")), ids=lambda p: p.stem)
def test_real_patch_sets(tmp_path, ver, patch):
    src = Path(RWD_DIR) / f"37805-RBJ-{ver}-M1.RWD"
    patch_rwd.main([str(patch), str(src), str(tmp_path / "o.RWD")])
    assert honda_rwd.build(honda_rwd.load(src), honda_rwd.load(src).image) == src.read_bytes()


def test_diag_ident_on_virtual_bus(tmp_path):
    can = pytest.importorskip("can"); isotp = pytest.importorskip("isotp")
    import pcm_diag
    make_rwd(tmp_path)
    with can.Bus(interface="virtual", channel="t") as ecu_bus:
        a = isotp.Address(isotp.AddressingMode.NormalFixed_29bits, source_address=0x11, target_address=0xF1)
        ecu = isotp.CanStack(ecu_bus, address=a, params={"tx_padding": 0})
        dids = {0xF190: b"JHMZE2TESTVIN0001", 0xF181: b"37805-RBJ-3150"}
        stop = threading.Event()
        ecu.start()

        def serve():
            while not stop.is_set():
                req = ecu.recv(block=True, timeout=0.05)
                if req:
                    ecu.send(bytes([0x62, req[1], req[2]]) + dids[req[1] << 8 | req[2]])

        t = threading.Thread(target=serve, daemon=True); t.start()
        try:
            rc = pcm_diag.main(["--interface", "virtual", "--channel", "t", "backup",
                                "--rwd-dir", str(tmp_path), "--out", str(tmp_path / "bk")])
        finally:
            stop.set(); t.join(); ecu.stop()
    assert rc == 0
    rec = json.loads(next((tmp_path / "bk").glob("*.json")).read_text())
    assert rec["cal_id"] == "37805-RBJ-3150" and rec["rwd"] == "37805-RBJ-3150-M1.RWD"
