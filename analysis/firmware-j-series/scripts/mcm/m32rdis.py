#!/usr/bin/env python3
"""Minimal M32R (M32R/E, M32R-FPU integer subset) disassembler, big-endian.
Usage: m32rdis.py FILE START END [--base 0x10000]
Annotates ld24/seth+or3/add3 constants and loads from flash (with value).
"""
import struct, sys

R = ['r%d' % i for i in range(16)]
R[13] = 'fp'; R[14] = 'lr'; R[15] = 'sp'


def sx(v, b):
    m = 1 << (b - 1)
    return ((v & ((1 << b) - 1)) ^ m) - m


OP0 = {0: 'subv', 1: 'subx', 2: 'sub', 3: 'neg', 4: 'cmp', 5: 'cmpu', 8: 'addv', 9: 'addx', 10: 'add',
       11: 'not', 12: 'and', 13: 'xor', 14: 'or'}
LDST2 = {0: 'stb', 2: 'sth', 4: 'st', 6: 'st+', 7: 'st-', 8: 'ldb', 9: 'ldub', 10: 'ldh', 11: 'lduh', 12: 'ld',
         13: 'lock', 14: 'ld+', 5: 'unlock', 1: 'stb+', 3: 'sth+'}
LDST3 = {0: 'stb', 2: 'sth', 4: 'st', 8: 'ldb', 9: 'ldub', 10: 'ldh', 11: 'lduh', 12: 'ld'}


def dis16(h, pc):
    o1, r1, o2, r2 = h >> 12, (h >> 8) & 15, (h >> 4) & 15, h & 15
    info = {}
    if o1 == 0:
        if o2 in OP0:
            info['w'] = r1; info['src'] = r2
            return OP0[o2], '%s, %s' % (R[r1], R[r2]), info
        if o2 == 6: return 'cmpeq', '%s, %s' % (R[r1], R[r2]), info
        if o2 == 7 and r1 == 0: return 'cmpz', R[r2], info
    if o1 == 1:
        if o2 == 0: info['w'] = r1; return 'srl', '%s, %s' % (R[r1], R[r2]), info
        if o2 == 2: info['w'] = r1; return 'sra', '%s, %s' % (R[r1], R[r2]), info
        if o2 == 4: info['w'] = r1; return 'sll', '%s, %s' % (R[r1], R[r2]), info
        if o2 == 6: info['w'] = r1; return 'mul', '%s, %s' % (R[r1], R[r2]), info
        if o2 == 8: info['w'] = r1; info['mv'] = r2; return 'mv', '%s, %s' % (R[r1], R[r2]), info
        if o2 == 9: info['w'] = r1; return 'mvfc', '%s, cr%d' % (R[r1], r2), info
        if o2 == 10: return 'mvtc', '%s, cr%d' % (R[r2], r1), info
        if o2 == 12 and r1 == 0xe: info['calr'] = r2; return 'jl', R[r2], info
        if o2 == 12 and r1 == 0xf:
            info['jmp'] = r2
            if r2 == 14: info['ret'] = 1
            return 'jmp', R[r2], info
        if o2 == 12 and r1 == 0xc: return 'jc', R[r2], info
        if o2 == 12 and r1 == 0xd: return 'jnc', R[r2], info
        if h == 0x10d6: info['ret'] = 1; return 'rte', '', info
        if o2 == 15 and r1 == 0: return 'trap', '#%d' % r2, info
    if o1 == 2:
        m = LDST2.get(o2)
        if m:
            if m.startswith('ld'):
                info['w'] = r1
                if '+' not in m: info['mem'] = (r2, 0); info['m'] = m
                return m.replace('+', ''), '%s, @%s%s' % (R[r1], R[r2], '+' if '+' in m else ''), info
            if m in ('stb', 'sth', 'st'): info['mem'] = (r2, 0); info['m'] = m; info['v'] = r1
            return m.replace('+', '').replace('-', ''), '%s, @%s%s' % (R[r1], '-' if '-' in m else ('+' if '+' in m else ''), R[r2]), info
    if o1 == 3:
        mm = {0: 'mulhi', 1: 'mullo', 2: 'mulwhi', 3: 'mulwlo', 4: 'machi', 5: 'maclo', 6: 'macwhi', 7: 'macwlo'}
        if o2 in mm: return mm[o2], '%s, %s' % (R[r1], R[r2]), info
    if o1 == 4:
        info['w'] = r1; info['addi'] = sx(h & 255, 8)
        return 'addi', '%s, #%d' % (R[r1], sx(h & 255, 8)), info
    if o1 == 5:
        k = (h >> 5) & 7
        imm = h & 31
        info['w'] = r1
        if k == 0: return 'srli', '%s, #%d' % (R[r1], imm), info
        if k == 1: return 'srai', '%s, #%d' % (R[r1], imm), info
        if k == 2: return 'slli', '%s, #%d' % (R[r1], imm), info
        if (h & 0xf0ff) == 0x5070: return 'mvtachi', R[r1], info
        if (h & 0xf0ff) == 0x5071: return 'mvtaclo', R[r1], info
        if (h & 0xf0f0) == 0x50f0: return 'mvfac', R[r1], info
        return 'acc?', '%04x' % h, info
    if o1 == 6:
        info['w'] = r1; info['imm'] = sx(h & 255, 8)
        return 'ldi', '%s, #%d' % (R[r1], sx(h & 255, 8)), info
    if o1 == 7:
        if h == 0x7000: return 'nop', '', info
        if (h >> 8) in (0x7c, 0x7d, 0x7e, 0x7f):
            t = (pc & ~3) + (sx(h & 255, 8) << 2)
            nm = {0x7c: 'bc', 0x7d: 'bnc', 0x7e: 'bl', 0x7f: 'bra'}[h >> 8]
            info['br' if nm != 'bl' else 'call'] = t
            if nm == 'bra': info['jr'] = t
            return nm, '%#x' % t, info
        if h == 0x7401: return 'sc', '', info
        if h == 0x7501: return 'snc', '', info
        if (h & 0xf0ff) == 0x5090: return 'mvfachi', R[r1], info
        if (h >> 8) == 0x70 and (h & 0xff) in (0x00,): return 'nop', '', info
    if (h >> 8) == 0x50 or (h & 0xf0f0) == 0x50f0:
        pass
    # mvfachi etc 0x5?f0
    return '.h', '%04x' % h, info


def dis32(w, pc):
    h = w >> 16
    imm = w & 0xffff
    o1, r1, o2, r2 = h >> 12, (h >> 8) & 15, (h >> 4) & 15, h & 15
    info = {}
    if o1 == 8:
        if o2 == 4: return 'cmpi', '%s, #%d' % (R[r2], sx(imm, 16)), {'cmpi': (r2, sx(imm, 16))}
        if o2 == 5: return 'cmpui', '%s, #%d' % (R[r2], imm), {'cmpi': (r2, imm)}
        if o2 == 8: return 'addv3', '%s, %s, #%d' % (R[r1], R[r2], sx(imm, 16)), {'w': r1}
        if o2 == 10: return 'add3', '%s, %s, #%d' % (R[r1], R[r2], sx(imm, 16)), {'w': r1, 'add3': (r2, sx(imm, 16))}
        if o2 == 12: return 'and3', '%s, %s, #%#x' % (R[r1], R[r2], imm), {'w': r1}
        if o2 == 13: return 'xor3', '%s, %s, #%#x' % (R[r1], R[r2], imm), {'w': r1}
        if o2 == 14: return 'or3', '%s, %s, #%#x' % (R[r1], R[r2], imm), {'w': r1, 'or3': (r2, imm)}
        if o2 == 2: return 'slti', '%s, #%d' % (R[r2], sx(imm, 16)), {}
        if o2 == 3: return 'sltui', '%s, #%d' % (R[r2], imm), {}
    if o1 == 9:
        mm = {0: 'div', 1: 'divu', 2: 'rem', 3: 'remu'}
        if o2 in mm and imm == 0: return mm[o2], '%s, %s' % (R[r1], R[r2]), {'w': r1}
        if o2 == 8: return 'srl3', '%s, %s, #%d' % (R[r1], R[r2], imm), {'w': r1}
        if o2 == 10: return 'sra3', '%s, %s, #%d' % (R[r1], R[r2], imm), {'w': r1}
        if o2 == 12: return 'sll3', '%s, %s, #%d' % (R[r1], R[r2], imm), {'w': r1}
        if o2 == 15 and r2 == 0: return 'ldi', '%s, #%d' % (R[r1], sx(imm, 16)), {'w': r1, 'imm': sx(imm, 16)}
    if o1 == 0xa:
        m = LDST3.get(o2)
        if m:
            d = sx(imm, 16)
            inf = {'mem': (r2, d), 'm': m}
            if m.startswith('ld'):
                inf['w'] = r1
                return m, '%s, @(%d, %s)' % (R[r1], d, R[r2]), inf
            inf['v'] = r1
            return m, '%s, @(%d, %s)' % (R[r1], d, R[r2]), inf
    if o1 == 0xb:
        t = pc + (sx(imm, 16) << 2)
        if r1 == 0 and o2 >= 8:
            nm = {8: 'beqz', 9: 'bnez', 10: 'bltz', 11: 'bgez', 12: 'blez', 13: 'bgtz'}.get(o2, 'b?z')
            return nm, '%s, %#x' % (R[r2], t), {'br': t}
        if o2 == 0: return 'beq', '%s, %s, %#x' % (R[r1], R[r2], t), {'br': t}
        if o2 == 1: return 'bne', '%s, %s, %#x' % (R[r1], R[r2], t), {'br': t}
    if o1 == 0xd and o2 == 0xc and r2 == 0:
        return 'seth', '%s, #%#x' % (R[r1], imm), {'w': r1, 'seth': imm << 16}
    if o1 == 0xe:
        v = w & 0xffffff
        return 'ld24', '%s, #%#x' % (R[(w >> 24) & 15], v), {'w': (w >> 24) & 15, 'ld24': v}
    if o1 == 0xf:
        t = (pc & ~3) + (sx(w & 0xffffff, 24) << 2)
        nm = {0xfc: 'bc', 0xfd: 'bnc', 0xfe: 'bl', 0xff: 'bra'}.get(w >> 24, 'b?')
        inf = {'br': t}
        if nm == 'bl': inf = {'call': t}
        if nm == 'bra': inf['jr'] = t
        return nm, '%#x' % t, inf
    return '.w', '%08x' % w, {}


def disasm(d, start, end, base=0x10000):
    pc = start
    out = []
    while pc < end:
        o = pc - base
        if o + 2 > len(d): break
        h = struct.unpack_from('>H', d, o)[0]
        if pc % 4 == 0 and h & 0x8000:
            w = struct.unpack_from('>I', d, o)[0]
            m, ops, info = dis32(w, pc)
            out.append((pc, 4, m, ops, info))
            pc += 4
        else:
            par = False
            if pc % 4 == 2 and h & 0x8000:
                par = True; h &= 0x7fff
            m, ops, info = dis16(h, pc & ~3 if False else pc)
            if par: m = '||' + m
            out.append((pc, 2, m, ops, info))
            pc += 2
    return out


def annotate(d, ins, base=0x10000):
    reg = {}
    res = []
    for pc, ln, m, ops, info in ins:
        note = ''
        if 'ld24' in info:
            reg[info['w']] = info['ld24']; note = '=%#x' % info['ld24']
        elif 'seth' in info:
            reg[info['w']] = info['seth']; note = '=%#x' % info['seth']
        elif 'or3' in info:
            s, imm = info['or3']
            if s in reg: reg[info['w']] = reg[s] | imm; note = '=%#x' % reg[info['w']]
            else: reg.pop(info['w'], None)
        elif 'add3' in info:
            s, imm = info['add3']
            if s in reg: reg[info['w']] = (reg[s] + imm) & 0xffffffff; note = '=%#x' % reg[info['w']]
            else: reg.pop(info['w'], None)
        elif 'mem' in info:
            r, disp = info['mem']
            if r in reg:
                ea = (reg[r] + disp) & 0xffffffff
                note = '@%#x' % ea
                mm = info['m']
                if base <= ea < base + len(d) and mm.startswith('ld'):
                    o = ea - base
                    f = {'ld': '>i', 'ldh': '>h', 'lduh': '>H', 'ldb': '>b', 'ldub': '>B'}[mm]
                    try:
                        note += ' [%d]' % struct.unpack_from(f, d, o)[0]
                    except struct.error:
                        pass
            if 'w' in info: reg.pop(info['w'], None)
        elif m.lstrip('|') == 'mv' and 'mv' in info:
            if info['mv'] in reg: reg[info['w']] = reg[info['mv']]
            else: reg.pop(info['w'], None)
        elif m.lstrip('|') == 'ldi':
            reg[info['w']] = (info['imm']) & 0xffffffff
        elif m.lstrip('|') == 'addi' and info['w'] in reg:
            reg[info['w']] = (reg[info['w']] + info['addi']) & 0xffffffff
        else:
            if 'w' in info: reg.pop(info['w'], None)
        if 'call' in info or 'calr' in info:
            for k in range(0, 8): reg.pop(k, None)
            reg.pop(14, None)
        if 'ret' in info or 'jr' in info or 'jmp' in info:
            reg = {}
        res.append(note)
    return res


def main():
    a = sys.argv[1:]
    base = 0x10000
    if '--base' in a:
        i = a.index('--base'); base = int(a[i + 1], 0); del a[i:i + 2]
    d = open(a[0], 'rb').read()
    s, e = int(a[1], 0), int(a[2], 0)
    ins = disasm(d, s, e, base)
    notes = annotate(d, ins, base)
    for (pc, ln, m, ops, info), n in zip(ins, notes):
        print('%06x: %-9s %-8s %-28s %s' % (pc, d[pc - base:pc - base + ln].hex(), m, ops, n))


if __name__ == '__main__':
    main()
