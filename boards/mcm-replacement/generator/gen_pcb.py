"""Build the PCB from design.build(variant): place, route (Freerouting), pour, DRC.

Run with the system python (KiCad's pcbnew module):
    /usr/bin/python3 gen_pcb.py <variant> <schematic-uuid-json>
"""
import json, os, re, subprocess, sys
import pcbnew

sys.path.insert(0, os.path.dirname(__file__))
import design  # noqa: E402

MM = pcbnew.FromMM
W = H = 150.0
FPDIRS = [os.environ.get('KICAD7_FOOTPRINT_DIR', '/usr/share/kicad/footprints')]
FREEROUTING_JAR = os.environ.get('FREEROUTING_JAR', 'freerouting-1.9.0.jar')
POWER_NETS = {'VBU', 'VBU_F', 'V12', 'CNT_OUT', 'PRE_OUT', 'MINI12', 'BMS12', 'BUCK_SW', '+5V',
              'IGHLD', 'IGHLD2'}  # project net class 'Power' (widths come from CLASSES)

# placement regions (x0, y0, x1, y1) in mm; harness connectors are fixed
REGIONS = {
    'power': (58, 3, 134, 34),
    'mcu': (13, 36, 45, 111),
    'mpi': (105, 36, 135, 111),
    'oi': (48, 36, 103, 111),          # where the plug-in module used to sit
    'drivers': (54, 112, 134, 147),
    'can': (13, 112, 52, 147),
}
COLW = {'power': 24, 'mcu': 32, 'mpi': 30, 'drivers': 22, 'can': 18, 'oi': 27}
GAPS = {'power': 1.4, 'mcu': 1.4, 'mpi': 0.9, 'drivers': 1.2, 'can': 1.2, 'oi': 1.0}
FIXED = {  # ref-note -> (x, y, rot)
    'MCM connector A': (5, 14, 0), 'MCM connector B': (5, 72, 0),
    'MCM connector C': (140, 14, 0), 'MCM connector E': (140, 66, 0),
}


def load_fp(fpid, projdir):
    lib, name = fpid.split(':', 1)
    for d in [os.path.join(projdir, 'lib')] + FPDIRS:
        p = os.path.join(d, lib + '.pretty')
        if os.path.isdir(p) and os.path.exists(os.path.join(p, name + '.kicad_mod')):
            fp = pcbnew.FootprintLoad(p, name)
            fp.SetFPIDAsString(fpid)
            return fp
    raise FileNotFoundError(fpid)


def courtyard(fp):
    bb = fp.GetBoundingBox(False, False)
    return pcbnew.ToMM(bb.GetWidth()), pcbnew.ToMM(bb.GetHeight()), bb


def build(variant, uuids, outdir):
    d = design.build(variant)
    board = pcbnew.BOARD()
    board.SetCopperLayerCount(4)
    ds = board.GetDesignSettings()
    ds.SetCopperLayerCount(4)
    ds.m_TrackMinWidth = MM(0.2)
    ds.m_ViasMinSize = MM(0.6)
    ds.m_MinClearance = MM(0.2)
    board.SetLayerType(pcbnew.In1_Cu, pcbnew.LT_POWER)
    # outline
    pts = [(0, 0), (W, 0), (W, H), (0, H)]
    for i in range(4):
        seg = pcbnew.PCB_SHAPE(board)
        seg.SetShape(pcbnew.SHAPE_T_SEGMENT)
        seg.SetStart(pcbnew.VECTOR2I(MM(pts[i][0]), MM(pts[i][1])))
        seg.SetEnd(pcbnew.VECTOR2I(MM(pts[(i + 1) % 4][0]), MM(pts[(i + 1) % 4][1])))
        seg.SetLayer(pcbnew.Edge_Cuts)
        seg.SetWidth(MM(0.1))
        board.Add(seg)
    # nets
    netmap = {}
    for name in sorted(d.nets()):
        ni = pcbnew.NETINFO_ITEM(board, name)
        board.Add(ni)
        netmap[name] = ni
    sheet_uuid = uuids['sheets']
    mismatches = []
    fps = {}
    for p in d.parts:
        if p['lib'].startswith('power:'):
            continue
        fp = load_fp(p['fp'], outdir)
        fp.SetReference(p['ref'])
        fp.SetValue(p['value'])
        su = uuids['symbols'][p['ref']]
        fp.SetPath(pcbnew.KIID_PATH(f"/{sheet_uuid[p['sheet']]}/{su}"))
        if p['dnp']:
            fp.SetAttributes(fp.GetAttributes() | pcbnew.FP_EXCLUDE_FROM_BOM | pcbnew.FP_EXCLUDE_FROM_POS_FILES)
        pads = {pad.GetNumber() for pad in fp.Pads() if pad.GetNumber()}
        want = set(p['pins'])
        import symlib
        sympins = {q['num'] for q in symlib.pins(symlib.get(p['lib'], design.LIBS))}
        if pads != sympins and not (pads <= sympins or sympins <= pads):
            mismatches.append((p['ref'], p['fp'], sorted(sympins - pads), sorted(pads - sympins)))
        for pad in fp.Pads():
            net = p['pins'].get(pad.GetNumber())
            if net:
                pad.SetNet(netmap[net])
        board.Add(fp)
        fps[p['ref']] = (fp, p)
    # fixed placement
    for ref, (fp, p) in fps.items():
        key = p['note'] or p['value']
        if key in FIXED:
            x, y, rot = FIXED[key]
            fp.SetOrientationDegrees(rot)
            fp.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))
            # align pad 1 to the anchor
            p1 = [pad for pad in fp.Pads() if pad.GetNumber() == '1'][0]
            off = p1.GetPosition() - fp.GetPosition()
            fp.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)) - off)
            fp.SetLocked(True)
    # mounting holes in the corners (placeholders)
    holes = [r for r, (f, p) in fps.items() if p['lib'] == 'Mechanical:MountingHole']
    for r, (x, y) in zip(holes, [(4, 4), (146, 4), (146, 146), (4, 146)]):
        fps[r][0].SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))
    # buck converter: fixed compact layout (hot loop Cin-U1-D5 tight, L1 and Cout beside)
    buck = {}
    for r, (f, p) in fps.items():
        nets = set(p['pins'].values())
        v = p['value']
        if v.startswith('TPS54360'):
            buck['U'] = f
        elif v == 'B360A':
            buck['D'] = f
        elif v == '22u' and p['lib'] == 'Device:L':
            buck['L'] = f
        elif v == '4u7 50V':
            buck.setdefault('CIN', []).append(f)
        elif 'BUCK_BOOT' in nets:
            buck['CB'] = f
        elif v == '22u' and p['lib'] == 'Device:C' and '+5V' in nets:
            buck.setdefault('COUT', []).append(f)
        elif nets & {'BUCK_RT', 'BUCK_COMP', 'BUCK_CC', 'BUCK_FB'}:
            buck.setdefault('SMALL', []).append(f)
    ax, ay = 18.0, 4.0
    place = [('U', 0, ax + 11, ay + 6), ('D', 0, ax + 11, ay + 13), ('L', 0, ax + 24, ay + 9), ('CB', 0, ax + 11, ay + 0.8)]
    for key, i, x, y in place:
        f = buck[key]
        f.SetPosition(pcbnew.VECTOR2I(MM(x), MM(y)))
    for i, f in enumerate(buck['CIN']):
        f.SetOrientationDegrees(90)
        f.SetPosition(pcbnew.VECTOR2I(MM(ax + 1.5 + i * 3.0), MM(ay + 6)))
    for i, f in enumerate(buck['COUT']):
        f.SetOrientationDegrees(90)
        f.SetPosition(pcbnew.VECTOR2I(MM(ax + 33 + i * 3.6), MM(ay + 9)))
    for i, f in enumerate(buck['SMALL']):
        f.SetPosition(pcbnew.VECTOR2I(MM(ax + 1.5 + (i % 5) * 3.0), MM(ay + 18 + (i // 5) * 2.6)))
    placed_buck = {id(x) for k, v in buck.items() for x in (v if isinstance(v, list) else [v])}
    # shelf packing per region
    overflow = []
    for region, (x0, y0, x1, y1) in REGIONS.items():
        members = [(r, f, p) for r, (f, p) in fps.items()
                   if p['sheet'] == region and (p['note'] or p['value']) not in FIXED
                   and p['lib'] != 'Mechanical:MountingHole' and id(f) not in placed_buck]
        if region == 'power':
            members += []
        # pack in add order inside narrow columns so each circuit block stays together
        colw = min(x1 - x0, COLW.get(region, 26))
        cx0 = x0
        cx, cy, rowh, colmax = cx0, y0, 0, 0
        for r, f, p in members:
            w, h, bb = courtyard(f)
            gap = GAPS.get(region, 0.8) + (1.2 if (w > 6 and h > 6) else 0)
            if cx + w > cx0 + max(colw, w) + 0.01 and cx > cx0:
                cx, cy, rowh = cx0, cy + rowh + gap, 0
            if cy + h > y1 and cy > y0:  # column full: next column
                cx0 = cx0 + colmax + gap
                cx, cy, rowh, colmax = cx0, y0, 0, 0
            f.SetPosition(pcbnew.VECTOR2I(0, 0))
            bb = f.GetBoundingBox(False, False)
            f.SetPosition(pcbnew.VECTOR2I(MM(cx) - bb.GetX(), MM(cy) - bb.GetY()))
            cx += w + gap
            rowh = max(rowh, h)
            colmax = max(colmax, cx - gap - cx0)
        if cx0 + colmax > x1 + 0.01:
            overflow.append((region, round(cx0 + colmax - x1, 1)))
    # harness parts sheet: only connectors (fixed). Everything else placed.
    # GND plane on In1, GND pours on outer layers after routing
    return board, d, mismatches, overflow, netmap


def fanout(board, netmap, nets=('GND',), via_d=0.6, drill=0.3, clr=0.25):
    """Give every SMD pad on these nets a short track to a via into the inner plane."""
    pads = [p for f in board.GetFootprints() for p in f.Pads()]
    boxes = []
    for p in pads:
        bb = p.GetBoundingBox()
        boxes.append((pcbnew.ToMM(bb.GetX()), pcbnew.ToMM(bb.GetY()),
                      pcbnew.ToMM(bb.GetRight()), pcbnew.ToMM(bb.GetBottom()), p))
    vias = []
    added = 0
    r = via_d / 2 + clr

    def free(x, y, src):
        if not (1.0 < x < W - 1.0 and 1.0 < y < H - 1.0):
            return False
        for x0, y0, x1, y1, p in boxes:
            if p is src:
                continue
            if x0 - r < x < x1 + r and y0 - r < y < y1 + r:
                return False
        return all((x - vx) ** 2 + (y - vy) ** 2 > (via_d + clr) ** 2 for vx, vy in vias)

    for p in pads:
        if p.GetNetname() not in nets or p.GetAttribute() != pcbnew.PAD_ATTRIB_SMD:
            continue
        if not p.IsOnLayer(pcbnew.F_Cu):
            continue
        c = p.GetPosition()
        cx, cy = pcbnew.ToMM(c.x), pcbnew.ToMM(c.y)
        fc = p.GetParent().GetPosition()
        fx, fy = pcbnew.ToMM(fc.x), pcbnew.ToMM(fc.y)
        bb = p.GetBoundingBox()
        hw, hh = pcbnew.ToMM(bb.GetWidth()) / 2, pcbnew.ToMM(bb.GetHeight()) / 2
        dx, dy = cx - fx, cy - fy
        dirs = []
        if abs(dx) > 1e-3 or abs(dy) > 1e-3:
            n = (dx * dx + dy * dy) ** 0.5
            dirs.append((dx / n, dy / n))
        dirs += [(1, 0), (-1, 0), (0, 1), (0, -1), (0.707, 0.707), (-0.707, 0.707), (0.707, -0.707), (-0.707, -0.707)]
        done = False
        for ext in (0.0, 0.5, 1.0, 1.6, 2.4):
            for ux, uy in dirs:
                d = abs(ux) * hw + abs(uy) * hh + via_d / 2 + clr + ext
                vx, vy = cx + ux * d, cy + uy * d
                if free(vx, vy, p):
                    via = pcbnew.PCB_VIA(board)
                    via.SetPosition(pcbnew.VECTOR2I(MM(vx), MM(vy)))
                    via.SetWidth(MM(via_d))
                    via.SetDrill(MM(drill))
                    via.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu)
                    via.SetNet(p.GetNet())
                    via.SetLocked(True)
                    board.Add(via)
                    t = pcbnew.PCB_TRACK(board)
                    t.SetStart(c)
                    t.SetEnd(pcbnew.VECTOR2I(MM(vx), MM(vy)))
                    t.SetWidth(MM(0.3))
                    t.SetLayer(pcbnew.F_Cu)
                    t.SetNet(p.GetNet())
                    t.SetLocked(True)
                    board.Add(t)
                    vias.append((vx, vy))
                    # the new via is an obstacle for later vias
                    boxes.append((vx - via_d / 2, vy - via_d / 2, vx + via_d / 2, vy + via_d / 2, None))
                    added += 1
                    done = True
                    break
            if done:
                break
    return added


def dedupe(board):
    """Remove duplicate tracks/vias (fanout items come back in the session file)."""
    seen, dup = set(), []
    for t in board.GetTracks():
        if t.GetClass() == 'PCB_VIA':
            k = ('v', t.GetPosition().x // 1000, t.GetPosition().y // 1000)
        else:
            a, b = t.GetStart(), t.GetEnd()
            ends = tuple(sorted([(a.x // 1000, a.y // 1000), (b.x // 1000, b.y // 1000)]))
            k = ('t', t.GetLayer(), ends)
        if k in seen:
            dup.append(t)
        seen.add(k)
    for t in dup:
        board.Remove(t)
    return len(dup)


def drop_dangling(board):
    removed = 0
    for _ in range(5):
        board.BuildConnectivity()
        conn = board.GetConnectivity()
        bad = [t for t in board.GetTracks() if t.GetClass() == 'PCB_TRACK' and conn.TestTrackEndpointDangling(t, False)]
        for t in bad:
            board.Remove(t)
        removed += len(bad)
        if not bad:
            break
    return removed


def write_project_rules(outdir, variant):
    import json as _j
    pro = os.path.join(outdir, f'mcm_replacement_{variant}.kicad_pro')
    cls = [{"name": "Default", "clearance": 0.15, "track_width": 0.25, "via_diameter": 0.6, "via_drill": 0.3,
            "microvia_diameter": 0.3, "microvia_drill": 0.1, "diff_pair_width": 0.2, "diff_pair_gap": 0.25,
            "diff_pair_via_gap": 0.25, "wire_width": 6, "bus_width": 12, "line_style": 0, "pcb_color": "rgba(0, 0, 0, 0.000)", "schematic_color": "rgba(0, 0, 0, 0.000)"},
           {"name": "Supply", "clearance": 0.2, "track_width": 1.2, "via_diameter": 0.8, "via_drill": 0.4,
            "microvia_diameter": 0.3, "microvia_drill": 0.1, "diff_pair_width": 0.2, "diff_pair_gap": 0.25,
            "diff_pair_via_gap": 0.25, "wire_width": 6, "bus_width": 12, "line_style": 0, "pcb_color": "rgba(0, 0, 0, 0.000)", "schematic_color": "rgba(0, 0, 0, 0.000)"},
           {"name": "Power", "clearance": 0.2, "track_width": 0.8, "via_diameter": 0.8, "via_drill": 0.4,
            "microvia_diameter": 0.3, "microvia_drill": 0.1, "diff_pair_width": 0.2, "diff_pair_gap": 0.25,
            "diff_pair_via_gap": 0.25, "wire_width": 6, "bus_width": 12, "line_style": 0, "pcb_color": "rgba(0, 0, 0, 0.000)", "schematic_color": "rgba(0, 0, 0, 0.000)"}]
    data = {"meta": {"filename": os.path.basename(pro), "version": 1},
            "board": {"design_settings": {"rules": {"min_clearance": 0.15, "min_track_width": 0.15, "min_via_diameter": 0.5,
                                                    "min_through_hole_diameter": 0.3, "min_copper_edge_clearance": 0.3,
                                                    "min_hole_clearance": 0.25, "min_hole_to_hole": 0.25,
                                                    "min_silk_clearance": 0.0, "min_text_height": 0.8, "min_text_thickness": 0.08}}},
            "net_settings": {"classes": cls, "meta": {"version": 3}, "net_colors": None, "netclass_assignments": None,
                             "netclass_patterns": [{"netclass": c, "pattern": n} for c, (nets, *_x) in CLASSES.items() for n in sorted(nets)]},
            "schematic": {}, "sheets": [], "text_variables": {}}
    _j.dump(data, open(pro, 'w'), indent=2)


TARGET_W = {'VBU': 1.2, 'VBU_F': 1.2, 'V12': 1.2, 'CNT_OUT': 0.8, 'PRE_OUT': 0.8, 'MINI12': 0.8, 'BMS12': 0.8,
            'BUCK_SW': 0.8, '+5V': 0.8, 'IGHLD': 0.6, 'IGHLD2': 0.6, 'VBUS': 0.6}


def _seg_seg(a0, a1, b0, b1):
    def pt(p, a, b):
        dx, dy = b[0] - a[0], b[1] - a[1]
        L = dx * dx + dy * dy
        t = 0 if L == 0 else max(0, min(1, ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / L))
        return ((p[0] - a[0] - t * dx) ** 2 + (p[1] - a[1] - t * dy) ** 2) ** 0.5

    def ccw(a, b, c):
        return (c[1] - a[1]) * (b[0] - a[0]) > (b[1] - a[1]) * (c[0] - a[0])
    if ccw(a0, b0, b1) != ccw(a1, b0, b1) and ccw(a0, a1, b0) != ccw(a0, a1, b1):
        return 0.0
    return min(pt(a0, b0, b1), pt(a1, b0, b1), pt(b0, a0, a1), pt(b1, a0, a1))


def widen_power(board, clr=0.2, steps=(1.2, 1.0, 0.8, 0.6, 0.5, 0.4, 0.3)):
    """Grow power tracks towards their target width wherever clearance allows (neck down where it doesn't)."""
    mm = pcbnew.ToMM
    obst = {}  # layer -> list of (netcode, kind, geometry)
    for t in board.GetTracks():
        if t.GetClass() == 'PCB_VIA':
            p = t.GetPosition()
            for L in (pcbnew.F_Cu, pcbnew.In2_Cu, pcbnew.B_Cu):
                obst.setdefault(L, []).append((t.GetNetCode(), 'c', (mm(p.x), mm(p.y)), mm(t.GetWidth()) / 2, t.m_Uuid.AsString()))
        else:
            a, b = t.GetStart(), t.GetEnd()
            obst.setdefault(t.GetLayer(), []).append((t.GetNetCode(), 's', ((mm(a.x), mm(a.y)), (mm(b.x), mm(b.y))), mm(t.GetWidth()) / 2, t.m_Uuid.AsString()))
    for f in board.GetFootprints():
        for p in f.Pads():
            bb = p.GetBoundingBox()
            rect = (mm(bb.GetX()), mm(bb.GetY()), mm(bb.GetRight()), mm(bb.GetBottom()))
            for L in (pcbnew.F_Cu, pcbnew.In2_Cu, pcbnew.B_Cu):
                if p.IsOnLayer(L):
                    obst.setdefault(L, []).append((p.GetNetCode(), 'r', rect, 0.0, None))
    changed = 0
    for t in list(board.GetTracks()):
        if t.GetClass() == 'PCB_VIA' or t.GetNetname() not in TARGET_W:
            continue
        a, b = t.GetStart(), t.GetEnd()
        A, B = (mm(a.x), mm(a.y)), (mm(b.x), mm(b.y))
        tid = t.m_Uuid.AsString()
        target = TARGET_W[t.GetNetname()]
        for w in [s for s in steps if s <= target]:
            if w <= mm(t.GetWidth()):
                break
            ok = True
            reach = w / 2 + clr
            bx0, by0 = min(A[0], B[0]) - reach - 3, min(A[1], B[1]) - reach - 3
            bx1, by1 = max(A[0], B[0]) + reach + 3, max(A[1], B[1]) + reach + 3
            for net, kind, g, r, item in obst.get(t.GetLayer(), []):
                if net == t.GetNetCode() or item == tid:
                    continue
                if kind == 'c':
                    if not (bx0 < g[0] < bx1 and by0 < g[1] < by1):
                        continue
                    d = _seg_seg(A, B, g, g) - r
                elif kind == 's':
                    if max(g[0][0], g[1][0]) < bx0 or min(g[0][0], g[1][0]) > bx1 or max(g[0][1], g[1][1]) < by0 or min(g[0][1], g[1][1]) > by1:
                        continue
                    d = _seg_seg(A, B, g[0], g[1]) - r
                else:
                    x0, y0, x1, y1 = g
                    if x1 < bx0 or x0 > bx1 or y1 < by0 or y0 > by1:
                        continue
                    # distance from segment to rectangle (sample along the segment)
                    n = max(2, int(((A[0] - B[0]) ** 2 + (A[1] - B[1]) ** 2) ** 0.5 / 0.1))
                    d = min(((max(x0 - (A[0] + (B[0] - A[0]) * k / n), 0, (A[0] + (B[0] - A[0]) * k / n) - x1)) ** 2 +
                             (max(y0 - (A[1] + (B[1] - A[1]) * k / n), 0, (A[1] + (B[1] - A[1]) * k / n) - y1)) ** 2) ** 0.5
                            for k in range(n + 1))
                if d < reach:
                    ok = False
                    break
            if ok:
                t.SetWidth(pcbnew.FromMM(w))
                lst = obst.get(t.GetLayer(), [])
                for k, e in enumerate(lst):
                    if e[4] == tid:
                        lst[k] = (e[0], e[1], e[2], w / 2, tid)
                        break
                changed += 1
                break
    return changed


def add_zone(board, netmap, layer, net='GND', margin=0.5, prio=0):
    z = pcbnew.ZONE(board)
    z.SetLayer(layer)
    z.SetNet(netmap[net])
    ol = z.Outline()
    ol.NewOutline()
    for x, y in [(margin, margin), (W - margin, margin), (W - margin, H - margin), (margin, H - margin)]:
        ol.Append(MM(x), MM(y))
    z.SetLocalClearance(MM(0.3))
    z.SetMinThickness(MM(0.25))
    z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
    z.SetThermalReliefGap(MM(0.3))
    z.SetThermalReliefSpokeWidth(MM(0.4))
    z.SetAssignedPriority(prio)
    board.Add(z)
    return z


CLASSES = {  # name: (nets, width um, clearance um, via padstack)
    # routed narrow with extra clearance; widen_power() grows them to the target afterwards
    'Supply': ({'VBU', 'VBU_F', 'V12'}, 300, 500, 'Via[0-3]_800:400_um'),
    # USB VBUS (5 V, 0.5 A) stays in Default: its fan-out sits between 0.5 mm-pitch USB-C pads
    'Power': ({'CNT_OUT', 'PRE_OUT', 'MINI12', 'BMS12', 'BUCK_SW', '+5V', 'IGHLD', 'IGHLD2'}, 300, 400,
              'Via[0-3]_800:400_um'),
}


def _block_end(s, start):
    depth = 0
    for k in range(start, len(s)):
        if s[k] == '(':
            depth += 1
        elif s[k] == ')':
            depth -= 1
            if depth == 0:
                return k + 1
    raise ValueError('unbalanced')


def dsn_classes(path, power_nets=None):
    """Move power nets out of kicad_default into their own wider classes; bump default clearance."""
    s = open(path).read()
    st = s.index('(class kicad_default')
    en = _block_end(s, st)
    block = s[st:en]
    head_end = block.index('(circuit')
    names = re.findall(r'"[^"]*"|[^\s()]+', block[len('(class kicad_default'):head_end])
    moved = set().union(*[c[0] for c in CLASSES.values()])
    keep = [n for n in names if n.strip('"') not in moved]
    block = '(class kicad_default ' + ' '.join(keep) + '\n      ' + block[head_end:]
    block = re.sub(r'\(clearance [\d.]+\)', '(clearance 230)', block)
    extra = ''
    for cname, (nets, w, clr, via) in CLASSES.items():
        present = [n for n in names if n.strip('"') in nets]
        if present:
            extra += (f'\n    (class {cname} ' + ' '.join(present) +
                      f'\n      (circuit (use_via "{via}"))\n      (rule (width {w}) (clearance {clr}))\n    )')
    s = s[:st] + block + extra + s[en:]
    vs = s.find('(padstack "Via[0-3]_600:300_um"')
    if '(padstack "Via[0-3]_800:400_um"' not in s:
        pad = ('(padstack "Via[0-3]_800:400_um"\n      (shape (circle F.Cu 800))\n      (shape (circle In1.Cu 800))\n'
               '      (shape (circle In2.Cu 800))\n      (shape (circle B.Cu 800))\n      (attach off)\n    )\n    ')
        s = s[:vs] + pad + s[vs:]
    s = re.sub(r'\(via "Via\[0-3\]_600:300_um"(?: "Via\[0-3\]_800:400_um")?\)',
               '(via "Via[0-3]_600:300_um" "Via[0-3]_800:400_um")', s)
    open(path, 'w').write(s)


def import_ses(board, ses, dsn):
    """Add wires and vias from a Specctra session file."""
    txt = open(ses).read()
    res = re.search(r'\(resolution\s+(\w+)\s+(\d+)\)', txt)
    unit, div = res.group(1), int(res.group(2))
    scale = {'um': 1e-3, 'mm': 1.0, 'mil': 0.0254, 'inch': 25.4}[unit] / div
    layers = {'F.Cu': pcbnew.F_Cu, 'In1.Cu': pcbnew.In1_Cu, 'In2.Cu': pcbnew.In2_Cu, 'B.Cu': pcbnew.B_Cu}
    vias_def = {}
    for m in re.finditer(r'\(padstack\s+"?([^"\s]+)"?\s+\(shape\s+\(circle\s+\S+\s+([\d.]+)', txt):
        vias_def[m.group(1)] = float(m.group(2)) * scale
    nets = board.GetNetsByName()
    nwire = nvia = 0
    for nm in re.finditer(r'\(net\s+("[^"]*"|\S+)(.*?)\n\s{6}\)', txt, re.S):
        name = nm.group(1).strip('"')
        body = nm.group(2)
        net = nets[name] if name in nets else None
        for w in re.finditer(r'\(path\s+(\S+)\s+([\d.]+)\s+([-\d.\s]+)\)', body):
            layer = layers[w.group(1)]
            width = float(w.group(2)) * scale
            nums = [float(v) for v in w.group(3).split()]
            pts = [(nums[i] * scale, -nums[i + 1] * scale) for i in range(0, len(nums), 2)]
            for a, b in zip(pts, pts[1:]):
                t = pcbnew.PCB_TRACK(board)
                t.SetStart(pcbnew.VECTOR2I(MM(a[0]), MM(a[1])))
                t.SetEnd(pcbnew.VECTOR2I(MM(b[0]), MM(b[1])))
                t.SetWidth(MM(width))
                t.SetLayer(layer)
                if net:
                    t.SetNet(net)
                board.Add(t)
                nwire += 1
        for v in re.finditer(r'\(via\s+"?([^"\s]+)"?\s+([-\d.]+)\s+([-\d.]+)', body):
            via = pcbnew.PCB_VIA(board)
            via.SetPosition(pcbnew.VECTOR2I(MM(float(v.group(2)) * scale), MM(-float(v.group(3)) * scale)))
            big = '800' in v.group(1)
            via.SetWidth(MM(0.8 if big else 0.6))
            via.SetDrill(MM(0.4 if big else 0.3))
            via.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu)
            if net:
                via.SetNet(net)
            board.Add(via)
            nvia += 1
    return nwire, nvia


if __name__ == '__main__':
    variant = sys.argv[1]
    outdir = str(design.ROOT / variant)
    uuids = json.load(open(os.path.join(outdir, 'uuids.json')))
    board, d, mism, overflow, netmap = build(variant, uuids, outdir)
    print('pad/pin mismatches:', mism or 'none')
    print('region overflow:', overflow or 'none')
    pcbfile = os.path.join(outdir, f'mcm_replacement_{variant}.kicad_pcb')
    add_zone(board, netmap, pcbnew.In1_Cu)
    print('GND fanout vias', fanout(board, netmap))
    board.Save(pcbfile)
    if '--place-only' in sys.argv:
        sys.exit(0)
    dsn = os.path.join(outdir, 'route.dsn')
    ses = os.path.join(outdir, 'route.ses')
    pcbnew.ExportSpecctraDSN(board, dsn)
    dsn_classes(dsn, POWER_NETS)
    passes = os.environ.get('MP', '25')

    def route(dsn_in, ses_out, mp):
        if os.path.exists(ses_out):
            os.remove(ses_out)
        r = subprocess.run(['xvfb-run', '-a', 'java', '-jar', FREEROUTING_JAR, '-de', dsn_in, '-do', ses_out,
                            '-mp', str(mp)], capture_output=True, text=True, timeout=7000)
        log = [l for l in (r.stdout + r.stderr).splitlines() if 'INFO' in l]
        print('freerouting rc', r.returncode, '\n'.join(log[-3:]))

    if '--second-pass-only' not in sys.argv:
        route(dsn, ses, passes)
    # second pass: start from the routed board, finish what's left
    board2, d2, _, _, netmap2 = build(variant, uuids, outdir)
    add_zone(board2, netmap2, pcbnew.In1_Cu)
    fanout(board2, netmap2)
    import_ses(board2, ses, None)
    dedupe(board2)
    drop_dangling(board2)
    dsn2 = os.path.join(outdir, 'route2.dsn')
    ses2 = os.path.join(outdir, 'route2.ses')
    pcbnew.ExportSpecctraDSN(board2, dsn2)
    dsn_classes(dsn2, POWER_NETS)
    route(dsn2, ses2, 8)
