"""Check the current tables in src/motor.c against Honda's own in the stock 1K001-RBJ-J040 file."""
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]
sys.path.insert(0, str(REPO / "tools/pcm-flash"))
import honda_rwd  # noqa: E402

fw = honda_rwd.load(REPO / "firmware/stock-rwd/1_Most_important/MCM_DMCM_motor_1K001/1K001-RBJ-J040-M1.rwd")
src = (HERE.parent / "src/motor.c").read_text()
for name, addr in (("ID", 0x1A088), ("IQ", 0x1A130)):
    row = re.search(rf"float {name}\[N\] = {{(.*?)}}", src).group(1)
    ours = [float(x.strip().rstrip("f")) for x in row.split(",")]
    stock = [v / 256 * (2 / 3) ** 0.5 for v in struct.unpack_from("<11i", fw.image, addr - fw.start)]
    worst = max(abs(a - b) for a, b in zip(ours, stock, strict=True))
    assert worst < 0.006, f"{name}: off by {worst:.3f} A"
    print(f"{name} table matches 0x{addr:X}, worst difference {worst:.4f} A")

# The stock pack's limits in src/nimh_tables.h against the battery ECU 1K101-RBJ-J060
becm = honda_rwd.load(REPO / "firmware/stock-rwd/1_Most_important/MCM_BECM_battery_1K101/1K101-RBJ-J060-M1.rwd")
src = (HERE.parent / "src/nimh_tables.h").read_text()


def ours(name):
    return tuple(int(x) for x in re.search(rf"{name}\[\] = {{(.*?)}};", src, re.S).group(1).split(",") if x.strip())


def words(addr, n):
    return struct.unpack_from(f">{n}h", becm.image, addr - becm.start)


def stock_map(addr):
    head = struct.unpack_from(">BxBx4xIII", becm.image, addr - becm.start)
    nx, ny, x, y, z = head
    return words(x, nx), words(y, ny), words(z, nx * ny)


for name, addr in (("DIS_W", 0x102B0), ("CHG_W", 0x102EC), ("V_HIGH", 0x10334), ("V_LOW", 0x10354)):
    assert (ours(name + "_X"), ours(name + "_Y"), ours(name + "_Z")) == stock_map(addr), name
for name, addr in (("V_FULL_Z", 0x10478), ("V_EMPTY_Z", 0x1048C)):
    x, y, z = stock_map(addr)
    row = y.index(0) * len(x)
    assert ours("REST_X") == x and ours(name) == z[row:row + len(x)], name
print("stock pack tables match 1K101-RBJ-J060 exactly")
