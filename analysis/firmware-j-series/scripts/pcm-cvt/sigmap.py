"""Map code addresses from a reference SH-2 image to another build by masked signature search.
Masks PC-relative literal displacements and branch offsets.
usage: sigmap.py ref.bin refbase tgt.bin tgtbase addr[,addr..] [len=40]"""
import sys,re
r=open(sys.argv[1],'rb').read(); rb=int(sys.argv[2],16)
t=open(sys.argv[3],'rb').read(); tb=int(sys.argv[4],16)
L=int(sys.argv[6]) if len(sys.argv)>6 else 40
def pat(o,n):
    out=b''
    for i in range(o,o+n,2):
        w=int.from_bytes(r[i:i+2],'big'); hi=w>>12
        if hi in (0xD,9,0xA,0xB) or (w>>8) in (0x89,0x8B,0x8D,0x8F,0xC7):
            out+=re.escape(bytes([w>>8]))+b'.' if hi not in (0xA,0xB) else re.escape(bytes([w>>8 & 0xF0]))[:0]+b'[\\xa0-\\xbf].'
        elif hi in (0xC,) : out+=re.escape(bytes([w>>8]))+b'.'   # gbr disp may shift
        else: out+=re.escape(r[i:i+2])
    return out
for a in [int(x,16) for x in sys.argv[5].split(',')]:
    o=a-rb; found=None
    for n in (L,L*2,L*3):
        hits=[m.start() for m in re.finditer(pat(o,n),t,re.S) if m.start()%2==0]
        if len(hits)==1: found=hits[0]+tb; break
        if not hits: break
    print('%06x -> %s  (%d hits @len %d)'%(a, hex(found) if found else '?', len(hits), n))
