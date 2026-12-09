import sys,capstone as C
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16); a=int(sys.argv[3],16); n=int(sys.argv[4],16)
md=C.Cs(C.CS_ARCH_SH, C.CS_MODE_BIG_ENDIAN|getattr(C,'CS_MODE_SH2E',0)|getattr(C,'CS_MODE_SHFPU',0))
o=a-base
for i in range(o,o+n,2):
    ins=list(md.disasm(d[i:i+2],i+base))
    w=int.from_bytes(d[i:i+2],'big'); extra=''
    if w>>12==9: t=i+4+(w&0xff)*2; extra=' ; =0x%04x'%int.from_bytes(d[t:t+2],'big')
    if w>>12==0xd: t=((i+4)&~3)+(w&0xff)*4; extra=' ; =0x%08x'%int.from_bytes(d[t:t+4],'big')
    print('%06x  %04x  %s %s%s'%(i+base,w,ins[0].mnemonic if ins else '?',ins[0].op_str if ins else '',extra))
