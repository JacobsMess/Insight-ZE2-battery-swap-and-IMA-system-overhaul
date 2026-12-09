"""tab.py desc_addr[,..] [img]: dump a 1-D table descriptor used by lookup 0x8CE0:
byte n, byte type (0x66/0x65/0x02/0x01), long xptr, long yptr (s16 words assumed for 0x66)."""
import sys
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); B=0x8000
def w(a): v=int.from_bytes(d[a-B:a-B+2],'big'); return v-65536 if v&0x8000 else v
def l(a): return int.from_bytes(d[a-B:a-B+4],'big')
for s in sys.argv[1].split(','):
    a=int(s,16); n=d[a-B]; t=d[a-B+1]; xp=l(a+4) if t in (0x66,0x65,2,1) else None; yp=l(a+8)
    xs=[w(xp+2*i) for i in range(n)]; ys=[w(yp+2*i) for i in range(n)]
    print('%05x n=%d type=%02x x@%05x y@%05x'%(a,n,t,xp,yp)); print('  x:',xs); print('  y:',ys)
