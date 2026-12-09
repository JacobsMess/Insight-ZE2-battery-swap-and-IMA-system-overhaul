import sys,glob,os,collections
sys.path.insert(0,'/tmp/in2/work_forum/scripts')
from hch2 import load,D
files=sys.argv[1].split(',')
ids=sys.argv[2].split(',')
mask=int(sys.argv[3]) if len(sys.argv)>3 else 200
for fn in files:
    rows=load(D+'/'+fn)
    print('=====',fn)
    t0=min(r[1] for r in rows)
    for i in ids:
        prev=None;n=0;out=[]
        for typ,t,idh,d in rows:
            if idh!=i or not typ.startswith('RD'): continue
            key=tuple(d[:-1])+((d[-1]>>6,) if True else ())
            if key!=prev:
                out.append(f"{t-t0:7.3f} "+' '.join('%02X'%b for b in d[:-1])+' |%02X'%d[-1])
                prev=key
        print(f'-- {i}: {len(out)} changes'); 
        for o in out[:mask]: print('   ',o)
        if len(out)>mask: print('    ...',len(out)-mask,'more; last:',out[-1])
