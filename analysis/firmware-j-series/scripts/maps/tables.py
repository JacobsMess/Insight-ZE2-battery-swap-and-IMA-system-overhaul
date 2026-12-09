"""tables.py: decode PCM table descriptors (lookup 0x8CE0 = 1-D, 0x90B4 = 2-D).
1-D desc: b0 n, b1 type, l@4 xptr, l@8 yptr.
2-D desc: b0 n1 (axis for r5), b1 type1, b2 n2 (axis for r6), b3 type2, b4 data type,
          l@8 x1ptr, l@12 x2ptr, l@16 data (row-major: data[i2*n1+i1]).
types: 0x66 s16, 0x02 u16, 0x65 s8, 0x01 u8, 0x67/0x03 (treated as s32/u32? not seen)
usage as module: from tables import *  ; or tables.py addr[,..] [img]"""
import sys
IMG='/tmp/fw/bin/37805-RBJ-3090-M1.bin'
B=0x8000
D=open(IMG,'rb').read()
def setimg(p):
    global D; D=open(p,'rb').read()
def u8(a): return D[a-B]
def u16(a): return int.from_bytes(D[a-B:a-B+2],'big')
def s16(a): v=u16(a); return v-65536 if v&0x8000 else v
def u32(a): return int.from_bytes(D[a-B:a-B+4],'big')
def rd(t,a,i):
    if t==0x66: return s16(a+2*i)
    if t==0x02: return u16(a+2*i)
    if t==0x65: v=u8(a+i); return v-256 if v&0x80 else v
    if t==0x01: return u8(a+i)
    raise ValueError('type %x'%t)
def t1(a):
    n=u8(a); t=u8(a+1); xp=u32(a+4); yp=u32(a+8)
    return dict(kind=1,n=n,t=t,xp=xp,yp=yp,x=[rd(t,xp,i) for i in range(n)],y=[rd(t,yp,i) for i in range(n)])
def t2(a):
    n1=u8(a); ty1=u8(a+1); n2=u8(a+2); ty2=u8(a+3); td=u8(a+4)
    x1=u32(a+8); x2=u32(a+12); dp=u32(a+16)
    X1=[rd(ty1,x1,i) for i in range(n1)]; X2=[rd(ty2,x2,i) for i in range(n2)]
    Z=[[rd(td,dp,j*n1+i) for i in range(n1)] for j in range(n2)]
    return dict(kind=2,n1=n1,n2=n2,ty1=ty1,ty2=ty2,td=td,x1p=x1,x2p=x2,dp=dp,x1=X1,x2=X2,z=Z)
def show(a,kind=None):
    if kind is None: kind=2 if u8(a+1) in (1,2,0x65,0x66) and u8(a+3) in (1,2,0x65,0x66) and u32(a+8)>>20==0 and u32(a+16)>>20==0 and u32(a+4)>>20!=0 else 1
    try:
        if kind==1:
            r=t1(a); print('%05x 1D n=%d t=%02x x@%05x y@%05x'%(a,r['n'],r['t'],r['xp'],r['yp'])); print('  x:',r['x']); print('  y:',r['y'])
        else:
            r=t2(a); print('%05x 2D n1=%d(t%02x @%05x) n2=%d(t%02x @%05x) data t%02x @%05x'%(a,r['n1'],r['ty1'],r['x1p'],r['n2'],r['ty2'],r['x2p'],r['td'],r['dp']))
            print('  x1:',r['x1']); 
            for x2,row in zip(r['x2'],r['z']): print('  %6d |'%x2,row)
    except Exception as e: print('%05x ? %s'%(a,e))
if __name__=='__main__':
    if len(sys.argv)>3: setimg(sys.argv[3])
    k=int(sys.argv[2]) if len(sys.argv)>2 and sys.argv[2] in('1','2') else None
    for s in sys.argv[1].split(','): show(int(s,16),k)
