import re,sys
pages=[1,2,3,4,5,6,7,8,9,10,17]
out=[]
for p in pages:
    lines=open(f'/tmp/in2/work_forum/p{p}.txt',errors='replace').read().split('\n')
    for i,l in enumerate(lines,1):
        s=l.strip()
        if not s: continue
        if s.startswith('https://www.crzforum.com') or re.match(r'\d+/\d+/\d{4}, \d',s): continue
        if re.match(r'^(Reply\s+Like|Reply|Like)$',s): continue
        if 'posts · Joined' in s: continue
        s=re.sub(r'\s{2,}',' ',s)
        out.append(f'P{p}:{i}| {s}')
open('/tmp/in2/work_forum/all.txt','w').write('\n'.join(out))
