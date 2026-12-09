"""Placed board + Freerouting session -> finishing router, pours, DRC, JLC gerbers/drill/CPL/BOM.

Run with the system python:  /usr/bin/python3 export_quote.py <variant>
"""
import glob, json, os, sys
import jlc_bom, jlc_gerbers, reroute, silk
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
ses = reroute.latest_ses(outdir)   # route.ses < route2.ses < route3.ses ...
if ses:
    nw, nv = gen_pcb.import_ses(board, ses, None)
    print('imported', os.path.basename(ses), 'tracks', nw, 'vias', nv, 'duplicates removed', gen_pcb.dedupe(board),
          'dangling removed', gen_pcb.drop_dangling(board))
    import maze2
    board, done, failed = maze2.finish(board, keep=gen_pcb.POWER_NETS,
                                       scratch=os.path.join(outdir, 'ripup.kicad_pcb'))
    for f in glob.glob(os.path.join(outdir, 'ripup*')):  # scratch boards and the project files pcbnew writes beside them
        os.remove(f)
    netmap = {n.GetNetname(): n for n in board.GetNetsByNetcode().values()}  # board may have been reloaded
    print('finishing router: routed', sorted(set(done)), 'failed', failed,
          'duplicates removed', gen_pcb.dedupe(board))
    print('power tracks widened', gen_pcb.widen_power(board))
gen_pcb.add_zone(board, netmap, pcbnew.F_Cu, prio=1)
gen_pcb.add_zone(board, netmap, pcbnew.B_Cu, prio=1)
print('bottom silk at', silk.add(board, variant.upper(), 'v' + design.VERSION))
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
ds.m_TrackMinWidth = pcbnew.FromMM(0.15)  # maze2's fine-grid fallback; JLC standard process is 0.127 mm

rpt = os.path.join(outdir, 'drc_report.txt')
pcbnew.WriteDRCReport(board, rpt, pcbnew.EDA_UNITS_MILLIMETRES, True)

# fabrication outputs
fab = os.path.join(outdir, 'fab')
zp = jlc_gerbers.export(pcb, fab, variant)

nlines, nplaced = jlc_bom.export(variant, pcb, fab)

n_unrouted = board.GetConnectivity().GetUnconnectedCount(False)
print(json.dumps({'variant': variant, 'parts': sum(1 for p in d.parts if not p['lib'].startswith('power:')),
                  'bom_lines': nlines, 'placements': nplaced, 'unrouted': n_unrouted, 'zip': zp}))
