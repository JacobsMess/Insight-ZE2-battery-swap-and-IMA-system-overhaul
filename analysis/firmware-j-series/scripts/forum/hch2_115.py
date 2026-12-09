import sys,collections
sys.path.insert(0,'/tmp/in2/work_forum/scripts')
from hch2 import load,D
def s16(h,l): v=(h<<8)|l; return v-65536 if v&0x8000 else v
for fn in ["111&115FilteredStart.csv","111&115FilteredDrive.csv","111&115FilteredDrive2.csv"]:
    rows=load(D+'/'+fn); print('=====',fn)
    m=collections.Counter(); d5=collections.Counter(); d6=collections.Counter(); tq=[]
    m111=collections.Counter(); v=[]; rpm=[]
    for typ,t,i,d in rows:
        if i=='115':
            m['%02X'%d[0]]+=1; d5['%02X'%d[5]]+=1; d6['%02X'%d[6]]+=1; tq.append(s16(d[1],d[2]))
        if i=='111':
            m111['%02X %02X'%(d[4],d[5])]+=1; v.append(((d[2]<<8)|d[3])/100); rpm.append((d[0]<<8)|d[1])
    print(' 115 mode',dict(m)); print(' 115 D5',dict(d5)); print(' 115 D6',dict(d6))
    print(' 115 torque raw min/max',min(tq),max(tq),' Nm',min(tq)*0.02,max(tq)*0.02, ' n>4095:',sum(1 for x in tq if x>4095),' n<-4096:',sum(1 for x in tq if x<-4096))
    print(' 111 D4D5',dict(m111)); print(' 111 V range',min(v),max(v),' rpm max',max(rpm))
