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
