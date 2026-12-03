"""Placed board + Freerouting session -> finishing router, pours, DRC, JLC gerbers/drill/CPL/BOM.

Run with the system python:  /usr/bin/python3 export_quote.py <variant>
"""
import csv, json, os, subprocess, sys, zipfile
import pcbnew

sys.path.insert(0, os.path.dirname(__file__))
import gen_pcb, design  # noqa: E402

variant = sys.argv[1]
outdir = str(design.ROOT / variant)
uuids = json.load(open(os.path.join(outdir, 'uuids.json')))
board, d, mism, overflow, netmap = gen_pcb.build(variant, uuids, outdir)
assert not mism, mism
assert not overflow, overflow
gen_pcb.add_zone(board, netmap, pcbnew.In1_Cu)
print('GND fanout vias', gen_pcb.fanout(board, netmap))
gen_pcb.write_project_rules(outdir, variant)
ses = os.path.join(outdir, 'route2.ses')
if not os.path.exists(ses):
    ses = os.path.join(outdir, 'route.ses')
if os.path.exists(ses):
    nw, nv = gen_pcb.import_ses(board, ses, None)
    print('imported', os.path.basename(ses), 'tracks', nw, 'vias', nv, 'duplicates removed', gen_pcb.dedupe(board),
          'dangling removed', gen_pcb.drop_dangling(board))
    import maze2
    done, failed = maze2.finish(board)
    print('finishing router: routed', done, 'failed', failed)
    print('power tracks widened', gen_pcb.widen_power(board))
gen_pcb.add_zone(board, netmap, pcbnew.F_Cu, prio=1)
gen_pcb.add_zone(board, netmap, pcbnew.B_Cu, prio=1)
pcb = os.path.join(outdir, f'mcm_replacement_{variant}.kicad_pcb')
board.Save(pcb)
board = pcbnew.LoadBoard(pcb)  # reload so connectivity and project settings are initialised
board.BuildConnectivity()
pcbnew.ZONE_FILLER(board).Fill(board.Zones())
board.Save(pcb)
gen_pcb.write_project_rules(outdir, variant)  # Save rewrites the project file, so apply the rules after it
board = pcbnew.LoadBoard(pcb)
board.BuildConnectivity()
ds = board.GetDesignSettings()
ds.m_NetSettings.m_DefaultNetClass.SetClearance(pcbnew.FromMM(0.15))
ds.m_MinClearance = pcbnew.FromMM(0.15)

rpt = os.path.join(outdir, 'drc_report.txt')
pcbnew.WriteDRCReport(board, rpt, pcbnew.EDA_UNITS_MILLIMETRES, True)

# fabrication outputs
fab = os.path.join(outdir, 'fab')
gdir = os.path.join(fab, 'gerbers')
os.makedirs(gdir, exist_ok=True)
layers = 'F.Cu,In1.Cu,In2.Cu,B.Cu,F.Paste,B.Paste,F.SilkS,B.SilkS,F.Mask,B.Mask,Edge.Cuts'
subprocess.run(['kicad-cli', 'pcb', 'export', 'gerbers', '-o', gdir + '/', '-l', layers,
                '--subtract-soldermask', pcb], check=True, capture_output=True)
subprocess.run(['kicad-cli', 'pcb', 'export', 'drill', '-o', gdir + '/', '--format', 'excellon',
                '--excellon-separate-th', '--generate-map', '--map-format', 'gerberx2', pcb],
               check=True, capture_output=True)
zp = os.path.join(fab, f'mcm_replacement_{variant}_gerbers.zip')
with zipfile.ZipFile(zp, 'w', zipfile.ZIP_DEFLATED) as z:
    for f in sorted(os.listdir(gdir)):
        z.write(os.path.join(gdir, f), f)

# JLC BOM: assembled parts only. Solder jumpers are bare copper; the OI mini sockets and the
# (placeholder) MCM headers are fitted by hand, so they are left out of both BOM and CPL.
def jlc_part(p):
    return not (p['lib'].startswith(('power:', 'Jumper:')) or p['dnp'] or p['lib'] == 'Mechanical:MountingHole'
                or p['value'].startswith(('MCM conn', 'OI mini J')))


groups = {}
for p in d.parts:
    if jlc_part(p):
        groups.setdefault((p['value'], p['fp'], p['mpn']), []).append(p['ref'])
refkey = lambda r: (r.rstrip('0123456789'), int(''.join(c for c in r if c.isdigit()) or 0))
with open(os.path.join(fab, f'BOM_JLC_{variant}.csv'), 'w', newline='') as g:
    w = csv.writer(g)
    w.writerow(['Comment', 'Designator', 'Footprint', 'LCSC Part #', 'Manufacturer Part'])
    for (val, fp, mpn), refs in sorted(groups.items(), key=lambda kv: refkey(sorted(kv[1], key=refkey)[0])):
        w.writerow([val, ','.join(sorted(refs, key=refkey)), fp.split(':')[1], '', mpn])
assembled = {r for refs in groups.values() for r in refs}

raw = os.path.join(fab, 'pos_raw.csv')
subprocess.run(['kicad-cli', 'pcb', 'export', 'pos', '-o', raw, '--format', 'csv', '--units', 'mm',
                '--side', 'both', pcb], check=True, capture_output=True)
with open(raw) as f, open(os.path.join(fab, f'CPL_JLC_{variant}.csv'), 'w', newline='') as g:
    w = csv.writer(g)
    w.writerow(['Designator', 'Mid X', 'Mid Y', 'Layer', 'Rotation'])
    for row in csv.DictReader(f):
        if row['Ref'] in assembled:
            w.writerow([row['Ref'], row['PosX'] + 'mm', row['PosY'] + 'mm',
                        'Top' if row['Side'] == 'top' else 'Bottom', row['Rot']])
os.remove(raw)

n_unrouted = board.GetConnectivity().GetUnconnectedCount(False)
print(json.dumps({'variant': variant, 'parts': sum(1 for p in d.parts if not p['lib'].startswith('power:')),
                  'bom_lines': len(groups), 'unrouted': n_unrouted, 'zip': zp}))
