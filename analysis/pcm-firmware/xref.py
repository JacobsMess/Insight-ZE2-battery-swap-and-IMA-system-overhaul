import sys
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16)
targets=[int(x,16) for x in sys.argv[3].split(',')]
for t in targets:
    hits=[]
    for p in range(0,len(d)-4,2):
        w=int.from_bytes(d[p:p+2],'big')
        if w>>12==0xD:
            q=((p+4)&~3)+(w&0xff)*4
            if int.from_bytes(d[q:q+4],'big')==t: hits.append(('L',p+base))
        if (w&0xF00F)==0 and ((w>>4)&0xF)==((t>>16)&0xF) and int.from_bytes(d[p+2:p+4],'big')==(t&0xffff) and t>>20 in (0,0xfff):
            hits.append(('M',p+base))
    print(hex(t),len(hits),' '.join('%s%x'%h for h in hits[:40]))
