"""Link, ISO-TP diagnostics, live decode and inline overrides against the simulated board."""
import time

import pytest

from insight_live import diag
from insight_live.decode import Decoder
from insight_live.link import BoardError, Link, parse_frame
from insight_live.overrides import Overrides
from insight_live.sim import serve


@pytest.fixture()
def board():
    srv, b = serve(port=0)
    frames = []
    link = Link.tcp(*srv.server_address, on_frame=frames.append)
    yield link, b, frames
    link.close()
    srv.stop_event.set()
    srv.shutdown()


def test_parse_frame():
    f = parse_frame("f 123 1 231 3000145000008A r")
    assert (f.ts_us, f.bus, f.id, f.data, f.flag) == (123, 1, 0x231, bytes.fromhex("3000145000008A"), "r")
    assert parse_frame("I (123) main: bus 0 up") is None


def test_commands_and_errors(board):
    link, b, _ = board
    assert link.command("hello").startswith("ok insight-can-logger")
    with pytest.raises(BoardError):
        link.command("mode sideways")
    with pytest.raises(BoardError, match="diag"):
        link.command("tx 0 7DF 0201")


def test_live_decode_soc(board):
    link, b, frames = board
    dec = Decoder()
    link.set_interest("live", dec.ids())
    time.sleep(0.4)
    for f in list(frames):
        dec.feed(f)
    soc = dec.values[(1, 0x231, "SOC")]
    assert 30 < soc.value < 80 and soc.unit == "%"
    assert (0, 0x158, "VehicleSpeed") in dec.values or any(k[1] == 0x158 for k in dec.values)


def test_inline_overrides_and_instant_off(board):
    link, b, frames = board
    link.command("mode inline")
    dec = Decoder(mode="inline")
    link.set_interest("live", dec.ids())
    o = Overrides(on=True, soc_on=True, soc_slew=0)
    assert Overrides.parse(link.command(o.command())) == o
    time.sleep(0.4)
    seq = [f for f in list(frames) if f.id == 0x231]
    pairs = [(r, w) for r, w in zip(seq, seq[1:]) if r.flag == "r" and w.flag == "w"]   # each copy follows its original
    w = [w for _, w in pairs]
    assert w and all(int.from_bytes(w.data[2:4], "big") == o.map_soc(int.from_bytes(r.data[2:4], "big")) for r, w in pairs)
    assert all(f.bus == 0 for f in w)                      # rewritten copies go to the PCM side
    assert not Overrides.parse(link.command("off")).on
    frames.clear()
    time.sleep(0.3)
    assert not [f for f in frames if f.flag == "w"]
    assert link.command("stat").split()[3] == "ovr=0"


def test_leaving_inline_turns_overrides_off(board):
    link, b, _ = board
    link.command("mode inline")
    link.command(Overrides(on=True, soc_on=True).command())
    link.command("mode tap")
    assert not Overrides.parse(link.command("ovr")).on


def test_diag_reads(board):
    link, b, _ = board
    link.command("mode diag")
    link.set_interest("diag", diag.DIAG_RX_IDS)
    tp = diag.IsoTp(link)
    pcm = diag.ECUS[0]
    rows = dict((r[0], r[1]) for r in diag.read_pids(tp, pcm))
    assert set(rows) == {"04 Calculated load", "05 Coolant temperature", "0C Engine speed", "0D Vehicle speed"}
    assert ("stored", "P0A7F") in diag.obd_dtcs(tp, pcm)
    ids = dict(diag.read_ids(tp, diag.ECUS[1]))
    assert ids["F181 Software / calibration ID"] == "37805-RBJ-3150"   # 17-byte VIN reply: multi-frame
    ima = {r[0]: r[1] for r in diag.ima_datalist(tp)}                   # 11-byte request: FF + CF
    assert ima["Battery voltage"] == "140" and "Motor speed (MCM)" in ima
    with pytest.raises(diag.DiagError, match="not supported"):
        tp.request(diag.ECUS[2], b"\x22\x12\x34")
    # every request the GUI sent is one the firmware guard would accept
    assert all(d[0] >> 4 in (0, 1, 2, 3) for _, d in b.sent)


def test_discover_modules(board):
    link, b, _ = board
    link.command("mode diag")
    link.set_interest("diag", diag.DIAG_RX_IDS)
    rows = {r[0].split()[0]: r[1] for r in diag.discover(diag.IsoTp(link), addrs=range(0x20), probe_timeout=0.05)}
    assert set(rows) == {"18DA03F1", "18DA04F1", "18DA11F1", "18DA1DF1"}
    assert rows["18DA11F1"].startswith("functional") and "37805-RBJ-3150" in rows["18DA11F1"]
    assert rows["18DA1DF1"].startswith("physical")
    assert {d[1] for _, d in b.sent if d[0] >> 4 == 0} <= {0x3E, 0x22}       # read-only services only
    assert any(i == diag.FUNCTIONAL for i, _ in b.sent)


def test_diag_requests_pass_the_firmware_guard(board):
    """Replay what the GUI sends through the C guard's rules (mirrored): read services only."""
    link, b, _ = board
    link.command("mode diag")
    link.set_interest("diag", diag.DIAG_RX_IDS)
    tp = diag.IsoTp(link)
    for e in diag.ECUS:
        for fn in (diag.read_ids, diag.uds_dtcs if e.tx > 0x7FF else diag.obd_dtcs):
            try:
                fn(tp, e)
            except diag.DiagError:
                pass
    allowed = {0x01, 0x02, 0x03, 0x04, 0x07, 0x09, 0x0A, 0x14, 0x19, 0x22, 0x3E}
    for _, d in b.sent:
        pci = d[0] >> 4
        if pci == 0:
            assert d[1] in allowed
        elif pci == 1:
            assert d[2] == 0x22


def test_host_silence_turns_overrides_off(board):
    link, b, _ = board
    link.command("mode inline")
    link.command(Overrides(on=True, soc_on=True).command())
    time.sleep(1.0)
    link.command("hb")
    time.sleep(1.0)
    assert Overrides.parse(link.command("ovr")).on      # keep-alive held it
    time.sleep(1.8)
    assert not Overrides.parse(link.command("ovr")).on  # 1.5 s of silence: off, latched


def _hb(link) -> dict:
    return dict(kv.split("=") for kv in link.command("hb").split()[2:])


def test_ev_cruise_slider_on_sim(board):
    link, b, frames = board
    b.coast = True
    link.command("mode inline")
    link.set_interest("live", {0x115})
    o = Overrides(on=True, evc_on=True, evc_target=0, evc_cap=2000)
    link.command(o.command())
    time.sleep(0.2)
    assert _hb(link)["why"] == "slider"
    link.command(o.replace(evc_target=1500).command())
    for _ in range(17):                                  # -16 Nm to +30 Nm at 20 Nm/s
        time.sleep(0.2)
        st = _hb(link)
    assert st["evc"] == "active" and int(st["out"]) == 1500
    w = [f for f in frames if f.flag == "w" and f.id == 0x115]
    assert w and w[-1].bus == 1 and int.from_bytes(w[-1].data[1:3], "big", signed=True) == 1500
    b.brake_released = False
    time.sleep(0.1)
    st = _hb(link)
    assert st["evc"] == "idle" and st["why"] == "brake" and st["brake"] == "1"
    b.brake_released = True
    time.sleep(0.1)
    assert _hb(link)["why"] == "zero_first"             # no re-engage until the slider is back at zero
    b.coast = False
    link.command(o.replace(evc_target=0).command())
    link.command(o.replace(evc_target=1500).command())
    time.sleep(0.2)
    st = _hb(link)
    assert st["evc"] == "idle" and st["why"] in ("pedal", "nocut")   # fuelled cruise: refuses
