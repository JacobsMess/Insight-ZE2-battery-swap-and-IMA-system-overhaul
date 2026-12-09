#!/usr/bin/env python3
"""Minimal V850E/V850E1 disassembler (little-endian) for Honda 1K001 DMCM images.

Usage: v850dis.py FILE START END [--base 0x10000] [--gp VAL]
Covers the common integer subset (formats I-XIII used by NEC CA850/GHS output).
Annotates movhi/movea/addi/ori constant pairs and gp-relative accesses.
"""
import struct, sys

CC = ['v', 'c/l', 'z', 'nh', 's/n', 't', 'lt', 'le', 'nv', 'nc/nl', 'nz', 'h', 'ns/p', 'sa', 'ge', 'gt']
BC = ['bv', 'bl', 'be', 'bnh', 'bn', 'br', 'blt', 'ble', 'bnv', 'bnl', 'bne', 'bh', 'bp', 'bsa', 'bge', 'bgt']
RN = ['r0', 'r1', 'r2', 'sp', 'gp', 'tp'] + ['r%d' % i for i in range(6, 30)] + ['ep', 'lp']
FMT1 = {0: 'mov', 1: 'not', 2: 'divh', 4: 'satsubr', 5: 'satsub', 6: 'satadd', 7: 'mulh',
        8: 'or', 9: 'xor', 10: 'and', 11: 'tst', 12: 'subr', 13: 'sub', 14: 'add', 15: 'cmp'}
FMT2 = {16: 'mov', 17: 'satadd', 18: 'add', 19: 'cmp', 20: 'shr', 21: 'sar', 22: 'shl', 23: 'mulh'}
FMT6 = {48: 'addi', 49: 'movea', 50: 'movhi', 51: 'satsubi', 52: 'ori', 53: 'xori', 54: 'andi', 55: 'mulhi'}


def sx(v, bits):
    m = 1 << (bits - 1)
    return (v & ((1 << bits) - 1) ^ m) - m


def dis1(d, off, pc):
    """returns (length, mnemonic, ops, info) info: dict with keys for analysis"""
    if off + 2 > len(d):
        return 2, '.end', '', {}
    h = struct.unpack_from('<H', d, off)[0]
    r1 = h & 31
    r2 = (h >> 11) & 31
    op = (h >> 5) & 63
    h2 = struct.unpack_from('<H', d, off + 2)[0] if off + 4 <= len(d) else 0
    info = {}
    # Format III branch
    if (h >> 7) & 15 == 0b1011:
        disp = sx(((h >> 11) << 4) | (((h >> 4) & 7) << 1), 9)
        t = pc + disp
        info['br'] = t
        info['cond'] = h & 15
        return 2, BC[h & 15], '%#x' % t, info
    # Format IV short loads/stores (ep-based)
    k = (h >> 7) & 15
    if k == 0b0110:
        return 2, 'sld.b', '%d[ep], %s' % (h & 127, RN[r2]), {'ep': h & 127, 'w': r2}
    if k == 0b0111:
        return 2, 'sst.b', '%s, %d[ep]' % (RN[r2], h & 127), {'ep': h & 127}
    if k == 0b1000:
        return 2, 'sld.h', '%d[ep], %s' % ((h & 127) << 1, RN[r2]), {'ep': (h & 127) << 1, 'w': r2}
    if k == 0b1001:
        return 2, 'sst.h', '%s, %d[ep]' % (RN[r2], (h & 127) << 1), {'ep': (h & 127) << 1}
    if k == 0b1010:
        if h & 1:
            return 2, 'sst.w', '%s, %d[ep]' % (RN[r2], (h & 126) << 1), {'ep': (h & 126) << 1}
        return 2, 'sld.w', '%d[ep], %s' % ((h & 126) << 1, RN[r2]), {'ep': (h & 126) << 1, 'w': r2}
    if op < 16:
        if op == 0 and r2 == 0 and r1 == 0:
            return 2, 'nop', '', {}
        if op == 2 and r2 == 0:
            return 2, 'switch', RN[r1], {'switch': r1}
        if op == 3 and r2 == 0:
            return 2, 'jmp', '[%s]' % RN[r1], {'jmp': r1}
        if op == 3:
            # sld.bu/sld.hu  rrrrr000011 0dddd / 1dddd
            if (h >> 4) & 1:
                return 2, 'sld.hu', '%d[ep], %s' % ((h & 15) << 1, RN[r2]), {'ep': (h & 15) << 1, 'w': r2}
            return 2, 'sld.bu', '%d[ep], %s' % (h & 15, RN[r2]), {'ep': h & 15, 'w': r2}
        if r2 == 0 and op in (4, 5, 6, 7):
            return 2, ['zxb', 'sxb', 'zxh', 'sxh'][op - 4], RN[r1], {'w': r1}
        if op == 2 and r2 == 0:
            return 2, 'fetrap', '', {}
        info = {'w': r2, 'src': r1}
        return 2, FMT1.get(op, 'op%d' % op), '%s, %s' % (RN[r1], RN[r2]), info
    if op < 24:
        imm = sx(r1, 5)
        if op in (16, 17) and r2 == 0:
            # callt imm6
            return 2, 'callt', '%d' % (h & 63), {}
        if op in (20, 21, 22):
            imm = r1
        return 2, FMT2[op], '%d, %s' % (imm, RN[r2]), {'w': r2, 'imm5': imm}
    # 32-bit formats
    if op in FMT6:
        imm = sx(h2, 16)
        m = FMT6[op]
        if op in (52, 53, 54, 50):
            imm = h2
        return 4, m, '%#x, %s, %s' % (imm & 0xffff if op in (50, 52, 53, 54) else imm, RN[r1], RN[r2]), \
            {'op6': m, 'imm': imm, 'src': r1, 'w': r2}
    if op == 56:
        return 4, 'ld.b', '%d[%s], %s' % (sx(h2, 16), RN[r1], RN[r2]), {'mem': (r1, sx(h2, 16)), 'sz': 1, 'w': r2, 'ld': 1}
    if op == 57:
        if h2 & 1:
            return 4, 'ld.w', '%d[%s], %s' % (sx(h2 & ~1, 16), RN[r1], RN[r2]), {'mem': (r1, sx(h2 & ~1, 16)), 'sz': 4, 'w': r2, 'ld': 1}
        return 4, 'ld.h', '%d[%s], %s' % (sx(h2, 16), RN[r1], RN[r2]), {'mem': (r1, sx(h2, 16)), 'sz': 2, 'w': r2, 'ld': 1}
    if op == 58:
        return 4, 'st.b', '%s, %d[%s]' % (RN[r2], sx(h2, 16), RN[r1]), {'mem': (r1, sx(h2, 16)), 'sz': 1, 'st': 1, 'v': r2}
    if op == 59:
        if h2 & 1:
            return 4, 'st.w', '%s, %d[%s]' % (RN[r2], sx(h2 & ~1, 16), RN[r1]), {'mem': (r1, sx(h2 & ~1, 16)), 'sz': 4, 'st': 1, 'v': r2}
        return 4, 'st.h', '%s, %d[%s]' % (RN[r2], sx(h2, 16), RN[r1]), {'mem': (r1, sx(h2, 16)), 'sz': 2, 'st': 1, 'v': r2}
    if op in (60, 61):
        # jarl / jr (bit16 == 0) or ld.bu (bit16 == 1)
        if h2 & 1 == 0:
            disp = sx(((h & 63) << 16) | h2, 22)
            t = pc + disp
            if r2 == 0:
                return 4, 'jr', '%#x' % t, {'jr': t}
            return 4, 'jarl', '%#x, %s' % (t, RN[r2]), {'call': t, 'lr': r2}
        disp = sx((h2 & ~1) | ((h >> 5) & 1), 16)
        return 4, 'ld.bu', '%d[%s], %s' % (disp, RN[r1], RN[r2]), {'mem': (r1, disp), 'sz': 1, 'w': r2, 'ld': 1}
    if op == 62:
        sub = (h >> 14) & 3
        bit = (h >> 11) & 7
        disp = sx(h2, 16)
        return 4, ['set1', 'not1', 'clr1', 'tst1'][sub], '%d, %d[%s]' % (bit, disp, RN[r1]), {'mem': (r1, disp), 'sz': 1, 'bit': bit, 'bitop': sub}
    if op == 63:
        if h2 & 1 and r2 != 0:
            disp = sx(h2 & ~1, 16)
            return 4, 'ld.hu', '%d[%s], %s' % (disp, RN[r1], RN[r2]), {'mem': (r1, disp), 'sz': 2, 'w': r2, 'ld': 1}
        r3 = h2 >> 11
        sub = (h2 >> 5) & 63
        lo = h2 & 31
        if r2 == 0 and h2 & 1 and (h & 0xffe0) == 0x07e0 and False:
            pass
        # prepare / dispose (reg2 field = 0 with op 11110/11001 in V850E) handled before? those use op 60/57
        if sub == 0 and lo == 0:
            return 4, 'setf', '%s, %s' % (CC[h & 15], RN[r2]), {'w': r2}
        if sub == 1:
            return 4, 'ldsr', '%s, sr%d' % (RN[r1], r2), {}
        if sub == 2:
            return 4, 'stsr', 'sr%d, %s' % (r1, RN[r2]), {'w': r2}
        if sub == 4:
            return 4, ['shr', 'sar', 'shl', '?'][0] if False else 'shr', '%s, %s' % (RN[r1], RN[r2]), {'w': r2}
        if sub == 5:
            return 4, 'sar', '%s, %s' % (RN[r1], RN[r2]), {'w': r2}
        if sub == 6:
            return 4, 'shl', '%s, %s' % (RN[r1], RN[r2]), {'w': r2}
        if sub == 7:
            return 4, ['set1', 'not1', 'clr1', 'tst1'][(h2 >> 1) & 3], '%s, [%s]' % (RN[r2], RN[r1]), {}
        if sub == 8:
            return 4, 'trap', '%d' % r1, {}
        if sub == 9:
            return 4, 'halt', '', {}
        if sub == 10:
            return 4, 'reti', '', {'ret': 1}
        if sub == 11:
            return 4, 'ei' if h & 0x8000 else 'di', '', {}
        if sub == 16:
            return 4, 'sasf', '%s, %s' % (CC[h & 15], RN[r2]), {'w': r2}
        if sub == 17:
            if lo & 2:
                return 4, 'mulu', '%s, %s, %s' % (RN[r1], RN[r2], RN[r3]), {'w': r2, 'w3': r3}
            return 4, 'mul', '%s, %s, %s' % (RN[r1], RN[r2], RN[r3]), {'w': r2, 'w3': r3}
        if sub in (18, 19):
            imm = sx(r1 | (((h2 >> 2) & 15) << 5), 9)
            return 4, 'mulu' if lo & 2 else 'mul', '%d, %s, %s' % (imm, RN[r2], RN[r3]), {'w': r2, 'w3': r3}
        if sub == 20:
            return 4, 'divhu' if lo & 2 else 'divh', '%s, %s, %s' % (RN[r1], RN[r2], RN[r3]), {'w': r2, 'w3': r3}
        if sub == 22:
            return 4, 'divu' if lo & 2 else 'div', '%s, %s, %s' % (RN[r1], RN[r2], RN[r3]), {'w': r2, 'w3': r3}
        if sub == 24:
            return 4, 'cmov', '%s, %d, %s, %s' % (CC[(h2 >> 1) & 15], sx(r1, 5), RN[r2], RN[r3]), {'w3': r3}
        if sub == 25:
            return 4, 'cmov', '%s, %s, %s, %s' % (CC[(h2 >> 1) & 15], RN[r1], RN[r2], RN[r3]), {'w3': r3}
        if sub == 26:
            return 4, ['bsw', 'bsh', 'hsw', '?'][(h2 >> 1) & 3], '%s, %s' % (RN[r2], RN[r3]), {'w3': r3}
        return 4, '.ext', '%04x %04x' % (h, h2), {}
    return 2, '.word', '%04x' % h, {}


def dis_prepare(d, off, pc):
    """V850E prepare / dispose / callt-ish 32-bit ops with reg2 == 0."""
    h = struct.unpack_from('<H', d, off)[0]
    if off + 4 > len(d):
        return None
    h2 = struct.unpack_from('<H', d, off + 2)[0]
    # prepare list12, imm5 : 0000 0111 10ii iiiL  LLLL LLLL LLLL 0001 (subop 00001) etc
    if (h & 0xffc0) == 0x0780 and (h2 & 7) == 1:
        imm5 = (h >> 1) & 31
        return 4, 'prepare', 'list=%03x, %d' % (((h & 1) << 11) | (h2 >> 5), imm5 * 4), {'prepare': 1}
    if (h & 0xffc0) == 0x0780 and (h2 & 7) in (3, 5, 7, 0xb, 0x13, 0x1b):
        imm5 = (h >> 1) & 31
        ff = (h2 >> 3) & 3
        ln = {0: 4, 1: 6, 2: 6, 3: 8}[ff]
        return ln, 'prepare', 'list=%03x, %d, ff=%d' % (((h & 1) << 11) | (h2 >> 5), imm5 * 4, ff), {'prepare': 1}
    # dispose imm5, list12 [,reg1] : 0000 0110 01ii iiiL LLLL LLLL LLLR RRRR
    if (h & 0xffc0) == 0x0640:
        imm5 = (h >> 1) & 31
        rr = h2 & 31
        info = {'dispose': 1}
        if rr:
            info['ret'] = 1
        return 4, 'dispose', '%d, list=%03x%s' % (imm5 * 4, ((h & 1) << 11) | (h2 >> 5), (', [%s]' % RN[rr]) if rr else ''), info
    # mov imm32, reg1 : 00000110001RRRRR + 32
    if (h & 0xffe0) == 0x0620:
        if off + 6 > len(d):
            return None
        imm = struct.unpack_from('<I', d, off + 2)[0]
        return 6, 'mov', '%#x, %s' % (imm, RN[h & 31]), {'mov32': imm, 'w': h & 31}
    return None


def disasm(d, start, end, base=0x10000):
    out = []
    pc = start
    while pc < end:
        off = pc - base
        r = dis_prepare(d, off, pc)
        if r is None:
            r = dis1(d, off, pc)
        ln, m, ops, info = r
        out.append((pc, ln, m, ops, info))
        pc += ln
    return out


class Tracker:
    """Very small constant propagation for annotations."""

    def __init__(self, gp=None):
        self.gp = gp
        self.reg = {}

    def step(self, ins):
        pc, ln, m, ops, info = ins
        note = ''
        r = self.reg
        if 'mov32' in info:
            r[info['w']] = info['mov32']
            note = '=%#x' % info['mov32']
        elif info.get('op6') == 'movhi':
            base = 0 if info['src'] == 0 else r.get(info['src'])
            if base is not None:
                r[info['w']] = (base + (info['imm'] << 16)) & 0xffffffff
                note = '=%#x' % r[info['w']]
            else:
                r.pop(info['w'], None)
        elif info.get('op6') in ('movea', 'addi'):
            base = 0 if info['src'] == 0 else r.get(info['src'])
            if info['src'] == 4 and self.gp is not None:
                base = self.gp
            if base is not None:
                r[info['w']] = (base + info['imm']) & 0xffffffff
                note = '=%#x' % r[info['w']]
            else:
                r.pop(info['w'], None)
        elif info.get('op6') == 'ori':
            base = 0 if info['src'] == 0 else r.get(info['src'])
            if base is not None:
                r[info['w']] = base | info['imm']
                note = '=%#x' % r[info['w']]
            else:
                r.pop(info['w'], None)
        elif m == 'mov' and 'imm5' in info:
            r[info['w']] = info['imm5'] & 0xffffffff
        elif 'mem' in info:
            rb, disp = info['mem']
            base = 0 if rb == 0 else (self.gp if rb == 4 and self.gp is not None else r.get(rb))
            if base is not None:
                ea = (base + disp) & 0xffffffff
                if rb == 0:
                    ea = disp & 0xffffffff
                note = '@%#x' % ea
                info['ea'] = ea
            if 'w' in info:
                r.pop(info['w'], None)
        else:
            if 'w' in info:
                r.pop(info['w'], None)
            if 'w3' in info:
                r.pop(info['w3'], None)
        if 'call' in info or 'br' in info or 'jr' in info or 'ret' in info or m in ('jmp',):
            if 'call' in info:
                # caller-saved clobbered
                for k in list(r):
                    if k in (1, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 31):
                        r.pop(k, None)
        if 'jr' in info or 'ret' in info or m == 'jmp':
            self.reg = {}
        return note


def main():
    a = sys.argv[1:]
    base = 0x10000
    gp = None
    if '--base' in a:
        i = a.index('--base'); base = int(a[i + 1], 0); del a[i:i + 2]
    if '--gp' in a:
        i = a.index('--gp'); gp = int(a[i + 1], 0); del a[i:i + 2]
    d = open(a[0], 'rb').read()
    s, e = int(a[1], 0), int(a[2], 0)
    t = Tracker(gp)
    for ins in disasm(d, s, e, base):
        pc, ln, m, ops, info = ins
        note = t.step(ins)
        raw = d[pc - base:pc - base + ln].hex()
        print('%06x: %-12s %-8s %-28s %s' % (pc, raw, m, ops, note))


if __name__ == '__main__':
    main()
