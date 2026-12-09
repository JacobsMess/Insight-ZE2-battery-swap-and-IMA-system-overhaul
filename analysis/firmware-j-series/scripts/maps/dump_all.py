"""dump_all.py: find every table lookup (0x8CE0 1-D, 0x90B4 2-D) in the IMA code region,
resolve the descriptor (literal tracking incl. add #imm), and dump each table to CSV.
Also dumps descriptor pointer arrays used for rpm-indexed table families.
usage: dump_all.py [start end] -> writes /tmp/in2/out/maps/*.csv and index.csv"""
import sys,re,subprocess,os,csv
sys.path.insert(0,'/tmp/in2/work_maps/scripts')
import tables as T
s,e=(int(sys.argv[1],16),int(sys.argv[2],16)) if len(sys.argv)>2 else (0x82000,0x8a800)
OUT='/tmp/in2/out/maps'; os.makedirs(OUT,exist_ok=True)
out=subprocess.run(['python3','/tmp/in2/work_maps/scripts/dis2.py','%x'%s,'%x'%(e-s)],capture_output=True,text=True).stdout.splitlines()
reg={}; found={}; pend=None
for l in out:
    m=re.match(r'(\w+)\s+(\w+)\s+(.*)',l)
    if not m: continue
    a=int(m.group(1),16); ins=m.group(3)
    if pend is not None:
        mm=re.match(r'add #(-?\d+),r4',ins)
        if mm and reg.get('r4') is not None: reg['r4']+=int(mm.group(1))
        mm=re.match(r'mov\.l 0x\w+,r4 ; =0x(\w+)',ins)
        if mm: reg['r4']=int(mm.group(1),16)
        d=reg.get('r4')
        if d and 0x10000<=d<0x30000: found.setdefault((d,pend[1]),[]).append(pend[0])
        pend=None
    mm=re.match(r'mov\.l 0x\w+,(r\d+) ; =0x(\w+)',ins)
    if mm: reg[mm.group(1)]=int(mm.group(2),16); continue
    mm=re.match(r'mov (r\d+),(r\d+)$',ins)
    if mm: reg[mm.group(2)]=reg.get(mm.group(1)); continue
    mm=re.match(r'add #(-?\d+),(r\d+)',ins)
    if mm:
        if reg.get(mm.group(2)) is not None: reg[mm.group(2)]+=int(mm.group(1))
        continue
    mm=re.match(r'jsr @(r\d+)',ins)
    if mm and reg.get(mm.group(1)) in (0x8ce0,0x90b4):
        pend=(a,1 if reg[mm.group(1)]==0x8ce0 else 2); continue
    mm=re.match(r'\S+ .*,(r\d+)',ins)
    if mm and not ins.startswith(('mov.w r','mov.b r','mov.l r','cmp','tst','jsr','mov.l @(','mov.w @(r0','mul','dmul')):
        pass
    if ins.startswith(('mov.b @','mov.w @','mov.l @r','extu','exts','neg','not','sub','or ','and','xor','shl','shar','shlr','sts','movt','mov #')):
        mm=re.search(r',(r\d+)$',ins)
        if mm and mm.group(1)!='r4' or (mm and not ins.startswith('mov')): reg[mm.group(1)]=None
        elif mm: reg[mm.group(1)]=None
def ptrarray(base,n):
    return [T.u32(base+4*i) for i in range(n)]
MANUAL=[(0x1b644,1),(0x1b650,1),(0x1b638,1),(0x1b62c,1),(0x1b6b0,1),(0x1b65c,1),(0x18250,1),(0x1825c,1),
 (0x186c0,2),(0x18698,2),(0x186ac,2),(0x1868c,1),(0x186fc,1),(0x18708,1),(0x18354,1),(0x18360,1),(0x18380,1),(0x183ac,1),
 (0x1b2a0,2),(0x1b28c,2),(0x1b244,1),(0x1b268,1),(0x1b25c,1),(0x1b250,1),(0x1b274,1),(0x1b280,1),(0x1b400,1),(0x1b40c,1),
 (0x1b334,1),(0x1b340,1),(0x1b364,1),(0x1b37c,1),(0x1b370,1),(0x1b2cc,1),(0x1ba98,1),(0x1bd50,1),(0x1bd44,1),(0x1bd30,1),(0x1bd34,1),(0x1bd4c,1),
 (0x18168,1),(0x18174,1),(0x18180,1),(0x1809c,1),(0x180a8,1),(0x18030,1),(0x1803c,1),(0x18048,1),(0x18054,1),(0x18060,1),(0x1806c,1),(0x18078,1),(0x18084,1),
 (0x181f4,1),(0x18200,1),(0x1815c,1),(0x18150,1),(0x180b4,1),(0x18090,1),(0x18bb8,1),(0x18d14,1),(0x18cb8,1),(0x18ca0,1),(0x18cc4,1),(0x18cac,1),
 (0x1912c,1),(0x19174,1),(0x19138,1),(0x1918c,1),(0x19144,1),(0x19150,1),(0x1915c,1),(0x19168,1),(0x19180,1),(0x1bacc,1),(0x1bad8,1),
 (0x1ab4c,1),(0x1ab58,1),(0x1ad44,2),(0x1ad58,2),(0x1ab40,1),(0x19e38,1),(0x19e14,1),(0x1be6c,2),(0x1be80,2),(0x1b704,2),
 (0x1ba58,2),(0x1ba44,2),(0x1ba6c,2),(0x1ba30,2),(0x1ba0c,1),(0x1ba24,1),(0x1ba18,1)]
for d,k in MANUAL: found.setdefault((d,k),[]).append('manual')
extra=[]
for base,n,kind,label in [(0x242a8,20,1,'demand_map_family_71B8set'),(0x242f8,20,1,'demand_map_family_71B8clr'),
                          (0x241b8,20,1,'closed_pedal_demand_family'),(0x24168,20,1,'inverse_demand_family'),(0x23f38,3,2,'batt_to_mech_power_eff_by_V')]:
    for i,d in enumerate(ptrarray(base,n)):
        if 0x10000<=d<0x30000: found.setdefault((d,kind),[]).append('ptr%05x[%d]'%(base,i))
idx=[]
for (d,k),sites in sorted(found.items()):
    try:
        r=T.t1(d) if k==1 else T.t2(d)
    except Exception as ex:
        idx.append([hex(d),k,'ERR '+str(ex),' '.join(x if isinstance(x,str) else '%x'%x for x in sites)]); continue
    fn=os.path.join(OUT,'t%05x.csv'%d)
    with open(fn,'w',newline='') as f:
        w=csv.writer(f)
        if k==1:
            w.writerow(['x','y']); [w.writerow([x,y]) for x,y in zip(r['x'],r['y'])]
            info='1D n=%d type=%02x x@%05x y@%05x'%(r['n'],r['t'],r['xp'],r['yp'])
        else:
            w.writerow(['x2\\x1']+r['x1']); [w.writerow([x2]+row) for x2,row in zip(r['x2'],r['z'])]
            info='2D n1=%d(@%05x) n2=%d(@%05x) data@%05x type=%02x'%(r['n1'],r['x1p'],r['n2'],r['x2p'],r['dp'],r['td'])
    idx.append(['0x%05x'%d,k,info,' '.join(x if isinstance(x,str) else '%x'%x for x in sites)])
with open(os.path.join(OUT,'index_all_lookups.csv'),'w',newline='') as f:
    w=csv.writer(f); w.writerow(['descriptor','dim','layout','call_sites']); w.writerows(idx)
print(len(idx),'tables')
