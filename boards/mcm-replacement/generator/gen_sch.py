"""Generate a KiCad 7 hierarchical schematic from design.build(variant).

Every connected pin gets a global label carrying its net name; unconnected pins
get no-connect flags. Symbols are laid out in a grid per sheet, in the order
they were added (which follows the circuit blocks).
"""
import json, os, shutil, sys, uuid
import design, symlib
from sexp import dump, find, first, Str

SHEETS = [('power', 'Power and wake'), ('drivers', 'Outputs and level shifting'),
          ('can', 'CAN transceivers'), ('mpi', 'MPI interface'),
          ('oi', 'OpenInverter mini mainboard (J. Huebner / openinverter.org, CC BY-SA 4.0)'),
          ('harness', 'MCM harness connectors'), ('mcu', 'Controller')]
G = 2.54


def U():
    return Str(str(uuid.uuid4()))


def eff(hide=False, justify=None):
    e = ['effects', ['font', ['size', '1.27', '1.27']]]
    if justify:
        e.append(['justify', justify])
    if hide:
        e.append('hide')
    return e


def snap(v):
    return round(round(v / G) * G, 2)


def units(sym):
    return sorted({q['unit'] for q in symlib.pins(sym) if q['unit'] > 0}) or [1]


def unit_pins(sym, unit):
    return [q for q in symlib.pins(sym) if q['unit'] in (0, unit)]


def bbox(sym, unit=1):
    xs, ys = [], []
    for p in unit_pins(sym, unit):
        xs.append(p['x']); ys.append(p['y'])
    for u in find(sym, 'symbol'):
        parts = str(u[1]).rsplit('_', 2)
        if len(parts) >= 3 and parts[-2].isdigit() and int(parts[-2]) not in (0, unit):
            continue
        for r in find(u, 'rectangle'):
            for k in ('start', 'end'):
                q = first(r, k)
                xs.append(float(q[1])); ys.append(float(q[2]))
        for pl in find(u, 'polyline'):
            pts = first(pl, 'pts')
            for xy in find(pts, 'xy'):
                xs.append(float(xy[1])); ys.append(float(xy[2]))
    if not xs:
        return (-2.54, -2.54, 2.54, 2.54)
    return (min(xs), min(ys), max(xs), max(ys))


def label_len(name):
    return 1.27 * 0.8 * len(name) + 4


def place_unit(p, sym, unit, x, y, rowh, x0, maxw, proj, root_uuid, sheet_uuid, uuids, items):
    """One symbol unit plus a global label on every connected pin. Returns the new cursor."""
    pins = unit_pins(sym, unit)
    bx0, by0, bx1, by1 = bbox(sym, unit)
    # label room on each side
    lpad = max([label_len(p['pins'].get(q['num']) or '') for q in pins if q['x'] <= bx0 + 0.01] + [5])
    rpad = max([label_len(p['pins'].get(q['num']) or '') for q in pins if q['x'] >= bx1 - 0.01] + [5])
    tpad = max([label_len(p['pins'].get(q['num']) or '') for q in pins if q['y'] >= by1 - 0.01] + [5])
    bpad = max([label_len(p['pins'].get(q['num']) or '') for q in pins if q['y'] <= by0 + 0.01] + [5])
    w = (bx1 - bx0) + lpad + rpad + 10
    h = (by1 - by0) + tpad + bpad + 12
    if x + w > x0 + maxw:
        x, y, rowh = x0, y + rowh, 0
    sx = snap(x + lpad - bx0)
    sy = snap(y + tpad + by1)
    su = uuids.setdefault(p['ref'], str(uuid.uuid4()))
    if unit > 1:
        su = str(uuid.uuid5(uuid.UUID(su), f'unit{unit}'))
    is_power = p['lib'].startswith('power:')
    ref = p['ref'] if not is_power else '#FLG0' + p['ref'][4:]
    node = ['symbol', ['lib_id', Str(p['lib'])], ['at', sx, sy, 0], ['unit', unit],
            ['in_bom', 'no' if is_power else 'yes'], ['on_board', 'no' if is_power else 'yes'],
            ['dnp', 'yes' if p['dnp'] else 'no'], ['uuid', Str(su)],
            ['property', Str('Reference'), Str(ref),
             ['at', sx, snap(sy - (by1 - by0) / 2 - 3.81), 0], eff(hide=is_power)],
            ['property', Str('Value'), Str(p['value']), ['at', sx, snap(sy + (by1 - by0) / 2 + 3.81), 0], eff()],
            ['property', Str('Footprint'), Str(p['fp'] or ''), ['at', sx, sy, 0], eff(hide=True)],
            ['property', Str('Datasheet'), Str('~'), ['at', sx, sy, 0], eff(hide=True)],
            ['property', Str('MPN'), Str(p['mpn']), ['at', sx, sy, 0], eff(hide=True)]]
    for q in pins:
        node.append(['pin', Str(q['num']), ['uuid', U()]])
    node.append(['instances', ['project', Str(proj), ['path', Str(f'/{root_uuid}/{sheet_uuid}'),
                                                       ['reference', Str(ref)], ['unit', unit]]]])
    items.append(node)
    for q in pins:
        px, py = sx + q['x'], sy - q['y']
        net = p['pins'].get(q['num'])
        if net:
            ang = {0: 180, 180: 0, 90: 270, 270: 90}[int(q['ang']) % 360]
            just = 'left' if ang in (0, 90) else 'right'
            items.append(['global_label', Str(net), ['shape', 'passive'], ['at', round(px, 2), round(py, 2), ang],
                          ['fields_autoplaced'], eff(justify=just), ['uuid', U()],
                          ['property', Str('Intersheetrefs'), Str('${INTERSHEET_REFS}'),
                           ['at', round(px, 2), round(py, 2), 0], eff(hide=True)]])
        elif q['type'] != 'no_connect' and not is_power:
            items.append(['no_connect', ['at', round(px, 2), round(py, 2)], ['uuid', U()]])
    return x + w, y, max(rowh, h)


def build_sheet(d, sheet, proj, root_uuid, sheet_uuid, uuids):
    parts = [p for p in d.parts if p['sheet'] == sheet]
    libs = {}
    items = []
    x0, y0 = 25.4, 30.48
    x, y, rowh = x0, y0, 0
    maxw = 520
    for p in parts:
        sym = symlib.get(p['lib'], design.LIBS)
        libs[p['lib']] = sym
        for unit in units(sym):
            x, y, rowh = place_unit(p, sym, unit, x, y, rowh, x0, maxw, proj, root_uuid, sheet_uuid, uuids, items)
    height = y + rowh + 20
    paper = 'A2' if height < 400 else ('A1' if height < 570 else 'A0')
    title = dict(SHEETS)[sheet]
    doc = ['kicad_sch', ['version', '20230121'], ['generator', 'eeschema'], ['uuid', U()], ['paper', Str(paper)],
           ['title_block', ['title', Str(title)], ['company', Str(getattr(design, 'COMPANY', 'ZE2 MCM replacement'))],
            ['comment', 1, Str(f'Variant: {d.variant}. Generated from generator/design.py')]],
           ['lib_symbols'] + list(libs.values())] + items
    return doc


def write_project(variant, outdir):
    d = design.build(variant)
    proj = f'mcm_replacement_{variant}'
    os.makedirs(outdir, exist_ok=True)
    # reuse existing UUIDs so a regenerated schematic stays linked to the routed PCB
    prev_path = os.path.join(outdir, 'uuids.json')
    prev = json.load(open(prev_path)) if os.path.exists(prev_path) else {}
    root_uuid = prev.get('root', str(uuid.uuid4()))
    uuids = dict(prev.get('symbols', {}))
    sheet_uuids = {s: prev.get('sheets', {}).get(s, str(uuid.uuid4())) for s, _ in SHEETS}
    root_items = []
    for i, (s, title) in enumerate(SHEETS):
        doc = build_sheet(d, s, proj, root_uuid, sheet_uuids[s], uuids)
        open(os.path.join(outdir, f'{s}.kicad_sch'), 'w').write(dump(doc) + '\n')
        x, y = 30 + (i % 3) * 90, 40 + (i // 3) * 60
        root_items.append(['sheet', ['at', x, y], ['size', 70, 35], ['fields_autoplaced'],
                           ['stroke', ['width', 0.1524], ['type', 'solid']], ['fill', ['color', 0, 0, 0, 0.0]],
                           ['uuid', Str(sheet_uuids[s])],
                           ['property', Str('Sheetname'), Str(title), ['at', x, y - 0.7, 0], eff(justify='left bottom')],
                           ['property', Str('Sheetfile'), Str(f'{s}.kicad_sch'), ['at', x, y + 35.6, 0], eff(justify='left top')],
                           ['instances', ['project', Str(proj), ['path', Str(f'/{root_uuid}'), ['page', Str(str(i + 2))]]]]])
    root = ['kicad_sch', ['version', '20230121'], ['generator', 'eeschema'], ['uuid', Str(root_uuid)],
            ['paper', Str('A3')],
            ['title_block', ['title', Str(f'{design.NAME}: Honda Insight ZE2 MCM replacement board')], ['rev', Str(design.VERSION)],
             ['company', Str('J. Clifford')], ['comment', 1, Str(f'Variant: {variant}. Controller + integrated OpenInverter mini mainboard with forum rail fixes')],
             ['comment', 2, Str('Harness connectors are placeholders until the OEM headers are measured')],
             ['comment', 3, Str('Sheet oi: OpenInverter mini mainboard by J. Huebner / openinverter.org, CC BY-SA 4.0')]],
            ['lib_symbols']] + root_items + [['sheet_instances', ['path', Str('/'), ['page', Str('1')]]]]
    open(os.path.join(outdir, f'{proj}.kicad_sch'), 'w').write(dump(root) + '\n')
    # project-local libraries
    libdir = os.path.join(outdir, 'lib')
    os.makedirs(libdir, exist_ok=True)
    dst = os.path.join(libdir, 'Espressif.kicad_sym')
    esp = symlib.get('Espressif:ESP32-C6-WROOM-1', [design.ESP_LIB])
    esp[1] = Str('ESP32-C6-WROOM-1')
    open(dst, 'w').write(dump(['kicad_symbol_lib', ['version', '20220914'], ['generator', 'kicad_symbol_editor'], esp]) + '\n')
    src = os.path.join(design.ESP_LIB, 'Espressif.pretty')
    dst_fp = os.path.join(libdir, 'Espressif.pretty')
    if os.path.abspath(src) != os.path.abspath(dst_fp):
        shutil.copytree(src, dst_fp, dirs_exist_ok=True)
    shutil.copyfile(os.path.join(design.OI_LIB, 'OI.kicad_sym'), os.path.join(libdir, 'OI.kicad_sym'))
    open(os.path.join(outdir, 'sym-lib-table'), 'w').write(
        '(sym_lib_table\n  (lib (name "Espressif")(type "KiCad")(uri "${KIPRJMOD}/lib/Espressif.kicad_sym")(options "")(descr ""))\n'
        '  (lib (name "OI")(type "KiCad")(uri "${KIPRJMOD}/lib/OI.kicad_sym")(options "")(descr "OpenInverter mini parts"))\n)\n')
    open(os.path.join(outdir, 'fp-lib-table'), 'w').write(
        '(fp_lib_table\n  (lib (name "Espressif")(type "KiCad")(uri "${KIPRJMOD}/lib/Espressif.pretty")(options "")(descr ""))\n)\n')
    pro = '{"meta": {"filename": "%s.kicad_pro", "version": 1}, "board": {}, "schematic": {}, "sheets": [], "text_variables": {}}\n' % proj
    if not os.path.exists(os.path.join(outdir, f'{proj}.kicad_pro')):
        open(os.path.join(outdir, f'{proj}.kicad_pro'), 'w').write(pro)
    return d, proj, root_uuid, sheet_uuids, uuids


if __name__ == '__main__':
    v = sys.argv[1]
    d, proj, root, sheets, uuids = write_project(v, str(design.ROOT / v))
    # the PCB generator links footprints to these symbol UUIDs
    json.dump({'root': root, 'sheets': sheets, 'symbols': uuids}, open(design.ROOT / v / 'uuids.json', 'w'))
