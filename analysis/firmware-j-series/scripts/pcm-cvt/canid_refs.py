"""List mov.w @(disp,PC) literal loads of given CAN IDs (16-bit) in an SH image.
usage: canid_refs.py image base id[,id..]"""
import sys
d=open(sys.argv[1],'rb').read(); base=int(sys.argv[2],16)
ids=[int(x,16) for x in sys.argv[3].split(',')]
for i in ids:
    hits=[]
    for p in range(0,len(d)-2,2):
        w=int.from_bytes(d[p:p+2],'big')
        if w>>12==9:
            t=p+4+(w&0xff)*2
            if int.from_bytes(d[t:t+2],'big')==i: hits.append(p+base)
    print('%03X'%i,' '.join('%x'%h for h in hits))
