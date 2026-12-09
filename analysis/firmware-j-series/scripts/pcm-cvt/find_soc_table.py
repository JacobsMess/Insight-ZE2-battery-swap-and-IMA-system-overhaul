import sys,struct
vals=[8000,7500,3000,2501,5000,4500,8000,7000,5500,4500,1000,5500]
pat=struct.pack('>10H',*vals[:10])
for p in sys.argv[1:]:
    d=open(p,'rb').read()
    base=0x10000 if len(d)>1500000 else 0x8000
    i=d.find(pat); hits=[]
    while i>=0: hits.append(i); i=d.find(pat,i+1)
    print(p.split('/')[-1], [hex(h+base) for h in hits], [struct.unpack('>12H',d[h:h+24]) for h in hits])
