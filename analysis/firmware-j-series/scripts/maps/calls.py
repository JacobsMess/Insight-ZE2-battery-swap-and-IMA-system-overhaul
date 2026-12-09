"""calls.py start end : list calls to table lookups 8CE0 (1D) / 90B4 (2D) with descriptor and context.
Tracks literal loads (mov.l @(disp,PC)), mov Rm,Rn copies and add #imm, within a linear scan."""
import sys,re,subprocess
sys.path.insert(0,'/tmp/in2/work_maps/scripts')
import tables as T
s,e=int(sys.argv[1],16),int(sys.argv[2],16)
ctx=int(sys.argv[3]) if len(sys.argv)>3 else 10
out=subprocess.run(['python3','/tmp/in2/work_pcm/scripts/shdis.py',T.IMG,'8000','%x'%s,'%x'%(e-s)],capture_output=True,text=True).stdout.splitlines()
reg={}; hist=[]
pend=None
for l in out:
    hist.append(l)
    m=re.match(r'(\w+)\s+(\w+)\s+(.*)',l); 
    if not m: continue
    ins=m.group(3)
    if pend is not None:
        pend-=1
    mm=re.match(r'mov\.l 0x\w+,(r\d+) ; =0x(\w+)',ins)
    if mm: reg[mm.group(1)]=int(mm.group(2),16)
    mm=re.match(r'mov (r\d+),(r\d+)',ins)
    if mm: reg[mm.group(2)]=reg.get(mm.group(1))
    mm=re.match(r'add #(-?\d+),(r\d+)',ins)
    if mm and reg.get(mm.group(2)) is not None: reg[mm.group(2)]+=int(mm.group(1))
    mm=re.match(r'jsr @(r\d+)',ins)
    if mm and reg.get(mm.group(1)) in (0x8ce0,0x90b4):
        pend=1; tgt=reg[mm.group(1)]; site=m.group(1); ctxl=hist[-ctx:]
    if pend==0:
        # delay slot executed
        mm=re.match(r'mov\.l 0x\w+,(r\d+) ; =0x(\w+)',ins)
        d=reg.get('r4')
        print('==== call %s @%s desc=%s'%('1D' if tgt==0x8ce0 else '2D',site, hex(d) if d else None))
        for x in ctxl+[l]: print('   ',x)
        if d and d>>20==0: T.show(d,1 if tgt==0x8ce0 else 2)
        pend=None
