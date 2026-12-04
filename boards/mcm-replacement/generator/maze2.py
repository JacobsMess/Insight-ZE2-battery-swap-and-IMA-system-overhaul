"""Three-layer grid A* (F.Cu, In2.Cu, B.Cu) for the last few connections the autorouter left."""
import heapq, math, os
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
            if t.GetClass() == 'PCB_VIA':  # keep own-net vias a hole-to-hole distance apart
                p = t.GetPosition()
                vblk.update(_cells_circle(pcbnew.ToMM(p.x), pcbnew.ToMM(p.y), VIA_D))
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
    """Cells where a track centre sits wholly on the pad (shrunk by half a track width), plus the centre."""
    bb = p.GetBoundingBox()
    x0, y0 = pcbnew.ToMM(bb.GetX()), pcbnew.ToMM(bb.GetY())
    x1, y1 = pcbnew.ToMM(bb.GetRight()), pcbnew.ToMM(bb.GetBottom())
    m = TW / 2
    cells = set(_cells_rect(x0 + m, y0 + m, x1 - m, y1 - m)) if x1 - x0 > 2 * m and y1 - y0 > 2 * m else set()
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
    padcells = goals | starts  # (layer, i, j): a pad only exempts cells on its own copper layers
    padxy = {c[1:] for c in padcells}
    found = None
    n_iter = 0
    while openq and n_iter < 6_000_000:
        n_iter += 1
        _, cur = heapq.heappop(openq)
        if cur in goals:
            found = cur
            break
        L, i, j = cur
        moves = []
        for dx, dy, c in nb:
            nxt = (L, i + dx, j + dy)
            if (i + dx, j + dy) in blk[L] and nxt not in padcells:
                continue
            moves.append((nxt, c))
        if (i, j) not in vblk and (i, j) not in padxy:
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


def connect(board, code, net, done, failed):
    """Join a net's pad clusters one pair at a time. Returns True if the net ends up whole."""
    clusters = pad_clusters(board, code)
    whole = True
    while len(clusters) > 1:
            best = None
            for pa in clusters[0]:
                for k, cl in enumerate(clusters[1:], 1):
                    for pb in cl:
                        dd = (pa.GetPosition() - pb.GetPosition()).EuclideanNorm()
                        if best is None or dd < best[0]:
                            best = (dd, pa, pb, k)
            _, pa, pb, k = best
            global TW, CLR, STEP
            ok = False
            # coarse first; then tighter and on a finer grid for dense pin fields (all >= the 0.15 mm board rule)
            for STEP, TW, CLR in ((0.2, 0.25, 0.2), (0.2, 0.2, 0.16), (0.1, 0.15, 0.16)):
                ok = route(board, pa, pb, net)
                if ok:
                    break
            STEP, TW, CLR = 0.2, 0.25, 0.2
            (done if ok else failed).append(net.GetNetname())
            whole &= ok
            clusters[0] += clusters.pop(k)
    return whole


def blockers(board, pads, keep, radius=1.0):
    """Signal nets whose copper passes within radius mm of any of these pads (never GND or kept nets)."""
    r = MM(radius)
    names = set()
    for t in board.GetTracks():
        n = t.GetNetname()
        if n in keep or n == 'GND' or not n:
            continue
        for p in pads:
            c = p.GetPosition()
            if t.GetClass() == 'PCB_VIA':
                hit = (t.GetPosition() - c).EuclideanNorm() < r
            else:
                hit = pcbnew.SEG(t.GetStart(), t.GetEnd()).Distance(c) < r
            if hit:
                names.add(n)
                break
    return names


def rip(board, names):
    """Remove every track and via of these nets in one sweep (pcbnew's track list is stale after Remove)."""
    doomed = [t for t in board.GetTracks() if t.GetNetname() in names]
    for t in doomed:
        board.Remove(t)
    board.BuildConnectivity()


RAILS = {'OI_3V3', 'MINI_VCC', '+3V3', '3V3'}


def _nets(board):
    return {n.GetNetname(): (c, n) for c, n in board.GetNetsByNetcode().items() if c and n.GetNetname() != 'GND'}


def finish(board, keep=(), scratch=None):
    """Route what the autorouter left. A net whose pads are boxed in gets one rip-up attempt: the small
    signal nets crowding its pads are lifted, it is routed, then they are re-routed.
    Rip-up runs on a board reloaded from `scratch` (pcbnew 7's SWIG track proxies go stale after mixing
    Python-added and removed tracks). Returns (board, done, failed) - use the returned board."""
    done, failed = [], []
    nets = _nets(board)
    stuck = [name for name, (c, n) in nets.items() if not connect(board, c, n, done, [])]
    keep = set(keep) | RAILS
    # rip-up rounds, one stuck net at a time, always from the best board so far: lift the signal nets crowding
    # that net's pads and try a few routing orders; accept a result only if no more nets are left open
    best = scratch.replace('.kicad_pcb', '_best.kicad_pcb') if scratch else None
    seen = {frozenset(stuck)}
    for rnd in range(3 * len(stuck) + 3):
        if not stuck or not scratch:
            break
        target = stuck[rnd % len(stuck)]
        others = [n for n in stuck if n != target]
        board.Save(best)
        result = None
        for attempt in range(3):
            board = pcbnew.LoadBoard(best)
            board.BuildConnectivity()
            nets = _nets(board)
            pads = [p for f in board.GetFootprints() for p in f.Pads() if p.GetNetname() == target]
            lift = sorted(blockers(board, pads, keep | set(stuck)))
            rip(board, set(lift))
            order = ([target] + lift, lift + [target], [target] + lift[::-1])[attempt]
            still = [n for n in order if not connect(board, *nets[n], done, [])] + others
            print(f'rip-up {rnd}.{attempt} for {target}: lifted {lift}, open {still}')
            if result is None or len(still) < len(result):
                board.Save(scratch)
                result = still
            if len(still) < len(stuck):
                break
        if len(result) > len(stuck) or frozenset(result) in seen:
            board = pcbnew.LoadBoard(best)  # no gain: keep the pre-round board, try the next net
            continue
        seen.add(frozenset(result))
        stuck = result
        board = pcbnew.LoadBoard(scratch)
    if best and os.path.exists(best):
        os.remove(best)
    if scratch:  # hand back a freshly loaded board so callers never touch stale track proxies
        board.Save(scratch)
        board = pcbnew.LoadBoard(scratch)
    board.BuildConnectivity()
    failed += stuck
    return board, done, failed
