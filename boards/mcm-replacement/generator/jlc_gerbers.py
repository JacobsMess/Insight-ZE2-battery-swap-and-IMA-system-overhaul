"""JLC-format gerber + drill zip from a finished .kicad_pcb.

Follows JLCPCB's KiCad guide: Protel extensions, no X2/netlist attributes,
no aperture macros, Excellon mm with separate PTH/NPTH, and no drill maps or
job file (their parser mistakes those for extra layers).

Usage: python3 jlc_gerbers.py <board.kicad_pcb> <fab_dir> <variant>
"""
import os, shutil, subprocess, sys, tempfile, zipfile

LAYERS = 'F.Cu,In1.Cu,In2.Cu,B.Cu,F.Paste,B.Paste,F.SilkS,B.SilkS,F.Mask,B.Mask,Edge.Cuts'
EXPECTED = ('.gtl', '.g2', '.g3', '.gbl', '.gtp', '.gbp', '.gto', '.gbo', '.gts', '.gbs', '.gm1',
            '-PTH.drl', '-NPTH.drl')


def export(pcb, fab, variant):
    tmp = tempfile.mkdtemp(prefix='jlc_')
    try:
        subprocess.run(['kicad-cli', 'pcb', 'export', 'gerbers', '-o', tmp + '/', '-l', LAYERS,
                        '--no-x2', '--no-netlist', '--disable-aperture-macros',
                        '--subtract-soldermask', pcb], check=True, capture_output=True)
        subprocess.run(['kicad-cli', 'pcb', 'export', 'drill', '-o', tmp + '/', '--format', 'excellon',
                        '--excellon-units', 'mm', '--excellon-zeros-format', 'decimal',
                        '--excellon-oval-format', 'route', '--excellon-separate-th', pcb],
                       check=True, capture_output=True)
        files = sorted(f for f in os.listdir(tmp) if f.endswith(EXPECTED))
        missing = [e for e in EXPECTED if not any(f.endswith(e) for f in files)]
        if missing:
            raise SystemExit(f'gerber export missing {missing}')
        os.makedirs(fab, exist_ok=True)
        zp = os.path.join(fab, f'mcm_replacement_{variant}_gerbers.zip')
        with zipfile.ZipFile(zp, 'w', zipfile.ZIP_DEFLATED) as z:
            for f in files:
                z.write(os.path.join(tmp, f), f)
        return zp
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    print(export(*sys.argv[1:4]))
