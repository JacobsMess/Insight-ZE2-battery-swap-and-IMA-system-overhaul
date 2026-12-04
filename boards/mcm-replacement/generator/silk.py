"""Bottom-silkscreen board name and the CC BY-SA attribution for the integrated OI circuit."""
import pcbnew

M = pcbnew.FromMM
LINES = (  # text, height mm, y offset mm from the block centre
    ('OVERSIGHT', 5.0, -4.5),
    ('Insight ZE2 MCM replacement  v0.2  {variant}', 1.6, 1.5),
    ('OI circuit: J. Huebner / openinverter.org, CC BY-SA 4.0', 1.2, 4.0),
)


def clear_spot(board, w=64, h=22, step=2):
    """Centre of the bottom-side window (w x h mm) with the fewest pads and vias in it."""
    pts = [p.GetPosition() for f in board.GetFootprints() for p in f.Pads() if p.IsOnLayer(pcbnew.B_Cu)]
    pts += [t.GetPosition() for t in board.GetTracks() if t.GetClass() == 'PCB_VIA']
    best = None
    for cx in range(10 + w // 2, 141 - w // 2, step):
        for cy in range(10 + h // 2, 141 - h // 2, step):
            n = sum(1 for q in pts if abs(q.x - M(cx)) < M(w / 2) and abs(q.y - M(cy)) < M(h / 2))
            if best is None or n < best[0]:
                best = (n, cx, cy)
    return best[1], best[2]


def add(board, variant):
    x, y = clear_spot(board)
    for text, size, dy in LINES:
        t = pcbnew.PCB_TEXT(board)
        t.SetText(text.format(variant=variant.upper()))
        t.SetLayer(pcbnew.B_SilkS)
        t.SetTextSize(pcbnew.VECTOR2I(M(size), M(size)))
        t.SetTextThickness(M(size * 0.15))
        t.SetMirrored(True)
        t.SetPosition(pcbnew.VECTOR2I(M(x), M(y + dy)))
        board.Add(t)
    return x, y
