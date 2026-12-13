"""canbus.py: the J2534 bus against a compiled stand-in library, and open_bus() dispatch."""
import shutil
import subprocess
from pathlib import Path

import pytest

can = pytest.importorskip("can")
import canbus  # noqa: E402
import pcm_diag  # noqa: E402

SRC = Path(__file__).parent / "fake_j2534" / "fake_j2534.c"


@pytest.fixture(scope="module")
def fake_lib(tmp_path_factory):
    if not shutil.which("gcc"):
        pytest.skip("gcc not available")
    out = tmp_path_factory.mktemp("j2534") / "fake_j2534.so"
    subprocess.run(["gcc", "-shared", "-fPIC", "-o", str(out), str(SRC)], check=True)
    return str(out)


def test_j2534_roundtrip(fake_lib):
    with canbus.open_bus(f"j2534:{fake_lib}") as bus:
        bus.send(can.Message(arbitration_id=0x18DA11F1, is_extended_id=True, data=b"\x03\x22\xf1\x81"))
        assert bus.recv(0.1) is None                       # the echo of our own frame is dropped
        assert pcm_diag.obd_volts(bus) == 13.58            # ISO-TP over the J2534 bus
        assert bus.battery_volts() == 12.345


def test_library_lookup(monkeypatch, fake_lib):
    monkeypatch.setenv("J2534_LIB", fake_lib)
    assert canbus.find_j2534_library() == fake_lib
    monkeypatch.setenv("J2534_LIB", "/nonexistent.so")
    monkeypatch.setattr(canbus, "LINUX_LIBS", ())
    monkeypatch.setattr(canbus.ctypes.util, "find_library", lambda n: None)
    with pytest.raises(can.CanInitializationError, match="dschultzca"):
        canbus.find_j2534_library()


def test_open_bus_virtual():
    with canbus.open_bus("virtual:x") as a, canbus.open_bus("virtual:x") as b:
        a.send(can.Message(arbitration_id=0x7E0, is_extended_id=False, data=b"\x02\x01\x0c"))
        assert b.recv(1).arbitration_id == 0x7E0


@pytest.fixture()
def sim_board():
    import sys
    from pathlib import Path
    sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "insight-live"))
    from insight_live.sim import serve
    srv, board = serve(port=0)
    yield f"127.0.0.1:{srv.server_address[1]}", board
    srv.stop_event.set()
    srv.shutdown()


def test_board_bus_needs_diag_mode(sim_board):
    addr, board = sim_board
    with pytest.raises(can.CanInitializationError, match="diag mode"):
        canbus.open_bus(f"board:{addr}")


def test_pcm_tools_through_logger_board(sim_board, tmp_path, capsys):
    import preflight
    from test_preflight import backup
    from test_pcm_flash import make_rwd
    addr, board = sim_board
    board.mode = "diag"
    assert pcm_diag.main(["--interface", "board", "--channel", addr, "ident"]) == 0
    assert "CAL 37805-RBJ-3150" in capsys.readouterr().out          # F181 is a multi-frame reply
    src = make_rwd(tmp_path)
    bk = backup(tmp_path, src)
    assert preflight.main([str(src), "--backups", str(bk), "--interface", "board", "--channel", addr,
                           "--volts", "13.4"]) == 0
    assert all(d[0] >> 4 in (0, 3) for _, d in board.sent)           # only reads and flow control went out
