"""gbrsite.py word[,word..] [img] : for each occurrence of the given instruction words, walk back to the
nearest 'ldc Rn,gbr' / function prologue and report the GBR value in force (or 'inherited')."""
import sys
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000
W=[int(x,16) for x in sys.argv[1].split(',')]
def w16(o): return int.from_bytes(d[o:o+2],'big')
for o in range(0x8000,len(d)-1,2):
    if w16(o) not in W: continue
    g='inherited?'; p=o-2
    while p>o-0x1200:
        x=w16(p)
        if x&0xF0FF==0x401E:
            n=(x>>8)&15
            for b in range(p-2,p-12,-2):
                y=w16(b)
                if y>>12==0xD and (y>>8)&15==n:
                    q=((b+4)&~3)+(y&0xff)*4; g='%08x@%06x'%(int.from_bytes(d[q:q+4],'big'),p+B); break
            break
        if x==0x4F17 or x==0x4F13: g='after-restore/prologue@%06x'%(p+B); break
        p-=2
    print('%06x %04x %s'%(o+B,w16(o),g))
