"""Build the VCU project from design.py.   Usage: /usr/bin/python3 build.py [check|sch|route|finish] ...

check   pin functions, power pins, header, BOM codes (no KiCad board needed)
sch     KiCad schematic, one sheet per block
route   place the parts and run Freerouting (needs FREEROUTING_JAR)
finish  import the routing, pour, DRC, netlist comparison, JLC files, pin-map table
"""
import csv, json, os, re, shutil, subprocess, sys, uuid
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import design  # noqa: E402  (puts the shared generator folder on the path)
import make_lib, symlib  # noqa: E402
from sexp import Str, dump, first, find  # noqa: E402

OUT = design.ROOT / 'kicad'
FAB = OUT / 'fab'
PCB = OUT / 'vcu.kicad_pcb'
SES = OUT / 'route.ses'
W, H = 151.8, 150.0
SHEETS = [('power', 'Power and wake'), ('safety', 'Contactor supply, watchdog latch and interlock'),
          ('drivers', 'Coil, relay and 12 V outputs'), ('can', 'CAN transceivers'), ('inputs', 'Sensors and switches'),
          ('mcu', 'Processor'), ('harness', 'MCM header')]
POWER = {'VBU', 'VBU_F', 'V12', 'SAFE_F', 'SAFE_OUT', 'SAFE_RET', 'COIL12', 'INV12', 'BMS12', 'DCDC_EN', 'BUCK_SW', '+5V',
         'MAINP_LS', 'PRE_LS', 'OUT1_S', 'MAINP_S', 'PRE_S', 'RLY1', 'RLY2', 'OUT1', 'OUT2', 'INV_F', 'V12_INV', 'ESP_5V'}
GAP = 1.4                       # between parts. Everything sits right of x = 47: the space behind socket E is for a future board
REGIONS = {'can': (84, 25, 113, 62), 'power': (114, 25, 143, 86), 'safety': (47.5, 25, 83, 62), 'mcu': (47.5, 88, 82, 103),
           'inputs': (121, 94, 140.5, 141), 'drivers': (47.5, 88, 115, 142)}
BUCK_AT = (47.3, 62.5)
MCU_AT = (100.5, 76)
ESP_AT = (142, 141)             # socket pin 1, antenna end towards the bottom edge. The input parts sit under the module
LCSC = {   # parts the shared table lacks; numbers from boards/mcm-spoof/hw/jlc_parts.py or the LCSC page
    ('0R47', 'R_2512_6332Metric'): 'C21097', ('1k', 'R_1206_3216Metric'): 'C4410',
    ('NCE6020AK', 'TO-252-2'): 'C108639',
    ('SMBJ33A', 'D_SMB'): 'C19077586', ('74LVC1G17', 'SOT-353_SC-70-5'): 'C10425',
    ('74LVC1G74', 'VSSOP-8_2.3x2mm_P0.5mm'): 'C70285', ('TPS3820-33', 'SOT-23-5'): 'C130064',
    ('220k', 'R_0603_1608Metric'): 'C22961', ('15k', 'R_0603_1608Metric'): 'C22809', ('9k1', 'R_0603_1608Metric'): 'C23260',
    ('PTC 3A hold', 'Fuse_2920_7451Metric'): 'C6165175',   # BORN SMD2920-300/33N, 30 V; the shared table's part is nearly out of stock
}


def check():
    """Every rule that can be proved from the netlist alone."""
    d, errs = design.build(), []
    sym = symlib.get('MCU_ST_STM32G4:STM32G474RETx')
    alts = {}
    for u in find(sym, 'symbol'):
        for p in find(u, 'pin'):
            alts[str(first(p, 'name')[1]).split('-')[0]] = [str(a[1]) for a in find(p, 'alternate')]
    for pin, (net, need, _) in design.STM32.items():
        if need and not any(re.match(need, a) for a in alts[pin]):
            errs.append(f'{pin} cannot be {need} for {net}: {alts[pin]}')
    if len({v[0] for v in design.STM32.values()}) != len(design.STM32):
        errs.append('one net on two processor pins')
    for p in d.parts:
        for q in symlib.pins(symlib.get(p['lib'], design.LIBS)):
            if q['type'] == 'power_in' and not p['pins'].get(q['num']):
                errs.append(f"{p['ref']} {p['value']} power pin {q['num']} {q['name']} open")
    errs += [f'net {n} has one pin' for n, m in d.nets().items() if len(m) < 2]
    errs += [f'{p} has no wire in the stock plug' for p in design.HEADER if p not in design.WIRED]
    # a bridged header pin must not close the interlock or the safety loop
    xy = make_lib.header_pins()
    for ret in ('SAFE_RET', 'ILK_RET'):
        for a in (p for p, v in design.HEADER.items() if v[0] == ret):
            for b, (x, y) in xy.items():
                gap = ((x - xy[a][0]) ** 2 + (y - xy[a][1]) ** 2) ** .5
                net = design.HEADER.get(b, ('',))[0]
                if b != a and gap < 4.5 and net not in ('', 'GND'):
                    errs.append(f'{ret} on {a} is {gap:.1f} mm from {net} on {b}')
    bad = [(p['ref'], p['value']) for p in d.parts if p['lib'] == 'Device:D_Zener' and p['pins']['2'] not in ('GND', 'COIL_CL')]
    errs += [f'TVS anode not on ground: {b}' for b in bad]
    setup_bom()
    import jlc_bom
    for p in d.parts:
        if jlc_bom.assembled(p) and (p['value'], p['fp'].split(':')[1]) not in jlc_bom.LCSC:
            errs.append(f"no LCSC number for {p['value']} {p['fp']}")
    print('check:', 'OK' if not errs else '\n  '.join(['FAILED'] + errs), f'({len(d.parts)} parts, {len(d.nets())} nets)')
    return not errs


def setup_bom():
    import jlc_bom
    jlc_bom.LCSC.update(LCSC)
    jlc_bom.HAND_FIT_FP = ('PinHeader_', 'Honda_MCM_Header', 'ESP32_DevKitC')


def sch():
    import gen_sch
    gen_sch.SHEETS, design.COMPANY = SHEETS, 'Insight ZE2 VCU'
    d = design.build()
    OUT.mkdir(exist_ok=True)
    make_lib.main()
    shutil.copytree(make_lib.LIB, OUT / 'lib', dirs_exist_ok=True)
    f = OUT / 'uuids.json'
    ids = json.loads(f.read_text()) if f.exists() else {}
    root = ids.setdefault('root', str(uuid.uuid4()))
    sheets = ids.setdefault('sheets', {})
    for s, _ in SHEETS:
        sheets.setdefault(s, str(uuid.uuid4()))
    syms = ids.setdefault('symbols', {})
    items = []
    eff = gen_sch.eff
    for i, (s, title) in enumerate(SHEETS):
        (OUT / f'{s}.kicad_sch').write_text(dump(gen_sch.build_sheet(d, s, 'vcu', root, sheets[s], syms)) + '\n')
        x, y = 30 + (i % 3) * 90, 40 + (i // 3) * 60
        items.append(['sheet', ['at', x, y], ['size', 70, 35], ['fields_autoplaced'],
                      ['stroke', ['width', 0.1524], ['type', 'solid']], ['fill', ['color', 0, 0, 0, 0.0]], ['uuid', Str(sheets[s])],
                      ['property', Str('Sheetname'), Str(title), ['at', x, y - 0.7, 0], eff(justify='left bottom')],
                      ['property', Str('Sheetfile'), Str(f'{s}.kicad_sch'), ['at', x, y + 35.6, 0], eff(justify='left top')],
                      ['instances', ['project', Str('vcu'), ['path', Str(f'/{root}'), ['page', Str(str(i + 2))]]]]])
    doc = ['kicad_sch', ['version', '20230121'], ['generator', 'eeschema'], ['uuid', Str(root)], ['paper', Str('A3')],
           ['title_block', ['title', Str('Honda Insight ZE2 VCU')], ['rev', Str(design.VERSION)], ['company', Str(design.COMPANY)],
            ['comment', 1, Str('Generated by boards/vcu/generator. Untested design')]],
           ['lib_symbols']] + items + [['sheet_instances', ['path', Str('/'), ['page', Str('1')]]]]
    (OUT / 'vcu.kicad_sch').write_text(dump(doc) + '\n')
    (OUT / 'sym-lib-table').write_text('(sym_lib_table\n  (lib (name "VCU")(type "KiCad")(uri "${KIPRJMOD}/lib/VCU.kicad_sym")(options "")(descr ""))\n)\n')
    (OUT / 'fp-lib-table').write_text('(fp_lib_table\n  (lib (name "VCU")(type "KiCad")(uri "${KIPRJMOD}/lib/VCU.pretty")(options "")(descr ""))\n)\n')
    f.write_text(json.dumps(ids))
    return True


# ------------------------------------------------------------------ board
def shared():
    import gen_pcb, maze2
    for m in (gen_pcb, maze2):
        m.W, m.H = W, H
    wide = {'VBU', 'VBU_F', 'V12', 'SAFE_F', 'SAFE_OUT', 'SAFE_RET', 'COIL12', 'INV_F', 'V12_INV', 'INV12'}
    gen_pcb.POWER_NETS = POWER
    gen_pcb.CLASSES = {'Supply': (wide, 800, 200, 'Via[0-3]_800:400_um'), 'Power': (POWER - wide, 500, 200, 'Via[0-3]_800:400_um')}
    gen_pcb.TARGET_W = {n: 1.2 if n in wide else 0.8 for n in POWER}
    return gen_pcb


def outline():
    """Board edge from the frozen measurements: the rectangle less its edge notches."""
    cuts = {r['name']: [float(r[k]) for k in ('x', 'y', 'd_or_x1', 'y1')] for r in make_lib.features('cut')}
    left = sorted((c for c in cuts.values() if c[0] == 0), key=lambda c: c[1])
    right = sorted((c for c in cuts.values() if c[0] != 0), key=lambda c: c[1])
    pts = []
    for x0, y0, x1, y1 in right:
        pts += [(W, y0), (x0, y0), (x0, y1), (W, y1)]
    for x0, y0, x1, y1 in reversed(left):
        pts += [(0, y1), (x1, y1), (x1, y0), (0, y0)]
    pts = [(W, 0)] + pts + [(0, 0)]
    inside = lambda p: not any(c[0] < p[0] < c[2] and c[1] < p[1] < c[3] for c in cuts.values())  # noqa: E731
    out = []
    for p in pts:                                     # drop corners a notch removes
        corner = p in ((0, 0), (W, 0), (W, H), (0, H))
        cut = any(c[0] <= p[0] <= c[2] and c[1] <= p[1] <= c[3] for c in cuts.values())
        if (not corner or not cut) and inside(p) and (not out or out[-1] != p):
            out.append(p)
    return out


def court(f):
    """Courtyard rectangle in mm, read from the drawing so it's never stale after a move."""
    import pcbnew
    bb = [i.GetBoundingBox() for i in f.GraphicalItems() if i.GetLayer() == pcbnew.F_CrtYd]
    mm = pcbnew.ToMM
    return (mm(min(b.GetX() for b in bb)), mm(min(b.GetY() for b in bb)), mm(max(b.GetRight() for b in bb)), mm(max(b.GetBottom() for b in bb)))


def keep_clear(b, x0, y0, x1, y1):
    import pcbnew
    z = pcbnew.ZONE(b)
    z.SetIsRuleArea(True)
    z.SetDoNotAllowCopperPour(True)
    z.SetDoNotAllowTracks(True)
    z.SetDoNotAllowVias(True)
    z.SetDoNotAllowPads(False)
    z.SetDoNotAllowFootprints(False)
    z.SetLayerSet(pcbnew.LSET.AllCuMask(4))
    o = z.Outline()
    o.NewOutline()
    for x, y in ((x0, y0), (x1, y0), (x1, y1), (x0, y1)):
        o.Append(pcbnew.FromMM(x), pcbnew.FromMM(y))
    b.Add(z)


def place():
    import pcbnew
    g, mm = shared(), pcbnew.FromMM
    d = design.build()
    ids = json.loads((OUT / 'uuids.json').read_text())
    b = pcbnew.BOARD()
    b.SetCopperLayerCount(4)
    ds = b.GetDesignSettings()
    ds.SetCopperLayerCount(4)
    ds.m_TrackMinWidth, ds.m_ViasMinSize, ds.m_MinClearance = mm(0.2), mm(0.6), mm(0.2)
    b.SetLayerType(pcbnew.In1_Cu, pcbnew.LT_POWER)
    pts = outline()
    for a, c in zip(pts, pts[1:] + pts[:1]):
        s = pcbnew.PCB_SHAPE(b)
        s.SetShape(pcbnew.SHAPE_T_SEGMENT)
        s.SetStart(pcbnew.VECTOR2I(mm(a[0]), mm(a[1])))
        s.SetEnd(pcbnew.VECTOR2I(mm(c[0]), mm(c[1])))
        s.SetLayer(pcbnew.Edge_Cuts)
        s.SetWidth(mm(0.1))
        b.Add(s)
    nets = {}
    for n in sorted(d.nets()):
        nets[n] = pcbnew.NETINFO_ITEM(b, n)
        b.Add(nets[n])
    fps = {}
    for p in d.parts:
        if p['lib'].startswith('power:'):
            continue
        f = g.load_fp(p['fp'], str(OUT))
        f.SetReference(p['ref'])
        f.SetValue(p['value'])
        f.SetPath(pcbnew.KIID_PATH(f"/{ids['sheets'][p['sheet']]}/{ids['symbols'][p['ref']]}"))
        sym = {q['num'] for q in symlib.pins(symlib.get(p['lib'], design.LIBS))}
        pads = {q.GetNumber() for q in f.Pads() if q.GetNumber()}
        assert set(k for k, v in p['pins'].items() if v) <= pads and pads <= sym, (p['ref'], pads ^ sym)
        for q in f.Pads():
            if p['pins'].get(q.GetNumber()):
                q.SetNet(nets[p['pins'][q.GetNumber()]])
        b.Add(f)
        fps[p['ref']] = (f, p)
    at = lambda f, x, y, r=0: (f.SetOrientationDegrees(r), f.SetPosition(pcbnew.VECTOR2I(mm(x), mm(y))))  # noqa: E731
    done = set()
    holes = iter(make_lib.features('hole'))
    for r, (f, p) in fps.items():
        if p['sheet'] == 'harness':
            spot = {'Socket E breakout': (20, 30), 'Future board': (38, 30)}.get(p['value'], (0, 0))
            h = next(holes) if p['lib'].startswith('Mech') else dict(zip('xy', spot))
            at(f, float(h['x']), float(h['y']))
            done.add(r)
    # buck converter: hot loop kept tight
    ax, ay = BUCK_AT
    small = cin = cout = 0
    for r, (f, p) in fps.items():
        v, n = p['value'], set(p['pins'].values())
        if p['sheet'] != 'power':
            continue
        pos = {'TPS54360DDA': (11, 6), 'B360A': (11, 13)}.get(v) or ((24, 9) if p['lib'] == 'Device:L' else None) \
            or ((11, .8) if 'BUCK_BOOT' in n else None)
        rot = 0
        if v == '4u7 50V':
            pos, rot, cin = (1.5 + 3 * cin, 6), 90, cin + 1
        elif v == '22u' and '+5V' in n and p['lib'] == 'Device:C':
            pos, rot, cout = (33 + 3.6 * cout, 9), 90, cout + 1
        elif not pos and n & {'BUCK_RT', 'BUCK_COMP', 'BUCK_CC', 'BUCK_FB'}:
            pos, small = (1.5 + (small % 5) * 3, 18 + (small // 5) * 2.6), small + 1
        if pos:
            at(f, ax + pos[0], ay + pos[1], rot)
            done.add(r)
    # processor: one decoupling capacitor at each supply pin, crystal beside pins 5 and 6
    mx, my = MCU_AT
    vdd = iter([(-5.2, -9.4, 0), (9.6, -4.4, 90), (5.2, 9.4, 0), (-9.6, 5, 90)])      # pins 64, 48, 32, 16
    vdda = iter([(1.9, 9.4, 0), (-1.4, 9.4, 0)])                                       # pins 28 and 29
    for r, (f, p) in fps.items():
        n, v = set(p['pins'].values()), p['value']
        if p['sheet'] != 'mcu':
            continue
        pos = ((0, 0, 0) if v == 'STM32G474RBT3' else next(vdd) if v == '100n' and '+3V3' in n
               else next(vdda) if v in ('1u', '100n') and 'VDDA' in n else (9.6, 1, 90) if v == '4u7'
               else (ESP_AT[0] - mx, ESP_AT[1] - my, 180) if 'ESP32' in v else (121 - mx, 88.5 - my, 0) if v == 'B540C' else (130 - mx, 88.5 - my, 90) if v == '22u' else (-4.9, 9.4, 0) if '600R' in v else (-11.5, -1.5, 0) if v == '8MHz'
               else (-11.5, -4.7, 0) if v == '12p' and 'HSE_IN' in n else (-11.5, 1.7, 0) if v == '12p' else None)
        if pos:
            at(f, mx + pos[0], my + pos[1], pos[2])
            done.add(r)
    # everything else: first free spot in its region, large parts first
    boxes = [(0, 0, W, 23.5)]
    grid = lambda v: pcbnew.ToMM(v)  # noqa: E731
    for r, (f, p) in fps.items():
        if r not in done:
            continue
        if 'ESP32' in p['value'] or p['lib'].startswith('VCU:MCM'):
            for q in f.Pads():
                x, y = grid(q.GetPosition().x), grid(q.GetPosition().y)
                boxes.append((x - 1.4, y - 1.4, x + 1.4, y + 1.4))
        else:
            boxes.append(court(f))
    over = []
    for region, (x0, y0, x1, y1) in REGIONS.items():
        todo = [(r, court(f)[2] - court(f)[0], court(f)[3] - court(f)[1]) for r, (f, p) in fps.items()
                if p['sheet'] == region and r not in done]
        for r, w, h in sorted(todo, key=lambda t: -(t[1] * t[2] > 25 and region != 'inputs')):
            f, spot = fps[r][0], None
            for iy in range(int((y1 - y0 - h) * 4) + 1):
                y = y0 + iy / 4
                x = x0
                while x + w <= x1:
                    hit = [b[2] for b in boxes if b[0] < x + w + GAP and b[2] > x - GAP and b[1] < y + h + GAP and b[3] > y - GAP]
                    if not hit:
                        spot = (x, y)
                        break
                    x = max(hit) + GAP + .01
                if spot:
                    break
            if not spot:
                over.append((region, r))
                continue
            f.SetPosition(pcbnew.VECTOR2I(0, 0))
            f.SetPosition(pcbnew.VECTOR2I(mm(spot[0] - court(f)[0]), mm(spot[1] - court(f)[1])))
            boxes.append((*spot, spot[0] + w, spot[1] + h))
    print('region overflow:', over or 'none')
    keep_clear(b, 114.5, 142.5, 144, 150)                # no copper under the ESP32 antenna
    g.add_zone(b, nets, pcbnew.In1_Cu)
    print('ground vias', g.fanout(b, nets))
    # the autorouter boxes this processor pin in, so lay its track first
    import maze2
    b.BuildConnectivity()
    assert maze2.connect(b, nets['V12_SNS'].GetNetCode(), nets['V12_SNS'], [], []), 'V12_SNS'
    return b, nets, not over


def route():
    import pcbnew
    g = shared()
    b, _, ok = place()
    b.Save(str(PCB))
    if not ok or '--place-only' in sys.argv:
        return ok
    dsn = Path('/tmp/vcu.dsn')
    SES.unlink(missing_ok=True)
    pcbnew.ExportSpecctraDSN(b, str(dsn))
    g.dsn_classes(str(dsn))
    r = subprocess.run(['xvfb-run', '-a', 'java', '-jar', g.FREEROUTING_JAR, '-de', str(dsn), '-do', str(SES),
                        '-mp', os.environ.get('MP', '20'), '-oit', '2'], capture_output=True, text=True, timeout=3000)
    print('\n'.join([x for x in (r.stdout + r.stderr).splitlines() if 'INFO' in x][-3:]))
    return SES.exists()


def write_rules():
    g = shared()
    g.write_project_rules(str(OUT), 'vcu')
    old = OUT / 'mcm_replacement_vcu.kicad_pro'
    data = json.loads(old.read_text())
    data['meta']['filename'] = 'vcu.kicad_pro'
    (OUT / 'vcu.kicad_pro').write_text(json.dumps(data, indent=2) + '\n')
    old.unlink()


def finish():
    import pcbnew, maze2, jlc_bom, jlc_gerbers
    g = shared()
    b, _, _ = place()
    write_rules()
    print('imported', g.import_ses(b, str(SES), None), 'duplicates', g.dedupe(b), 'dangling', g.drop_dangling(b))
    b.BuildConnectivity()
    b, done, failed = maze2.finish(b, keep=POWER, scratch='/tmp/vcu_ripup.kicad_pcb')
    nets = {n.GetNetname(): n for n in b.GetNetsByNetcode().values()}
    print('finishing router:', sorted(set(done)), 'failed:', failed, 'duplicates', g.dedupe(b), 'widened', g.widen_power(b))
    for layer in (pcbnew.F_Cu, pcbnew.B_Cu):
        g.add_zone(b, nets, layer, prio=1)
    t = pcbnew.PCB_TEXT(b)
    t.SetText(f'{design.NAME} v{design.VERSION}   UNTESTED - 12 V ONLY')
    t.SetLayer(pcbnew.F_SilkS)
    t.SetTextSize(pcbnew.VECTOR2I(pcbnew.FromMM(1.5), pcbnew.FromMM(1.5)))
    t.SetTextThickness(pcbnew.FromMM(0.25))
    t.SetPosition(pcbnew.VECTOR2I(pcbnew.FromMM(92), pcbnew.FromMM(147)))
    b.Add(t)
    b.Save(str(PCB))
    b = pcbnew.LoadBoard(str(PCB))
    b.BuildConnectivity()
    pcbnew.ZONE_FILLER(b).Fill(b.Zones())
    b.Save(str(PCB))
    write_rules()
    b = pcbnew.LoadBoard(str(PCB))
    b.BuildConnectivity()
    ds = b.GetDesignSettings()
    ds.m_NetSettings.m_DefaultNetClass.SetClearance(pcbnew.FromMM(0.15))
    ds.m_MinClearance = ds.m_TrackMinWidth = pcbnew.FromMM(0.15)
    pcbnew.WriteDRCReport(b, str(OUT / 'drc_report.txt'), pcbnew.EDA_UNITS_MILLIMETRES, True)
    unrouted = b.GetConnectivity().GetUnconnectedCount(False)
    FAB.mkdir(exist_ok=True)
    os.replace(jlc_gerbers.export(str(PCB), str(FAB), 'vcu'), FAB / 'vcu_gerbers.zip')
    setup_bom()
    print('BOM lines, placements:', jlc_bom.export('vcu', str(PCB), str(FAB)))
    subprocess.run(['kicad-cli', 'sch', 'export', 'pdf', '-o', str(FAB / 'vcu_schematic.pdf'), str(OUT / 'vcu.kicad_sch')], check=True, capture_output=True)
    subprocess.run(['kicad-cli', 'sch', 'export', 'netlist', '-o', '/tmp/vcu.net', str(OUT / 'vcu.kicad_sch')], check=True, capture_output=True)
    # run the shared netlist comparison against this folder's design module
    nl = subprocess.run([sys.executable, '-c', f'import sys, runpy; sys.path[:0] = [{str(Path(__file__).resolve().parent)!r}, '
                         f'{str(design.SHARED)!r}]; sys.argv = ["x", "vcu", "/tmp/vcu.net"]; '
                         f'runpy.run_path({str(design.SHARED / "check_netlist.py")!r})'], capture_output=True, text=True)
    print(nl.stdout, nl.stderr[-500:])
    same = 'mismatched nets: none | extra kicad nets: none' in nl.stdout and 'missing components: none' in nl.stdout
    pinmap()
    drc = re.findall(r'^\[(\w+)\]', (OUT / 'drc_report.txt').read_text(), re.M)
    drc = {k: drc.count(k) for k in sorted(set(drc)) if k != 'lib_footprint_issues'}
    print('unrouted', unrouted, 'netlist', 'OK' if same else 'DIFFERS', 'DRC', drc)
    return unrouted == 0 and same and not set(drc) - {'silk_overlap', 'silk_over_copper', 'starved_thermal'}  # ground pads also join the inner plane


def pinmap():
    xy = make_lib.header_pins()
    with open(design.ROOT / 'VCU_pin_map.csv', 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['where', 'pin', 'net', 'function', 'x_mm', 'y_mm'])
        for p, (net, _, text) in design.STM32.items():
            w.writerow(['STM32G474RBT3', p, net, text, '', ''])
        for p, (x, y) in xy.items():
            net, text = design.HEADER.get(p, ('', 'to the empty header for a future board' if p[0] == 'E' else 'free, wired in the stock plug'
                                          if p in design.WIRED else 'not connected, no wire in the stock plug'))
            w.writerow(['header', p, net, text, x, y])


if __name__ == '__main__':
    steps = [a for a in sys.argv[1:] if not a.startswith('--')] or ['check']
    for s in steps:
        if not {'check': check, 'sch': sch, 'route': route, 'finish': finish}[s]():
            sys.exit(f'{s} failed')
