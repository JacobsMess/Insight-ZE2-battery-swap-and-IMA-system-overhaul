"""One-click presets on real stock RWDs (needs RWD_DIR, like test_editor.py)."""
import glob
import os
from pathlib import Path

import pytest

from insight_live import editor, presets

RWD_DIR = Path(os.environ.get("RWD_DIR", "/mnt/project-files/insight/pcm-flash"))
REF = next(iter(glob.glob(str(RWD_DIR / "37805-RBJ-3150-M1.[Rr][Ww][Dd]*"))), None)
pytestmark = pytest.mark.skipif(REF is None, reason="set RWD_DIR to the folder with the stock 37805 RWDs")


def versions():
    found = sorted(glob.glob(str(RWD_DIR / "37805-RBJ-*-M1.[Rr][Ww][Dd]*")))
    return found or [None]


@pytest.mark.parametrize("path", versions(), ids=lambda p: Path(p).name.split("-")[2] if p else "none")
def test_presets_on_every_version(path, tmp_path):
    s = editor.Session(path, ref=REF)
    assert presets.apply(s, "Stage 1 EV budget")[-1].startswith("applied")
    budget = s.table(presets._index("1BE6C"))
    assert max(max(r) for r in budget.z) > 3000            # raised from the stock flat 3 kW rows
    presets.apply(s, "Auto-stop off")
    for tag in presets.AUTOSTOP_TABLES:
        assert all(v >= 100 for v in s.table(presets._index(tag)).z[0])
    s.undo()                                                 # one undo takes the whole auto-stop preset back
    for tag in presets.AUTOSTOP_TABLES:
        assert s.table(presets._index(tag)).z == s.stock_table(presets._index(tag)).z
    presets.apply(s, "Auto-stop off")
    out = tmp_path / "p.RWD"
    s.export(out, "presets test")
    assert out.exists()
    presets.apply(s, "Stock")
    assert not s.changes()
