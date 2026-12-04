"""JLC BOM + CPL from design.py and a finished .kicad_pcb.

Every assembled line carries an LCSC number (lcsc.py), so JLC's matcher has
nothing to guess. Lines sharing an LCSC number are merged. Hand-fitted parts
(OI mini sockets, MCM headers, 2.54 mm headers, ESP32 buttons), solder jumpers,
DNP parts and mounting holes are left out of both files.

Usage: python3 jlc_bom.py <variant>
"""
import csv, os, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(__file__))
import design  # noqa: E402
from lcsc import LCSC, HAND_FIT_FP  # noqa: E402


def assembled(p):
    return not (p['lib'].startswith(('power:', 'Jumper:')) or p['dnp'] or p['lib'] == 'Mechanical:MountingHole'
                or p['value'].startswith(('MCM conn', 'OI mini J'))
                or p['fp'].split(':')[-1].startswith(HAND_FIT_FP))


def refkey(r):
    return r.rstrip('0123456789'), int(''.join(c for c in r if c.isdigit()) or 0)


def export(variant, pcb, fab):
    d = design.build(variant)
    groups, missing = {}, []
    for p in d.parts:
        if not assembled(p):
            continue
        fp = p['fp'].split(':')[1]
        code = LCSC.get((p['value'], fp))
        if not code:
            missing.append((p['ref'], p['value'], fp))
            continue
        g = groups.setdefault(code, {'value': p['value'], 'fp': fp, 'refs': []})
        g['refs'].append(p['ref'])
    if missing:
        raise SystemExit(f'no LCSC number for {missing}; add them to lcsc.py')

    os.makedirs(fab, exist_ok=True)
    rows = sorted(groups.items(), key=lambda kv: refkey(min(kv[1]['refs'], key=refkey)))
    with open(os.path.join(fab, f'BOM_JLC_{variant}.csv'), 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['Comment', 'Designator', 'Footprint', 'LCSC Part #'])
        for code, g in rows:
            w.writerow([g['value'], ','.join(sorted(g['refs'], key=refkey)), g['fp'], code])

    refs = {r for g in groups.values() for r in g['refs']}
    with tempfile.TemporaryDirectory() as tmp:
        raw = os.path.join(tmp, 'pos.csv')
        subprocess.run(['kicad-cli', 'pcb', 'export', 'pos', '-o', raw, '--format', 'csv', '--units', 'mm',
                        '--side', 'both', pcb], check=True, capture_output=True)
        placed = list(csv.DictReader(open(raw)))
    unplaced = refs - {r['Ref'] for r in placed}
    if unplaced:
        raise SystemExit(f'BOM parts missing from the board: {sorted(unplaced, key=refkey)}')
    with open(os.path.join(fab, f'CPL_JLC_{variant}.csv'), 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['Designator', 'Mid X', 'Mid Y', 'Layer', 'Rotation'])
        for r in sorted(placed, key=lambda r: refkey(r['Ref'])):
            if r['Ref'] in refs:
                w.writerow([r['Ref'], r['PosX'] + 'mm', r['PosY'] + 'mm',
                            'Top' if r['Side'] == 'top' else 'Bottom', r['Rot']])
    return len(groups), len(refs)


if __name__ == '__main__':
    v = sys.argv[1]
    out = design.ROOT / v
    lines, parts = export(v, str(out / f'mcm_replacement_{v}.kicad_pcb'), str(out / 'fab'))
    print(f'{v}: {lines} BOM lines, {parts} placements')
