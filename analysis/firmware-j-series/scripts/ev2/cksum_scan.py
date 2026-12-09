"""cksum_scan.py: find short loops (backward bt/bf/bf.s within 24 bytes) that read memory with post-increment
(mov.b/w/l @Rm+,Rn) and accumulate with add -- candidate ROM checksum routines."""
d=open('/tmp/fw/bin/37805-RBJ-3090-M1.bin','rb').read();B=0x8000
def w16(o): return int.from_bytes(d[o:o+2],'big')
for o in range(0,len(d)-2,2):
    w=w16(o)
    if (w>>8) in (0x89,0x8B,0x8D,0x8F):
        disp=w&0xff; disp=disp-256 if disp&0x80 else disp
        if -14<=disp<0:
            t=o+4+disp*2
            body=[w16(p) for p in range(t,o+4,2)]
            pinc=[x for x in body if x>>12==6 and (x&15) in (4,5,6)]
            add=[x for x in body if x>>12==3 and (x&15) in (0xC,0xE)]
            if pinc and add:
                print('%06x loop %06x..%06x'%(o+B,t+B,o+B), ' '.join('%04x'%x for x in body))
