"""Compare KiCad's exported netlist with the design's intended nets."""
import sys
from sexp import parse, find, first
import design

def kicad_nets(path):
    t = parse(open(path).read())
    nets = {}
    for n in find(first(t, 'nets'), 'net'):
        name = str(first(n, 'name')[1]).lstrip('/')
        nodes = {(str(first(x, 'ref')[1]), str(first(x, 'pin')[1])) for x in find(n, 'node')}
        nets[name] = nodes
    comps = {str(first(c, 'ref')[1]) for c in find(first(t, 'components'), 'comp')}
    return nets, comps

v, path = sys.argv[1], sys.argv[2]
d = design.build(v)
want = {k: set(map(tuple, m)) for k, m in d.nets().items()}
got, comps = kicad_nets(path)
got = {k: s for k, s in got.items() if not k.startswith('unconnected-') and not k.startswith('Net-(')}
real_parts = {p['ref'] for p in d.parts if not p['lib'].startswith('power:')}
errs = []
for k, s in want.items():
    s2 = {x for x in s if not x[0].startswith('#FLG')}
    g = {x for x in got.get(k, set()) if not x[0].startswith('#FLG')}
    if s2 != g:
        errs.append((k, sorted(s2 - g), sorted(g - s2)))
extra = set(got) - set(want)
print(f'{v}: intended nets {len(want)}, kicad nets {len(got)}, components {len(comps)} (design {len(real_parts)})')
print('mismatched nets:', errs[:10] if errs else 'none', '| extra kicad nets:', sorted(extra)[:10] or 'none')
print('missing components:', sorted(real_parts - comps) or 'none')
