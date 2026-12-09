"""tbl1.py desc_hex [img]: dump a 1-D table with a 0x8ce0-style descriptor (b0=n, b1=type, ptr axis @+4, ptr data @+8)."""
import sys
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read();B=0x8000
def s16(a): v=int.from_bytes(d[a-B:a-B+2],'big'); return v-65536 if v&0x8000 else v
def u32(a): return int.from_bytes(d[a-B:a-B+4],'big')
for x in sys.argv[1].split(','):
    a=int(x,16); n=d[a-B]; pa,pd=u32(a+4),u32(a+8)
    print('desc %05x n=%d type %02x axis@%05x data@%05x'%(a,n,d[a-B+1],pa,pd))
    print('  x:',[s16(pa+2*i) for i in range(n)]); print('  y:',[s16(pd+2*i) for i in range(n)])
