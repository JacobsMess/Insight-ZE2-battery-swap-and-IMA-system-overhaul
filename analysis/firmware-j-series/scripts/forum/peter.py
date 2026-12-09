import re
L=open('/tmp/in2/work_forum/all.txt').read().split('\n')
posts=[];cur=None
for i,l in enumerate(L):
    m=re.match(r'(P\d+):(\d+)\| #(\d+) · (.*)',l)
    if m:
        # author: search back up to 4 lines
        auth='?'
        for k in range(1,5):
            t=L[i-k].split('| ',1)[1] if '| ' in L[i-k] else ''
            if t and t!='' and not t.startswith('#'):
                auth=t;break
        cur={'pg':m.group(1),'n':int(m.group(3)),'date':m.group(4),'auth':auth,'lines':[]}
        posts.append(cur);continue
    if cur: cur['lines'].append(l)
seen=set();out=[]
kw=re.compile(r'(?i)(\$?[0-9a-f]{3}h?\b.*(byte|packet|id)|soc|volt|kw|amp|\bA\b|cell|lithium|checksum|fuel|ev |dtc|p0a|p1|torque|cvt|insight|hch2|civic|jazz|fit|current|sensor)')
for p in posts:
    if p['n']==1 and p['pg']!='P1': continue
    key=p['n']
    if key in seen: continue
    seen.add(key)
    isP='PeterPerkins' in p['auth'] or 'retep' in p['auth'].lower()
    txt=[x for x in p['lines'] if not re.search(r'(and \d+ others?|and \d+ other person)$',x)]
    body='\n'.join(txt)
    if isP or kw.search(body):
        out.append(f"=== {p['pg']} #{p['n']} {p['date']} [{p['auth']}]\n"+body)
open('/tmp/in2/work_forum/posts_sel.txt','w').write('\n'.join(out))
print(len(posts),len(out))
