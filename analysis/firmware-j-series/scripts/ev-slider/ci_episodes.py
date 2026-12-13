"""Cylinder-idle episodes from the raw SavvyCAN IMA-CAN log, with the state at each exit.
usage: ci_episodes.py "Insight ZE2 can1.csv"
Also prints pedal-release -> fuel-cut delays."""
import sys, csv
recs=[]
with open(sys.argv[1]) as f:
    r=csv.reader(f); next(r); t0=None
    for row in r:
        ts=int(row[0]); t0=t0 if t0 is not None else ts
        n=int(row[5]); recs.append(((ts-t0)/1e6,int(row[1],16),bytes(int(x,16) for x in row[6:6+n])))
st={}; out=[]
def s16(b,i): return int.from_bytes(b[i:i+2],'big',signed=True)
def u16(b,i): return int.from_bytes(b[i:i+2],'big')
prev_ci=None; start=None
hist=[]
for t,i,b in recs:
    if i==0x12F: st['app']=b[6]; st['dem']=s16(b,2)
    elif i==0x17D: st['rpm']=u16(b,0); st['fc']=b[2]&1
    elif i==0x115: st['req']=s16(b,1)*0.02; st['mode']=b[0]
    elif i==0x141: st['mx']=s16(b,0)*.02; st['mn']=s16(b,2)*.02; st['act']=s16(b,4)*.02
    elif i==0x179: st['dis']=u16(b,2); st['chg']=u16(b,0)
    elif i==0x231: st['soc']=u16(b,2)/100
    elif i==0x173:
        st['d1']=b[0]; ci=(b[1]&0x80)!=0
        if prev_ci is not None and ci!=prev_ci:
            if ci: start=t; hist=[]
            else:
                print('CI %.2f-%.2f dur %.1f | exit: app %s rpm %s req %.1f act %.1f mx %.1f mn %.1f dis %s chg %s soc %.1f maxapp %d'%(start or -1,t,t-(start or t),st.get('app'),st.get('rpm'),st.get('req',0),st.get('act',0),st.get('mx',0),st.get('mn',0),st.get('dis'),st.get('chg'),st.get('soc',0),max(hist) if hist else -1))
        prev_ci=ci
        if ci: hist.append(st.get('app',0))

st={}; rel=None; fc_prev=0
for t,i,b in recs:
    if i==0x12F:
        if st.get('app2',24)>24 and b[6]==24: rel=t
        st['app2']=b[6]
    if i==0x17D:
        fc=b[2]&1
        if fc and not fc_prev and rel is not None: print('fuel cut on %.2f, %.2f s after pedal release'%(t,t-rel))
        fc_prev=fc
