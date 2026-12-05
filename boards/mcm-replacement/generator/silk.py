"""Bottom-silkscreen name block: board name, revision and, on boards carrying the OI circuit, the OpenInverter
mini mainboard's own artwork and credits (logo, OSHW mark, J. Huebner copyright) as the CC BY-SA licence asks.

Layout is written in viewer coordinates (u right, v down, as seen looking at the bottom side) and mirrored
onto the board. Everything goes in one group so `strip` can replace it without touching the routing.
"""
import pcbnew
import oi_logos

M = pcbnew.FromMM
NAME = 'OPEN-SIGHT'
GROUP = 'open-sight-silk'
LEGACY = ('OVERSIGHT', 'OPEN-SIGHT', 'Insight ZE2 MCM replacement', 'OI circuit:')


def clear_spot(board, w, h, step=2):
    """Centre of the bottom-side window (w x h mm) with the fewest pads and vias in it."""
    pts = [p.GetPosition() for f in board.GetFootprints() for p in f.Pads() if p.IsOnLayer(pcbnew.B_Cu)]
    pts += [t.GetPosition() for t in board.GetTracks() if t.GetClass() == 'PCB_VIA']
    best = None
    for cx in range(int(10 + w / 2), int(141 - w / 2), step):
        for cy in range(int(10 + h / 2), int(141 - h / 2), step):
            n = sum(1 for q in pts if abs(q.x - M(cx)) < M(w / 2) and abs(q.y - M(cy)) < M(h / 2))
            if best is None or n < best[0]:
                best = (n, cx, cy)
    return best[1], best[2]


def strip(board):
    """Remove an earlier name block: our group, plus loose texts from boards made before the group existed."""
    for g in list(board.Groups()):
        if g.GetName() == GROUP:
            for item in list(g.GetItems()):
                board.Remove(item)
            board.Remove(g)
    for d in list(board.GetDrawings()):
        if d.GetLayer() == pcbnew.B_SilkS and isinstance(d, pcbnew.PCB_TEXT) and d.GetText().startswith(LEGACY):
            board.Remove(d)


class _Block:
    def __init__(self, board, cx, cy):
        self.board, self.cx, self.cy = board, cx, cy
        self.group = pcbnew.PCB_GROUP(board)
        self.group.SetName(GROUP)
        board.Add(self.group)

    def _xy(self, u, v):
        return pcbnew.VECTOR2I(M(self.cx - u), M(self.cy + v))

    def _add(self, item):
        self.board.Add(item)
        self.group.AddItem(item)

    def text(self, s, size, u, v, left=False):
        t = pcbnew.PCB_TEXT(self.board)
        t.SetText(s)
        t.SetLayer(pcbnew.B_SilkS)
        t.SetTextSize(pcbnew.VECTOR2I(M(size), M(size)))
        t.SetTextThickness(M(max(size * 0.15, 0.15)))
        t.SetMirrored(True)
        if left:
            t.SetHorizJustify(pcbnew.GR_TEXT_H_ALIGN_LEFT)
        t.SetPosition(self._xy(u, v))
        self._add(t)

    def art(self, polys, u0, v0, scale=1.0):
        """Eagle-frame polygons (y up) with their origin at viewer point (u0, v0)."""
        for p in polys:
            assert not p['holes'], 'silk artwork with holes is not supported'
            s = pcbnew.PCB_SHAPE(self.board, pcbnew.SHAPE_T_POLY)
            s.SetLayer(pcbnew.B_SilkS)
            s.SetFilled(True)
            s.SetWidth(0)
            ps = pcbnew.SHAPE_POLY_SET()  # SetPolyPoints segfaults on a Python list in pcbnew 7
            ps.NewOutline()
            for x, y in p['outer']:
                q = self._xy(u0 + x * scale, v0 - y * scale)
                ps.Append(q.x, q.y)
            s.SetPolyShape(ps)
            self._add(s)


def size(oi):
    return (64, 34) if oi else (56, 16)


def add(board, variant, version, oi=True, at=None):
    """Draw the block; returns its centre (mm). `variant` like 'STM32', `version` like 'v0.2'.
    Pass `at` (from clear_spot) when the board has just had items removed: pcbnew 7 can't iterate footprints then."""
    w, h = size(oi)
    cx, cy = at or clear_spot(board, w, h)
    b = _Block(board, cx, cy)
    top = -h / 2
    b.text(NAME, 5.0, 0, top + 3.5)
    b.text(f'Insight ZE2 MCM replacement  {version}  {variant}', 1.6, 0, top + 9.0)
    if oi:
        # OI logo 9.75 mm square, its caption, the OSHW gear, then the upstream credits beside them
        lu, lv = -w / 2 + 1, top + 23.5           # logo origin = its bottom-left corner
        b.art(oi_logos.OI_LOGO, lu, lv)
        b.text('openinverter.org', 0.8, lu + 4.9, lv + 1.4)
        b.art(oi_logos.OSHW_LOGO, lu + 14.5, lv - 4.0)
        x0 = lu + 19
        b.text(oi_logos.UPSTREAM_TEXT[0], 1.0, x0, lv - 7.0, left=True)   # openinverter.org mainboard mini v1.1
        b.text(oi_logos.UPSTREAM_TEXT[1], 1.0, x0, lv - 4.8, left=True)   # (C) 2020 Johannes Huebner
        b.text('circuit integrated under CC BY-SA 4.0', 1.0, x0, lv - 2.6, left=True)
    return cx, cy
