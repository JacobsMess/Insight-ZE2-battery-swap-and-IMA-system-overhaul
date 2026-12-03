"""Finish the last few unrouted connections on In2.Cu with a grid A* router.

Each pad gets a short F.Cu stub to a via (placed like the GND fanout), then the
two vias are joined on In2.Cu, avoiding every via, through-hole pad and existing
In2 track with clearance.
"""
import heapq, math
import pcbnew

MM = pcbnew.FromMM
STEP = 0.2       # grid, mm
TW = 0.25        # track width, mm
CLR = 0.25       # clearance used for routing, mm
VIA_D, VIA_DRILL = 0.6, 0.3
W = H = 150.0


def _obstacles(board, skip_net):
    """Return a set of blocked grid cells on In2 (for tracks of width TW)."""
    blocked = set()
    halo = TW / 2 + CLR

    def block_circle(x, y, r):
        rr = r + halo
        for i in range(int((x - rr) / STEP), int((x + rr) / STEP) + 2):
            for j in range(int((y - rr) / STEP), int((y + rr) / STEP) + 2):
                if (i * STEP - x) ** 2 + (j * STEP - y) ** 2 <= rr * rr:
                    blocked.add((i, j))

    def block_seg(x0, y0, x1, y1, w):
        n = max(1, int(math.hypot(x1 - x0, y1 - y0) / (STEP / 2)))
        for k in range(n + 1):
            t = k / n
            block_circle(x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, w / 2)

    def block_rect(bb, extra=0.0):
        x0 = pcbnew.ToMM(bb.GetX()) - halo - extra
        y0 = pcbnew.ToMM(bb.GetY()) - halo - extra
        x1 = pcbnew.ToMM(bb.GetRight()) + halo + extra
        y1 = pcbnew.ToMM(bb.GetBottom()) + halo + extra
        for i in range(int(x0 / STEP), int(x1 / STEP) + 2):
            for j in range(int(y0 / STEP), int(y1 / STEP) + 2):
                blocked.add((i, j))

    for t in board.GetTracks():
        if t.GetNetname() == skip_net:
            continue
        if t.GetClass() == 'PCB_VIA':
            p = t.GetPosition()
            block_circle(pcbnew.ToMM(p.x), pcbnew.ToMM(p.y), pcbnew.ToMM(t.GetWidth()) / 2)
        elif t.GetLayer() == pcbnew.In2_Cu:
            a, b = t.GetStart(), t.GetEnd()
            block_seg(pcbnew.ToMM(a.x), pcbnew.ToMM(a.y), pcbnew.ToMM(b.x), pcbnew.ToMM(b.y), pcbnew.ToMM(t.GetWidth()))
    for f in board.GetFootprints():
        for p in f.Pads():
            if p.GetAttribute() in (pcbnew.PAD_ATTRIB_PTH, pcbnew.PAD_ATTRIB_NPTH) and p.GetNetname() != skip_net:
                block_rect(p.GetBoundingBox())
    # board edge keep-out
    for i in range(int(W / STEP) + 1):
        for j in range(0, int(1.0 / STEP)):
            blocked.update({(i, j), (i, int(H / STEP) - j), (j, i), (int(W / STEP) - j, i)})
    return blocked


def _astar(blocked, s, g):
    nb = [(1, 0, 1), (-1, 0, 1), (0, 1, 1), (0, -1, 1), (1, 1, 1.414), (1, -1, 1.414), (-1, 1, 1.414), (-1, -1, 1.414)]
    openq = [(0, s)]
    came = {s: None}
    cost = {s: 0}
    while openq:
        _, cur = heapq.heappop(openq)
        if cur == g:
            path = []
            while cur:
                path.append(cur)
                cur = came[cur]
            return path[::-1]
        for dx, dy, c in nb:
            n = (cur[0] + dx, cur[1] + dy)
            if n in blocked and n != g:
                continue
            nc = cost[cur] + c + (0.4 if came[cur] and (cur[0] - came[cur][0], cur[1] - came[cur][1]) != (dx, dy) else 0)
            if n not in cost or nc < cost[n]:
                cost[n] = nc
                came[n] = cur
                heapq.heappush(openq, (nc + math.hypot(g[0] - n[0], g[1] - n[1]), n))
    return None


def _simplify(path):
    out = [path[0]]
    for a, b in zip(path[1:], path[2:]):
        d1 = (a[0] - out[-1][0], a[1] - out[-1][1])
        d2 = (b[0] - a[0], b[1] - a[1])
        if (d1[0] * d2[1] - d1[1] * d2[0]) != 0:
            out.append(a)
    out.append(path[-1])
    return out


def _via_spot(board, pad, blocked_in2):
    """Free via spot next to pad: clear of other pads on F.Cu and of In2 obstacles."""
    c = pad.GetPosition()
    cx, cy = pcbnew.ToMM(c.x), pcbnew.ToMM(c.y)
    bb = pad.GetBoundingBox()
    hw, hh = pcbnew.ToMM(bb.GetWidth()) / 2, pcbnew.ToMM(bb.GetHeight()) / 2
    others = []
    for f in board.GetFootprints():
        for p in f.Pads():
            if p is not pad:
                b = p.GetBoundingBox()
                others.append((pcbnew.ToMM(b.GetX()), pcbnew.ToMM(b.GetY()), pcbnew.ToMM(b.GetRight()), pcbnew.ToMM(b.GetBottom())))
    vias = [(pcbnew.ToMM(t.GetPosition().x), pcbnew.ToMM(t.GetPosition().y)) for t in board.GetTracks() if t.GetClass() == 'PCB_VIA']
    ftracks = [t for t in board.GetTracks() if t.GetClass() == 'PCB_TRACK' and t.GetLayer() == pcbnew.F_Cu]
    outer = [t for t in board.GetTracks() if t.GetClass() == 'PCB_TRACK' and t.GetNetname() != pad.GetNetname()
             and t.GetLayer() in (pcbnew.F_Cu, pcbnew.B_Cu)]
    r = VIA_D / 2 + CLR
    for ext in (0.0, 0.4, 0.8, 1.2, 1.8, 2.6, 3.4, 4.2, 5.0, 6.0):
        for ang in range(0, 360, 15):
            ux, uy = math.cos(math.radians(ang)), math.sin(math.radians(ang))
            d = abs(ux) * hw + abs(uy) * hh + r + ext
            x, y = cx + ux * d, cy + uy * d
            if any(x0 - r < x < x1 + r and y0 - r < y < y1 + r for x0, y0, x1, y1 in others):
                continue
            if any((x - vx) ** 2 + (y - vy) ** 2 < (VIA_D + CLR) ** 2 for vx, vy in vias):
                continue
            if (round(x / STEP), round(y / STEP)) in blocked_in2:
                continue
            hit = False
            for t in outer:
                a, b = t.GetStart(), t.GetEnd()
                if _seg_dist((x, y), (x, y), (pcbnew.ToMM(a.x), pcbnew.ToMM(a.y)),
                             (pcbnew.ToMM(b.x), pcbnew.ToMM(b.y))) < VIA_D / 2 + pcbnew.ToMM(t.GetWidth()) / 2 + CLR:
                    hit = True
                    break
            if hit:
                continue
            # the stub must not cross foreign F.Cu tracks
            ok = True
            for t in ftracks:
                if t.GetNetname() == pad.GetNetname():
                    continue
                a, b = t.GetStart(), t.GetEnd()
                if _seg_dist((cx, cy), (x, y), (pcbnew.ToMM(a.x), pcbnew.ToMM(a.y)), (pcbnew.ToMM(b.x), pcbnew.ToMM(b.y))) < (TW + pcbnew.ToMM(t.GetWidth())) / 2 + CLR:
                    ok = False
                    break
            if ok:
                return x, y
    return None


def _seg_dist(p1, p2, q1, q2):
    def pt_seg(p, a, b):
        ax, ay = a; bx, by = b; px, py = p
        dx, dy = bx - ax, by - ay
        L = dx * dx + dy * dy
        t = 0 if L == 0 else max(0, min(1, ((px - ax) * dx + (py - ay) * dy) / L))
        return math.hypot(px - ax - t * dx, py - ay - t * dy)
    # segments assumed non-crossing check via endpoint distances plus a crossing test
    def ccw(a, b, c):
        return (c[1] - a[1]) * (b[0] - a[0]) > (b[1] - a[1]) * (c[0] - a[0])
    if ccw(p1, q1, q2) != ccw(p2, q1, q2) and ccw(p1, p2, q1) != ccw(p1, p2, q2):
        return 0.0
    return min(pt_seg(p1, q1, q2), pt_seg(p2, q1, q2), pt_seg(q1, p1, p2), pt_seg(q2, p1, p2))


def _add_track(board, net, a, b, layer, w=TW):
    t = pcbnew.PCB_TRACK(board)
    t.SetStart(pcbnew.VECTOR2I(MM(a[0]), MM(a[1])))
    t.SetEnd(pcbnew.VECTOR2I(MM(b[0]), MM(b[1])))
    t.SetWidth(MM(w))
    t.SetLayer(layer)
    t.SetNet(net)
    board.Add(t)


def _add_via(board, net, p):
    v = pcbnew.PCB_VIA(board)
    v.SetPosition(pcbnew.VECTOR2I(MM(p[0]), MM(p[1])))
    v.SetWidth(MM(VIA_D))
    v.SetDrill(MM(VIA_DRILL))
    v.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu)
    v.SetNet(net)
    board.Add(v)


def finish(board):
    """Route every remaining ratsnest edge between two pads on In2. Returns (done, failed)."""
    done, failed = [], []
    board.BuildConnectivity()
    conn = board.GetConnectivity()
    todo = []
    for code, net in board.GetNetsByNetcode().items():
        if code == 0 or net.GetNetname() == 'GND':
            continue
        clusters = pad_clusters(board, code)
        while len(clusters) > 1:
            # join the two closest clusters first
            best = None
            for pa in clusters[0]:
                for k, cl in enumerate(clusters[1:], 1):
                    for pb in cl:
                        dd = (pa.GetPosition() - pb.GetPosition()).EuclideanNorm()
                        if best is None or dd < best[0]:
                            best = (dd, pa, pb, k)
            _, pa, pb, k = best
            todo.append((net, pa, pb))
            clusters[0] += clusters.pop(k)
    for net, a, b in todo:
        blocked = _obstacles(board, net.GetNetname())
        va, vb = _via_spot(board, a, blocked), _via_spot(board, b, blocked)
        if not va or not vb:
            failed.append(net.GetNetname())
            continue
        s = (round(va[0] / STEP), round(va[1] / STEP))
        g = (round(vb[0] / STEP), round(vb[1] / STEP))
        blocked.discard(s)
        blocked.discard(g)
        path = _astar(blocked, s, g)
        if not path:
            failed.append(net.GetNetname())
            continue
        pts = [(i * STEP, j * STEP) for i, j in _simplify(path)]
        va2, vb2 = pts[0], pts[-1]
        for p, v in ((a, va2), (b, vb2)):
            c = p.GetPosition()
            _add_track(board, net, (pcbnew.ToMM(c.x), pcbnew.ToMM(c.y)), v, pcbnew.F_Cu)
            _add_via(board, net, v)
        for p, q in zip(pts, pts[1:]):
            _add_track(board, net, p, q, pcbnew.In2_Cu)
        done.append(net.GetNetname())
        board.BuildConnectivity()
        conn = board.GetConnectivity()
    return done, failed


def pad_clusters(board, code):
    """Group a net's pads by copper connectivity through its tracks and vias (union-find)."""
    pads = [p for f in board.GetFootprints() for p in f.Pads() if p.GetNetCode() == code]
    if len(pads) < 2:
        return [pads] if pads else []
    tracks = [t for t in board.GetTracks() if t.GetNetCode() == code]
    items = pads + tracks
    parent = list(range(len(items)))

    def find(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    def union(i, j):
        parent[find(i)] = find(j)

    idx = {id(x): k for k, x in enumerate(items)}
    tol = MM(0.002)
    for t in tracks:
        if t.GetClass() == 'PCB_VIA':
            pts, layers = [t.GetPosition()], None
            rad = t.GetWidth() // 2
        else:
            pts, layers = [t.GetStart(), t.GetEnd()], t.GetLayer()
            rad = t.GetWidth() // 2
        for u in tracks:
            if u is t:
                continue
            if u.GetClass() == 'PCB_VIA':
                if any((p - u.GetPosition()).EuclideanNorm() <= u.GetWidth() // 2 for p in pts):
                    union(idx[id(t)], idx[id(u)])
            elif t.GetClass() == 'PCB_VIA' or u.GetLayer() == layers:
                for p in pts:
                    for q in (u.GetStart(), u.GetEnd()):
                        if (p - q).EuclideanNorm() <= tol or (t.GetClass() == 'PCB_VIA' and (p - q).EuclideanNorm() <= rad):
                            union(idx[id(t)], idx[id(u)])
        for pad in pads:
            on = pad.IsOnLayer(layers) if layers is not None else True
            if on and any(pad.HitTest(p) for p in pts):
                union(idx[id(t)], idx[id(pad)])
    groups = {}
    for p in pads:
        groups.setdefault(find(idx[id(p)]), []).append(p)
    return list(groups.values())


def _connected(conn, p, q):
    # pads are in the same cluster if the connectivity graph links them
    items = conn.GetConnectedPads(p)
    return any(x.m_Uuid == q.m_Uuid for x in items) if items is not None else False
