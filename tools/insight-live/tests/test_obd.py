"""Direct OBD adapter: the read-only guard matches the firmware's, and the whole diag path runs over python-can."""
import threading
import time

import pytest

can = pytest.importorskip("can")
isotp = pytest.importorskip("isotp")

from insight_live import diag  # noqa: E402
from insight_live.decode import Decoder  # noqa: E402
from insight_live.link import BoardError  # noqa: E402
from insight_live.obd import CanLink, DiagGuard  # noqa: E402


@pytest.mark.parametrize("cid,data,ok", [
    (0x7E0, "020142", True), (0x7DF, "0101", True), (0x7E0, "0103", True), (0x18DA11F1, "0322F181", True),
    (0x18DB33F1, "023E00", True), (0x18DA04F1, "03190209", True), (0x7E0, "0104", True), (0x7E0, "0114", True),
    (0x18DA11F1, "021003", False),            # session control
    (0x18DA11F1, "022701", False),            # security access
    (0x18DA11F1, "0723001000000400", False),  # read memory
    (0x18DA11F1, "0434000000", False),        # request download
    (0x18DA11F1, "0211 01", False),           # ECU reset
    (0x18DA11F1, "0531010203", False),        # routine
    (0x18DA11F1, "042EF19000", False),        # write DID
    (0x123, "020142", False),                 # not a diagnostic ID
    (0x7E0, "3000000000000000", True),        # flow control
    (0x7E0, "3300000000000000", False),
    (0x7E0, "2100000000000000", False),       # consecutive frame with no first frame
])
def test_guard_matches_firmware(cid, data, ok):
    assert DiagGuard().allowed(cid, bytes.fromhex(data.replace(" ", ""))) is ok


def test_guard_long_read_request():
    g = DiagGuard()
    assert g.allowed(0x18DA03F1, bytes.fromhex("100B222012000000"), 0.0)       # FF of an 11-byte 0x22
    assert g.allowed(0x18DA03F1, bytes.fromhex("2100000000000000"), 0.1)       # its one CF
    assert not g.allowed(0x18DA03F1, bytes.fromhex("2200000000000000"), 0.2)   # no more
    assert not g.allowed(0x18DA03F1, bytes.fromhex("100B272012000000"), 0.3)   # FF of anything but 0x22


@pytest.fixture()
def car():
    """A fake PCM (7E0 and 18DA11F1) and some F-CAN broadcast on a virtual bus."""
    ch = f"obd{time.monotonic_ns()}"
    ecu_bus = can.Bus(interface="virtual", channel=ch)
    bus29 = can.Bus(interface="virtual", channel=ch)          # each ISO-TP stack needs its own bus handle
    stop = threading.Event()
    stacks = [isotp.CanStack(ecu_bus, address=isotp.Address(isotp.AddressingMode.Normal_11bits, txid=0x7E8,
                                                            rxid=0x7E0), params={"tx_padding": 0}),
              isotp.CanStack(bus29, address=isotp.Address(isotp.AddressingMode.NormalFixed_29bits,
                                                            source_address=0x11, target_address=0xF1),
                             params={"tx_padding": 0})]
    answers = {b"\x01\x00": b"\x41\x00\x00\x18\x00\x00", b"\x01\x0c": b"\x41\x0c\x1f\x40",
               b"\x01\x0d": b"\x41\x0d\x3c", b"\x22\xf1\x81": b"\x62\xf1\x81" + b"37805-RBJ-J540"}

    def serve():
        while not stop.is_set():
            for st in stacks:
                st.process()
                req = st.recv()
                if req is not None:
                    st.send(answers.get(bytes(req), bytes([0x7F, req[0], 0x11])))
            ecu_bus.send(can.Message(arbitration_id=0x158, is_extended_id=False, data=bytes([0, 0x17, 0x70] + [0] * 5)))
            time.sleep(0.002)

    t = threading.Thread(target=serve, daemon=True)
    t.start()
    yield ch
    stop.set(); t.join(); ecu_bus.shutdown(); bus29.shutdown()


def test_canlink_diag_and_live(car):
    dec = Decoder()
    dec.mode = "diag"
    link = CanLink.open(f"virtual:{car}", on_frame=dec.feed)
    try:
        assert link.command("mode") == "ok mode=diag"
        with pytest.raises(BoardError, match="always in diag"):
            link.command("mode inline")
        with pytest.raises(BoardError, match="inline"):
            link.command("ovr on=1")
        link.set_interest("live", dec.ids())
        link.set_interest("diag", diag.DIAG_RX_IDS)
        tp = diag.IsoTp(link)
        rows = dict((r[0], r[1]) for r in diag.read_pids(tp, diag.ECUS[0]))
        assert rows == {"0C Engine speed": "2000", "0D Vehicle speed": "60"}
        assert dict(diag.read_ids(tp, diag.ECUS[1]))["F181 Software / calibration ID"] == "37805-RBJ-J540"
        with pytest.raises(BoardError, match="permitted"):
            link.command("tx 0 18DA11F1 0227010000000000")
        time.sleep(0.3)
        assert any(v.msg == "VehicleSpeed_158" for v in dec.values.values())
        assert "drop=1" in link.command("stat")
    finally:
        link.close()
    assert link.closed
