"""SH-2(E) big-endian disassembler with literal + GBR annotation.
usage: shdis.py image base start_hex len_hex [gbr_hex]"""
import sys,re,capstone as C
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16); a=int(sys.argv[3],16); n=int(sys.argv[4],16)
gbr=int(sys.argv[5],16) if len(sys.argv)>5 else None
md=C.Cs(C.CS_ARCH_SH, C.CS_MODE_BIG_ENDIAN|C.CS_MODE_SH2|C.CS_MODE_SHFPU)
o=a-base; lastlit={}
for i in range(o,o+n,2):
    ins=list(md.disasm(d[i:i+2],i+base))
    w=int.from_bytes(d[i:i+2],'big'); extra=''
    if w>>12==9:
        t=i+4+(w&0xff)*2; v=int.from_bytes(d[t:t+2],'big'); extra=' ; =0x%04x (%d)'%(v,v-65536 if v&0x8000 else v)
    if w>>12==0xd:
        t=((i+4)&~3)+(w&0xff)*4; v=int.from_bytes(d[t:t+4],'big'); extra=' ; =0x%08x'%v; lastlit[(w>>8)&15]=v
    if w&0xF0FF==0x401E and ((w>>8)&15) in lastlit: gbr=lastlit[(w>>8)&15]; extra+=' ; GBR=%08x'%gbr
    if w>>8 in (0xC0,0xC1,0xC2,0xC4,0xC5,0xC6) and gbr is not None:
        sz={0:1,1:2,2:4,4:1,5:2,6:4}[(w>>8)&15]; extra+=' ; [%08x]'%(gbr+(w&0xff)*sz)
    s=(ins[0].mnemonic+' '+ins[0].op_str) if ins else '.word 0x%04x'%w
    print('%06x  %04x  %s%s'%(i+base,w,s,extra))
