"""The Python copy of the overrides must match the board's C code byte for byte."""
import random
import shutil
import subprocess
from pathlib import Path

import pytest

from insight_live.overrides import Overrides, Rewriter, honda_checksum, with_checksum

LOGGER = Path(__file__).resolve().parents[2] / "insight-can-logger"


@pytest.fixture(scope="module")
def rewrite_cli():
    if not shutil.which("cc"):
        pytest.skip("no C compiler")
    subprocess.run(["make", "-s", "-C", str(LOGGER / "test"), "rewrite_cli"], check=True)
    return LOGGER / "test" / "rewrite_cli"


def frames(n, seed):
    rnd = random.Random(seed)
    lens = {0x231: 7, 0x307: 5, 0x141: 8, 0x115: 8, 0x111: 7, 0x169: 8}
    t = 0
    for _ in range(n):
        can_id = rnd.choice(list(lens))
        d = bytearray(rnd.randrange(256) for _ in range(lens[can_id]))
        if can_id == 0x115:
            d[0] = rnd.choice([0x40, 0x40, 0x22, 0x23])
            if rnd.random() < 0.5:
                d[1:3] = rnd.randrange(0, 5000).to_bytes(2, "big")    # realistic assist requests too
        if can_id == 0x141 and rnd.random() < 0.7:
            d[0:2] = rnd.randrange(0, 5001).to_bytes(2, "big")        # realistic MCM ceilings too
        t += rnd.choice([1000, 5000, 20000, 150000])
        yield rnd.random() < 0.6, can_id, with_checksum(can_id, bytes(d)), t & 0xFFFFFFFF


CONFIGS = [
    Overrides(),
    Overrides(on=True, soc_on=True),
    Overrides(on=True, soc_on=True, soc_slew=0),
    Overrides(on=True, soc_on=True, soc_in_lo=2000, soc_out_lo=5000, soc_knee=7500, soc_slew=1000),
    Overrides(on=True, lim_on=True, lim_max=4500, lim_min=-3000),
    Overrides(on=True, req_on=True, req_gain=333),
    Overrides(on=True, soc_on=True, lim_on=True, lim_max=0, lim_min=0, req_on=True, req_gain=300),
]

ARGS = ("on", "soc_on", "soc_in_lo", "soc_out_lo", "soc_knee", "soc_slew", "lim_on", "lim_max", "lim_min", "req_on",
        "req_gain", "evc_on", "evc_target", "evc_cap", "evc_soc_floor")


def run_both(rewrite_cli, cfg, rows):
    """rows: (from_mcm, id, data, now, brake_ok, host_us, target). Returns the number of changed frames."""
    args = [str(int(getattr(cfg, a))) for a in ARGS]
    stdin = "".join(f"{int(m)} {i:X} {d.hex()} {t} {int(b)} {h} {g}\n" for m, i, d, t, b, h, g in rows)
    out = subprocess.run([str(rewrite_cli), *args], input=stdin, capture_output=True, text=True, check=True)
    rw = Rewriter()
    n = 0
    for (m, i, d, t, b, h, g), line in zip(rows, out.stdout.splitlines()):
        py, changed = rw.apply(cfg.replace(evc_target=g), i, d, m, t, brake_released=b, host_us=h)
        hexd, c, st, why = line.split()
        assert (py.hex().upper(), int(changed), rw.state, rw.why) == (hexd, int(c), int(st), int(why)), \
            (hex(i), d.hex(), m, t)
        n += changed
    assert len(out.stdout.splitlines()) == len(rows)
    return n


@pytest.mark.parametrize("cfg", CONFIGS, ids=range(len(CONFIGS)))
def test_python_matches_c(rewrite_cli, cfg):
    rows = [(m, i, d, t, True, t, 0) for m, i, d, t in frames(3000, seed=cfg.req_gain + cfg.lim_max + cfg.soc_slew)]
    assert (run_both(rewrite_cli, cfg, rows) > 0) == cfg.on


def drive(seed, n=6000):
    """A random coast: 10 ms cycles of every input the slider watches, with conditions flipping now and then."""
    rnd = random.Random(seed)
    t, host = 5_000_000, 5_000_000
    st = dict(cut=1, idle=1, warn=0, pedal=24, gear=1, flags=1, becm=3, dis=9000, soc=5000, mmax=4500,
              req=-800, mode=0x40, brake=True, target=0, alive=True)
    for k in range(n):
        if rnd.random() < 0.02:
            key = rnd.choice(["cut", "idle", "warn", "pedal", "gear", "flags", "dis", "soc", "mmax", "req", "mode",
                              "brake", "target", "target", "target", "alive", "becm"])
            st[key] = {
                "cut": rnd.choice([0, 1, 1]), "idle": rnd.choice([0, 1, 1]), "warn": rnd.choice([0, 0, 1]),
                "pedal": rnd.choice([0, 24, 25, 26, 60]), "gear": rnd.choice([1, 1, 4, 2, 0]),
                "flags": rnd.choice([1, 1, 3]), "dis": rnd.choice([1400, 1800, 2100, 9000]),
                "soc": rnd.randrange(2000, 8000), "mmax": rnd.randrange(0, 5001), "req": rnd.randrange(-3000, 3000),
                "mode": rnd.choice([0x40, 0x40, 0x23]), "brake": rnd.random() < 0.8,
                "target": rnd.choice([0, 0, 50, 1000, 2000, 2500]), "alive": rnd.random() < 0.8,
                "becm": rnd.choice([3, 3, 3, 2]),
            }[key]
        t += rnd.choice([10000, 10000, 10000, 9000, 11500, 70000 if rnd.random() < 0.01 else 10000])
        if st["alive"]:
            host = t
        common = (t & 0xFFFFFFFF, st["brake"], host & 0xFFFFFFFF, st["target"])
        frames_ = [
            (False, 0x17D, bytes([4, 0x60, st["cut"], 0x75, 0, 0, 0, 0x10])),
            (False, 0x173, bytes([0x44 if st["warn"] else 4, 0x80 if st["idle"] else 0, 0xEE, 0, 0, 0, 0, 0x10])),
            (False, 0x12F, bytes([0, 0xF5, 2, 0x55, 0, 0, st["pedal"], 0x10])),
            (False, 0x13D, bytes([0, 0, 0x4E, 0x20, st["gear"] << 5, 0, 0, 0x10])),
            (True, 0x141, st["mmax"].to_bytes(2, "big") + bytes([0xEE, 0x6C, 0, 0, st["flags"], 0x10])),
            (True, 0x179, bytes([0xDE, 0xB6]) + st["dis"].to_bytes(2, "big", signed=True) + bytes([0x40, st["becm"], 7, 0x10])),
            (False, 0x115, bytes([st["mode"]]) + st["req"].to_bytes(2, "big", signed=True) + bytes([0, 0, 0x41, 0x10, 0x20])),
        ]
        if k % 4 == 0:
            frames_.append((True, 0x231, bytes([0x30, 0]) + st["soc"].to_bytes(2, "big") + bytes([0, 0, 0x20])))
        rnd.shuffle(frames_)
        for m, i, d in frames_:
            if rnd.random() < 0.003:
                continue   # an occasional lost frame: stale-input path
            yield (m, i, with_checksum(i, d), *common)


@pytest.mark.parametrize("seed", range(6))
def test_ev_cruise_python_matches_c(rewrite_cli, seed):
    cfg = Overrides(on=True, evc_on=True, evc_cap=2000 + 500 * seed, evc_soc_floor=3000, req_on=seed % 2 == 1,
                    req_gain=300, soc_on=seed % 3 == 0)
    assert run_both(rewrite_cli, cfg, list(drive(seed))) > 0   # it really drove


def test_soc_map_bottom_only():
    o = Overrides()
    assert [o.map_soc(v) for v in (0, 1500, 3000, 5100, 7200, 8000, 9900)] == [0, 2600, 5200, 6200, 7200, 8000, 9900]


def test_soc_never_lowered():
    o = Overrides()
    assert all(o.map_soc(v) >= v for v in range(0, 10001, 7))


def test_command_round_trip():
    o = Overrides(on=True, soc_on=True, lim_on=True, lim_max=4000, lim_min=-2000, req_on=True, req_gain=300,
                  evc_on=True, evc_target=1000, evc_cap=1500, evc_soc_floor=3500)
    assert Overrides.parse("ok " + o.command()) == o
    assert Overrides(lim_max=6000).check() and Overrides(req_gain=200).check() and o.check() is None
    assert Overrides(soc_knee=8000).check() and Overrides(soc_out_lo=2000).check()
    assert Overrides(evc_target=3000).check() and Overrides(evc_cap=6000, evc_target=0).check()


def test_checksum_matches_logged_rule():
    # every logged frame passes: checksum is defined so that the nibble sum incl. checksum is 8 mod 16
    d = with_checksum(0x141, bytes.fromhex("0FA0EE6C03E80110"))
    s = sum((0x141 >> k) & 0xF for k in (0, 4, 8)) + sum(b >> 4 for b in d) + sum(b & 0xF for b in d)
    assert s % 16 == 8 and honda_checksum(0x141, d) == d[-1] & 0xF
