#!/usr/bin/env python3
"""v850cmp.py FILE [--gpvars 5352,4920] [--cal]
Linear-sweep the V850 image; track the origin of register values (gp-relative variable,
calibration constant address, stack slot) through mov / stack spills, and report every
'cmp' whose operands come from (gp var) vs (calibration constant).
Output: pc  gpvar  caladdr  calvalue  branch-following
"""
import sys, struct
sys.path.insert(0, __import__('os').path.dirname(__file__))
from v850dis import disasm, RN

def main():
    a = sys.argv[1:]
    f = a[0]
    want = None
    if '--gpvars' in a:
        want = set(int(x) for x in a[a.index('--gpvars') + 1].split(','))
    d = open(f, 'rb').read()
    B = 0x10000
    ins = disasm(d, 0x40000 if '--from' not in a else int(a[a.index('--from') + 1], 0), B + len(d), B)
    org = {}   # reg -> origin string
    slot = {}
    const = {}
    out = []
    for k, (pc, ln, m, ops, info) in enumerate(ins):
        if m in ('prepare',) or 'ret' in info or m == 'jmp' or 'jr' in info:
            org.clear(); slot.clear(); const.clear()
            continue
        if info.get('op6') == 'movhi' and info['src'] == 0:
            const[info['w']] = info['imm'] << 16; org.pop(info['w'], None); continue
        if info.get('op6') in ('movea', 'addi') and info['src'] == 0:
            const[info['w']] = info['imm']; org[info['w']] = 'imm:%d' % info['imm']; continue
        if 'mov32' in info:
            const[info['w']] = info['mov32']; org[info['w']] = 'imm:%d' % info['mov32']; continue
        if m == 'mov' and 'imm5' in info:
            org[info['w']] = 'imm:%d' % info['imm5']; const.pop(info['w'], None); continue
        if 'mem' in info:
            rb, disp = info['mem']
            if info.get('ld'):
                w = info['w']
                if rb == 4:
                    org[w] = 'gp+%d/%s' % (disp, m)
                elif rb == 3:
                    org[w] = slot.get(disp, None)
                    if org[w] is None: org.pop(w)
                elif rb in const:
                    ea = (const[rb] + disp) & 0xffffffff
                    sz = info['sz']
                    if B <= ea < B + len(d):
                        o = ea - B
                        if m == 'ld.w': v = struct.unpack_from('<i', d, o)[0]
                        elif m == 'ld.h': v = struct.unpack_from('<h', d, o)[0]
                        elif m == 'ld.hu': v = struct.unpack_from('<H', d, o)[0]
                        elif m == 'ld.b': v = struct.unpack_from('<b', d, o)[0]
                        else: v = d[o]
                        org[w] = 'cal:%#x=%d' % (ea, v)
                    else:
                        org[w] = 'io:%#x' % ea
                else:
                    org.pop(w, None)
                const.pop(w, None)
            elif info.get('st') and rb == 3:
                v = info['v']
                if v in org: slot[disp] = org[v]
                else: slot.pop(disp, None)
            continue
        if m == 'mov' and 'src' in info:
            if info['src'] in org: org[info['w']] = org[info['src']]
            else: org.pop(info['w'], None)
            continue
        if m == 'cmp' and 'src' in info:
            o1, o2 = org.get(info['src']), org.get(info['w'])
            if o1 and o2 and (('gp' in o1 and ('cal' in o2 or 'imm' in o2)) or ('gp' in o2 and ('cal' in o1 or 'imm' in o1))):
                nxt = ins[k + 1]
                gpv = o1 if 'gp' in o1 else o2
                if want and int(gpv.split('+')[1].split('/')[0]) not in want:
                    continue
                # cmp reg1, reg2 computes reg2 - reg1
                print('%06x cmp %s(reg2) - %s(reg1) ; %s %s' % (pc, o2, o1, nxt[2], nxt[3]))
            continue
        if 'w' in info:
            org.pop(info['w'], None); const.pop(info['w'], None)
        if 'w3' in info:
            org.pop(info['w3'], None)
        if 'call' in info:
            for r in (1, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19):
                org.pop(r, None); const.pop(r, None)

main()
