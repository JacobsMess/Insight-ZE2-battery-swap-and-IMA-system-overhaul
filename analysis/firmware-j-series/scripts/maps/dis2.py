"""dis2.py start_hex len_hex [gbr_hex] [img]
SH-2E BE disassembly with: literal values, GBR annotation (ldc accepted only when the mov.l literal
is the instruction immediately before), linear register tracking of literal bases so that
@(disp,Rn)/@Rn accesses are resolved, and calibration values (s16) for ROM operands."""
import sys,re,capstone as C
img=sys.argv[4] if len(sys.argv)>4 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); base=0x8000; a=int(sys.argv[1],16); n=int(sys.argv[2],16)
gbr=int(sys.argv[3],16) if len(sys.argv)>3 and sys.argv[3] not in('-','') else None
md=C.Cs(C.CS_ARCH_SH, C.CS_MODE_BIG_ENDIAN|C.CS_MODE_SH2|C.CS_MODE_SHFPU)
def w16(o): return int.from_bytes(d[o:o+2],'big')
def s16(x): return x-65536 if x&0x8000 else x
def romv(addr,sz):
    o=addr-base
    if 0<=o<len(d)-4:
        if sz==2: return ' {%d}'%s16(w16(o))
        if sz==1: return ' {%d}'%d[o]
        if sz==4: return ' {0x%x}'%int.from_bytes(d[o:o+4],'big')
    return ''
reg={}
o=a-base
prev=None
for i in range(o,o+n,2):
    w=w16(i); hi=w>>12; rn=(w>>8)&15; rm=(w>>4)&15; lo=w&15
    ins=list(md.disasm(d[i:i+2],i+base)); extra=''
    if hi==9:
        t=i+4+(w&0xff)*2; v=w16(t); extra=' ; =0x%04x (%d)'%(v,s16(v)); reg[rn]=None
    elif hi==0xd:
        t=((i+4)&~3)+(w&0xff)*4; v=int.from_bytes(d[t:t+4],'big'); extra=' ; =0x%08x'%v; reg[rn]=v
    elif w&0xF0FF==0x401E:
        if prev is not None and prev>>12==0xD and (prev>>8)&15==rn and reg.get(rn) is not None:
            gbr=reg[rn]; extra=' ; GBR=%08x'%gbr
    elif w>>8 in (0xC0,0xC1,0xC2,0xC4,0xC5,0xC6) and gbr is not None:
        sz={0:1,1:2,2:4,4:1,5:2,6:4}[(w>>8)&15]; ad=gbr+(w&0xff)*sz; extra=' ; [%08x]'%ad
    else:
        acc=None
        if hi==8 and rn in (0,1,4,5): sz={0:1,1:2,4:1,5:2}[rn]; acc=(rm,lo*sz,sz)
        elif hi==5: acc=(rm,lo*4,4)
        elif hi==1: acc=(rn,lo*4,4)
        elif hi==6 and lo in(0,1,2): acc=(rm,0,1<<lo)
        elif hi==2 and lo in(0,1,2): acc=(rn,0,1<<lo)
        if acc and reg.get(acc[0]) is not None:
            ad=reg[acc[0]]+acc[1]; extra=' ; [%08x]'%ad+(romv(ad,acc[2]) if ad<0x100000 else '')
        # register tracking
        if hi==7 and reg.get(rn) is not None: reg[rn]=(reg[rn]+((w&0xff)-256 if w&0x80 else w&0xff))&0xffffffff
        elif hi==6 and lo==3: reg[rn]=reg.get(rm)
        elif hi in(5,6,0xe) or (hi==3) or (hi==2 and lo>=7) or (hi==4 and lo in(0,1,4,5,8,9,0xa,0x24)) or (hi==0 and lo in (2,9,0xa,0xc,0xd,0xe)):
            if not (hi==6 and lo==3): reg[rn]=None
        if hi==8 and rn in(4,5): reg[0]=None
        if hi==0xC and rn in (4,5,6,7,8,9,0xa,0xb): reg[0]=None
    if hi==0xE: reg[rn]=None
    s=(ins[0].mnemonic+' '+ins[0].op_str) if ins else '.word 0x%04x'%w
    print('%06x  %04x  %s%s'%(i+base,w,s,extra))
    prev=w
