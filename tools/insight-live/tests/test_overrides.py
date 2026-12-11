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
    Overrides(on=True, soc_on=True, soc_in_lo=2000, soc_in_hi=9000, soc_out_lo=5000, soc_out_hi=7900),
    Overrides(on=True, lim_on=True, lim_max=4500, lim_min=-3000),
    Overrides(on=True, req_on=True, req_gain=333),
    Overrides(on=True, soc_on=True, lim_on=True, lim_max=0, lim_min=0, req_on=True, req_gain=300),
]


@pytest.mark.parametrize("cfg", CONFIGS, ids=range(len(CONFIGS)))
def test_python_matches_c(rewrite_cli, cfg):
    args = [str(int(x)) for x in (cfg.on, cfg.soc_on, cfg.soc_in_lo, cfg.soc_in_hi, cfg.soc_out_lo,
                                  cfg.soc_out_hi, cfg.lim_on, cfg.lim_max, cfg.lim_min, cfg.req_on, cfg.req_gain)]
    fs = list(frames(3000, seed=cfg.req_gain + cfg.lim_max))
    stdin = "".join(f"{int(m)} {i:X} {d.hex()} {t}\n" for m, i, d, t in fs)
    out = subprocess.run([str(rewrite_cli), *args], input=stdin, capture_output=True, text=True, check=True)
    rw = Rewriter()
    changed_any = False
    for (m, i, d, t), line in zip(fs, out.stdout.splitlines()):
        py, changed = rw.apply(cfg, i, d, m, t)
        hexd, c = line.split()
        assert py.hex().upper() == hexd, (hex(i), d.hex(), m)
        assert int(c) == changed
        changed_any |= changed
    assert changed_any == cfg.on


def test_soc_map_endpoints_and_midpoint():
    o = Overrides()
    assert o.map_soc(0) == 5200 and o.map_soc(10000) == 7200 and o.map_soc(5750) == 6200


def test_command_round_trip():
    o = Overrides(on=True, soc_on=True, lim_on=True, lim_max=4000, lim_min=-2000, req_on=True, req_gain=300)
    assert Overrides.parse("ok " + o.command()) == o
    assert Overrides(lim_max=6000).check() and Overrides(req_gain=200).check() and o.check() is None


def test_checksum_matches_logged_rule():
    # every logged frame passes: checksum is defined so that the nibble sum incl. checksum is 8 mod 16
    d = with_checksum(0x141, bytes.fromhex("0FA0EE6C03E80110"))
    s = sum((0x141 >> k) & 0xF for k in (0, 4, 8)) + sum(b >> 4 for b in d) + sum(b & 0xF for b in d)
    assert s % 16 == 8 and honda_checksum(0x141, d) == d[-1] & 0xF
