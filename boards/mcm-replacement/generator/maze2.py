"""Three-layer grid A* (F.Cu, In2.Cu, B.Cu) for the last few connections the autorouter left."""
import heapq, math
import pcbnew
from maze import pad_clusters

MM = pcbnew.FromMM
STEP = 0.2
TW = 0.25
CLR = 0.2
VIA_D, VIA_DRILL = 0.6, 0.3
W = H = 150.0
LAYERS = [pcbnew.F_Cu, pcbnew.In2_Cu, pcbnew.B_Cu]


def _cells_circle(x, y, r):
    for i in range(int((x - r) / STEP) - 1, int((x + r) / STEP) + 2):
        for j in range(int((y - r) / STEP) - 1, int((y + r) / STEP) + 2):
            if (i * STEP - x) ** 2 + (j * STEP - y) ** 2 <= r * r:
                yield (i, j)


def _cells_rect(x0, y0, x1, y1):
    for i in range(int(x0 / STEP) - 1, int(x1 / STEP) + 2):
        for j in range(int(y0 / STEP) - 1, int(y1 / STEP) + 2):
            if x0 <= i * STEP <= x1 and y0 <= j * STEP <= y1:
                yield (i, j)


def _cells_rect_round(x0, y0, x1, y1, r):
    """Cells whose centre lies within r of the rectangle."""
    for i in range(int((x0 - r) / STEP) - 1, int((x1 + r) / STEP) + 2):
        for j in range(int((y0 - r) / STEP) - 1, int((y1 + r) / STEP) + 2):
            x, y = i * STEP, j * STEP
            dx = max(x0 - x, 0, x - x1)
            dy = max(y0 - y, 0, y - y1)
            if dx * dx + dy * dy <= r * r:
                yield (i, j)


def _cells_seg(x0, y0, x1, y1, r):
    n = max(1, int(math.hypot(x1 - x0, y1 - y0) / (STEP / 2)))
    out = set()
    for k in range(n + 1):
        t = k / n
        out.update(_cells_circle(x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, r))
    return out


def obstacles(board, net):
    """Per-layer blocked cells for a track centre, plus cells where a via centre may not go."""
    blk = [set(), set(), set()]
    vblk = set()
    th = TW / 2 + CLR
    vh = VIA_D / 2 + CLR
    for t in board.GetTracks():
        if t.GetNetname() == net:
            continue
        w = pcbnew.ToMM(t.GetWidth()) / 2
        if t.GetClass() == 'PCB_VIA':
            p = t.GetPosition()
            x, y = pcbnew.ToMM(p.x), pcbnew.ToMM(p.y)
            for L in range(3):
                blk[L].update(_cells_circle(x, y, w + th))
            vblk.update(_cells_circle(x, y, w + vh))
            continue
        L = {pcbnew.F_Cu: 0, pcbnew.In2_Cu: 1, pcbnew.B_Cu: 2}.get(t.GetLayer())
        if L is None:
            continue
        a, b = t.GetStart(), t.GetEnd()
        ax, ay, bx, by = pcbnew.ToMM(a.x), pcbnew.ToMM(a.y), pcbnew.ToMM(b.x), pcbnew.ToMM(b.y)
        blk[L].update(_cells_seg(ax, ay, bx, by, w + th))
        vblk.update(_cells_seg(ax, ay, bx, by, w + vh))
    for f in board.GetFootprints():
        for p in f.Pads():
            if p.GetNetname() == net:
                continue
            bb = p.GetBoundingBox()
            x0, y0 = pcbnew.ToMM(bb.GetX()), pcbnew.ToMM(bb.GetY())
            x1, y1 = pcbnew.ToMM(bb.GetRight()), pcbnew.ToMM(bb.GetBottom())
            for L, lay in enumerate(LAYERS):
                if p.IsOnLayer(lay):
                    blk[L].update(_cells_rect_round(x0, y0, x1, y1, th))
            vblk.update(_cells_rect_round(x0, y0, x1, y1, vh))
            if p.GetAttribute() == pcbnew.PAD_ATTRIB_NPTH:
                for L in range(3):
                    blk[L].update(_cells_rect(x0 - th, y0 - th, x1 + th, y1 + th))
    edge = 0.6
    for i in range(int(W / STEP) + 2):
        for j in range(int(edge / STEP) + 2):
            for c in ((i, j), (i, int(H / STEP) - j), (j, i), (int(W / STEP) - j, i)):
                vblk.add(c)
                for L in range(3):
                    blk[L].add(c)
    return blk, vblk


def pad_cells(p):
    bb = p.GetBoundingBox()
    x0, y0 = pcbnew.ToMM(bb.GetX()), pcbnew.ToMM(bb.GetY())
    x1, y1 = pcbnew.ToMM(bb.GetRight()), pcbnew.ToMM(bb.GetBottom())
    cells = set(_cells_rect(x0, y0, x1, y1))
    c = p.GetPosition()
    cells.add((round(pcbnew.ToMM(c.x) / STEP), round(pcbnew.ToMM(c.y) / STEP)))
    return cells


def route(board, pa, pb, net):
    blk, vblk = obstacles(board, net.GetNetname())
    starts, goals = set(), set()
    for L, lay in enumerate(LAYERS):
        if pa.IsOnLayer(lay):
            for c in pad_cells(pa):
                starts.add((L,) + c)
        if pb.IsOnLayer(lay):
            for c in pad_cells(pb):
                goals.add((L,) + c)
    gx = sum(g[1] for g in goals) / len(goals)
    gy = sum(g[2] for g in goals) / len(goals)
    nb = [(1, 0, 1.0), (-1, 0, 1.0), (0, 1, 1.0), (0, -1, 1.0), (1, 1, 1.414), (1, -1, 1.414), (-1, 1, 1.414), (-1, -1, 1.414)]
    openq, came, cost = [], {}, {}
    for s in starts:
        cost[s] = 0
        came[s] = None
        heapq.heappush(openq, (math.hypot(gx - s[1], gy - s[2]), s))
    padcells = {c for g in goals for c in [g[1:]]} | {c for s in starts for c in [s[1:]]}
    found = None
    n_iter = 0
    while openq and n_iter < 3_000_000:
        n_iter += 1
        _, cur = heapq.heappop(openq)
        if cur in goals:
            found = cur
            break
        L, i, j = cur
        moves = []
        for dx, dy, c in nb:
            nxt = (L, i + dx, j + dy)
            if (i + dx, j + dy) in blk[L] and (i + dx, j + dy) not in padcells:
                continue
            moves.append((nxt, c))
        if (i, j) not in vblk and (i, j) not in padcells:
            for L2 in range(3):
                if L2 != L and (i, j) not in blk[L2]:
                    moves.append(((L2, i, j), 8.0))
        for nxt, c in moves:
            prev = came[cur]
            turn = 0.3 if prev and prev[0] == L and (i - prev[1], j - prev[2]) != (nxt[1] - i, nxt[2] - j) else 0
            nc = cost[cur] + c + turn + (0.5 if nxt[0] == 1 else 0)
            if nxt not in cost or nc < cost[nxt]:
                cost[nxt] = nc
                came[nxt] = cur
                heapq.heappush(openq, (nc + math.hypot(gx - nxt[1], gy - nxt[2]), nxt))
    if not found:
        return False
    path = []
    cur = found
    while cur:
        path.append(cur)
        cur = came[cur]
    path.reverse()
    # emit: segments per layer run, vias at layer changes; snap ends to pad centres
    def xy(c):
        return (c[1] * STEP, c[2] * STEP)
    pac = pa.GetPosition(); pbc = pb.GetPosition()
    pts = [(path[0][0], (pcbnew.ToMM(pac.x), pcbnew.ToMM(pac.y)))]
    for k, c in enumerate(path):
        if k and c[0] != path[k - 1][0]:
            v = pcbnew.PCB_VIA(board)
            v.SetPosition(pcbnew.VECTOR2I(MM(xy(c)[0]), MM(xy(c)[1])))
            v.SetWidth(MM(VIA_D)); v.SetDrill(MM(VIA_DRILL)); v.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu)
            v.SetNet(net); board.Add(v)
        pts.append((c[0], xy(c)))
    pts.append((path[-1][0], (pcbnew.ToMM(pbc.x), pcbnew.ToMM(pbc.y))))
    # collapse collinear points per layer
    for (L1, a), (L2, b) in zip(pts, pts[1:]):
        if L1 != L2 or a == b:
            continue
        t = pcbnew.PCB_TRACK(board)
        t.SetStart(pcbnew.VECTOR2I(MM(a[0]), MM(a[1])))
        t.SetEnd(pcbnew.VECTOR2I(MM(b[0]), MM(b[1])))
        t.SetWidth(MM(TW)); t.SetLayer(LAYERS[L1]); t.SetNet(net)
        board.Add(t)
    return True


def finish(board):
    done, failed = [], []
    for code, net in board.GetNetsByNetcode().items():
        if code == 0 or net.GetNetname() == 'GND':
            continue
        clusters = pad_clusters(board, code)
        while len(clusters) > 1:
            best = None
            for pa in clusters[0]:
                for k, cl in enumerate(clusters[1:], 1):
                    for pb in cl:
                        dd = (pa.GetPosition() - pb.GetPosition()).EuclideanNorm()
                        if best is None or dd < best[0]:
                            best = (dd, pa, pb, k)
            _, pa, pb, k = best
            global TW, CLR
            ok = route(board, pa, pb, net)
            if not ok:  # retry tighter (still above the 0.15 mm board rule)
                TW, CLR = 0.2, 0.16
                ok = route(board, pa, pb, net)
                TW, CLR = 0.25, 0.2
            (done if ok else failed).append(net.GetNetname())
            clusters[0] += clusters.pop(k)
    return done, failed
