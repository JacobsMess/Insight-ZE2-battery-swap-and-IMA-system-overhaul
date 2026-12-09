"""cal.py addr_hex count [img] [u] -- dump s16 words from the PCM image (base 0x8000)"""
import sys
img=sys.argv[3] if len(sys.argv)>3 else '/tmp/fw/bin/37805-RBJ-3090-M1.bin'
d=open(img,'rb').read(); a=int(sys.argv[1],16); n=int(sys.argv[2])
for i in range(n):
    o=a-0x8000+2*i; v=int.from_bytes(d[o:o+2],'big'); s=v-65536 if v&0x8000 else v
    print('%05x %04x %6d'%(a+2*i,v,s))
