"""romsum.py img [img..]: 8-bit / 16-bit sums of the PCM image (base 0x8000) and the byte at 0x8400
(per-version byte that makes the 8-bit sum 0)."""
import sys,struct
for f in sys.argv[1:]:
    d=open(f,'rb').read()
    s8=sum(d)&0xff; s16w=sum(struct.unpack('>%dH'%(len(d)//2),d))&0xffff
    print('%-28s len=%06x sum8=%02x sum16(words)=%04x byte@8400=%02x'%(f.split('/')[-1],len(d),s8,s16w,d[0x400]))
