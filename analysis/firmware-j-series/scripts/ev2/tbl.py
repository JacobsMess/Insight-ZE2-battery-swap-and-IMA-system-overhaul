"""tbl.py desc_hex [img]: dump a 2-D table given its 0x90b4-style descriptor
(b0=n1, b1=type, b2=n2, b3=type, b4=type, ptr axis1 (r5 input), ptr axis2 (r6 input), ptr data). s16 values.
Data layout assumed row-major over axis2 (n2 rows of n1)."""
import sys
img=sys.argv[2] if len(sys.argv)>2 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read();B=0x8000
def s16(a): v=int.from_bytes(d[a-B:a-B+2],'big'); return v-65536 if v&0x8000 else v
def u32(a): return int.from_bytes(d[a-B:a-B+4],'big')
a=int(sys.argv[1],16)
n1,t1,n2,t2,t3=d[a-B],d[a-B+1],d[a-B+2],d[a-B+3],d[a-B+4]
p1,p2,pd=u32(a+8),u32(a+12),u32(a+16)
ax1=[s16(p1+2*i) for i in range(n1)]; ax2=[s16(p2+2*i) for i in range(n2)]
print('desc %05x n1=%d n2=%d types %02x %02x %02x  axis1@%05x axis2@%05x data@%05x'%(a,n1,n2,t1,t2,t3,p1,p2,pd))
print('axis1 (r5):',ax1); print('axis2 (r6):',ax2)
for j in range(n2):
    print('%6d |'%ax2[j],' '.join('%6d'%s16(pd+2*(j*n1+i)) for i in range(n1)))
