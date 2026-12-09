"""Wide GBR scan: collect every GBR value loaded in the image, then report every mov.w @(disp,GBR) /
mov.w R0,@(disp,GBR) that could resolve to a target under ANY of those GBR values, with the GBR
of the nearest preceding ldc in the same image region (heuristic). Candidates need manual checking.
usage: gbrwide.py image base addr[,addr..]"""
import sys,bisect
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16)
T=[int(x,16) for x in sys.argv[3].split(',')]
def w16(o): return int.from_bytes(d[o:o+2],'big')
loads=[]
for o in range(0,len(d)-2,2):
    w=w16(o)
    if w&0xF0FF==0x401E:
        n=(w>>8)&15
        for b in range(o-2,o-12,-2):
            x=w16(b)
            if x>>12==0xD and (x>>8)&15==n:
                q=((b+4)&~3)+(x&0xff)*4; loads.append((o,int.from_bytes(d[q:q+4],'big'))); break
G=sorted(set(g for _,g in loads if g>>16==0xffff))
pos=[o for o,_ in loads]
for o in range(0,len(d)-2,2):
    w=w16(o); hb=w>>8
    if hb not in (0xC1,0xC5): continue
    a_off=(w&0xff)*2
    for t in T:
        for g in G:
            if g+a_off==t:
                i=bisect.bisect_right(pos,o)-1
                near=loads[i][1] if i>=0 else None
                tag='MATCH' if near==g else ''
                print('%06x %s %08x gbr=%08x nearest_ldc_gbr=%s %s'%(o+base,'W' if hb==0xC1 else 'R',t,g,hex(near) if near else '-',tag))
