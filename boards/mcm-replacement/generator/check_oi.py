"""Prove the integrated OI circuit is the upstream mini mainboard, connection for connection.

For every upstream part (oi_mini.PARTS) the board part carrying note 'OI <ref>' must exist and
each upstream pad's net must map to one board net, with the mapping one-to-one across the whole
circuit, except the parts design.OI_REMOVED replaces with forum fixes. Board nets the OI shares with the rest of the board must be exactly the header
signals listed in design.OI_EXT. Exit status 1 on any mismatch.

Usage: python3 check_oi.py [stm32|esp32 ...]
"""
import sys
import design
import oi_mini


def check(variant):
    d = design.build(variant)
    byref = {p['note'][3:]: p for p in d.parts if p['note'].startswith('OI ')}
    errors, fwd, back = [], {}, {}
    for ref, up in oi_mini.PARTS.items():
        if up['kind'] in design.OI_SKIP or ref in design.OI_REMOVED:
            continue
        bp = byref.get(ref)
        if not bp:
            errors.append(f'{ref}: missing on board')
            continue
        padmap = design.OI_KINDS[up['kind']][2]
        for pad, unet in up['pads'].items():
            bnet = bp['pins'].get(padmap[pad] if padmap else pad)
            if fwd.setdefault(unet, bnet) != bnet:
                errors.append(f'{ref}.{pad}: upstream {unet} -> {bnet}, elsewhere -> {fwd[unet]}')
            if back.setdefault(bnet, unet) != unet:
                errors.append(f'{ref}.{pad}: board {bnet} joins upstream {unet} and {back[bnet]}')
    extra = set(byref) - set(oi_mini.PARTS)
    if extra:
        errors.append(f'board OI parts with no upstream part: {sorted(extra)}')
    # nets shared with the rest of the board must be the declared header signals only
    oi_refs = {p['ref'] for p in byref.values()} | {p['ref'] for p in d.parts if p['note'].startswith('OIU ')}
    shared = {n for n, members in d.nets().items()
              if any(r in oi_refs for r, _ in members) and any(r not in oi_refs for r, _ in members)}
    undeclared = shared - set(design.OI_EXT.values())
    if undeclared:
        errors.append(f'OI nets leaking onto the board: {sorted(undeclared)}')
    print(f'{variant}: {len(byref)} OI parts ({len(design.OI_REMOVED)} replaced by forum fixes), {len(fwd)} upstream nets,'
          f' {len(shared)} shared with the board,',
          'OK' if not errors else f'{len(errors)} ERRORS')
    for e in errors:
        print('  ', e)
    return not errors


if __name__ == '__main__':
    ok = all([check(v) for v in (sys.argv[1:] or ['stm32', 'esp32'])])
    sys.exit(0 if ok else 1)
