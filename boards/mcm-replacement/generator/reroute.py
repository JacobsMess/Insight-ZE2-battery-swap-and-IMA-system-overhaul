"""Extra Freerouting pass from the current routing, for boards the two standard passes leave unfinished.

Usage: FREEROUTING_JAR=... /usr/bin/python3 reroute.py <variant> [max passes, default 40]
Reads the newest route*.ses in the project folder and writes the next one (route3.ses, route4.ses, ...);
export_quote.py always imports the newest.
"""
import json, os, subprocess, sys
import pcbnew
import design, gen_pcb


def latest_ses(outdir):
    """Newest Freerouting session in a project folder: route2.ses beats route.ses, route3.ses beats both."""
    found = [f for f in os.listdir(outdir) if f.startswith('route') and f.endswith('.ses')]
    rank = lambda f: int(f[5:-4] or 1)  # noqa: E731  route.ses -> 1, routeN.ses -> N
    return os.path.join(outdir, max(found, key=rank)) if found else None


def main(variant, passes):
    outdir = str(design.ROOT / variant)
    uuids = json.load(open(os.path.join(outdir, 'uuids.json')))
    board, _, _, _, netmap = gen_pcb.build(variant, uuids, outdir)
    gen_pcb.add_zone(board, netmap, pcbnew.In1_Cu)
    gen_pcb.fanout(board, netmap)
    src = latest_ses(outdir)
    gen_pcb.import_ses(board, src, None)
    gen_pcb.dedupe(board)
    gen_pcb.drop_dangling(board)
    n = int(os.path.basename(src)[5:-4] or 1) + 1
    dsn, ses = os.path.join(outdir, f'route{n}.dsn'), os.path.join(outdir, f'route{n}.ses')
    pcbnew.ExportSpecctraDSN(board, dsn)
    gen_pcb.dsn_classes(dsn, gen_pcb.POWER_NETS)
    r = subprocess.run(['xvfb-run', '-a', 'java', '-jar', gen_pcb.FREEROUTING_JAR, '-de', dsn, '-do', ses,
                        '-mp', str(passes)], capture_output=True, text=True, timeout=7000)
    print('freerouting rc', r.returncode, os.path.basename(src), '->', os.path.basename(ses))
    os.remove(dsn)


if __name__ == '__main__':
    main(sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 40)
