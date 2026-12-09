import sys, struct, gzip, itertools, re, os
def parse(path):
    d=open(path,'rb').read()
    if d[:2]==b'\x1f\x8b': d=gzip.decompress(d)
    assert d[0]==0x5a, hex(d[0])
    i=3; hdr=[]
    for h in range(6):
        n=d[i]; i+=1; vals=[]
        for _ in range(n):
            l=d[i]; i+=1; vals.append(d[i:i+l]); i+=l
        hdr.append(vals)
    body=d[i:-4]
    start,length=struct.unpack('>II',body[:8]); fw=body[8:]
    assert len(fw)==length
    assert sum(d[:-4])&0xffffffff==struct.unpack('<I',d[-4:])[0]
    return hdr,start,fw
def decrypt(hdr,fw,name):
    k=hdr[5][0]
    ops={'^':lambda a,b:a^b,'+':lambda a,b:a+b,'-':lambda a,b:a-b}
    pref=name.encode()
    for (a,b,c) in itertools.permutations(range(3)):
        for o1,o2,o3 in itertools.product(ops,repeat=3):
            tbl=bytes(ops[o3](ops[o2](ops[o1](e,k[a]),k[b]),k[c])&0xff for e in range(256))
            if len(set(tbl))!=256: continue
            out=fw.translate(tbl)
            if pref in out or re.search(re.escape(pref[:5])+b'.'+re.escape(pref[6:9]),out):
                return out,(a,b,c,o1,o2,o3)
    return None,None
if __name__=='__main__':
    for p in sys.argv[2:]:
        hdr,start,fw=parse(p)
        nm=os.path.basename(p).split('.')[0]
        out,c=decrypt(hdr,fw,nm[:9])
        print(nm, hex(start), len(fw), 'cipher',c, 'sum8', (sum(out)&0xff) if out else None, [v for v in hdr[3]][:12] if out else '')
        if out: open(os.path.join(sys.argv[1],nm+'.bin'),'wb').write(out)
