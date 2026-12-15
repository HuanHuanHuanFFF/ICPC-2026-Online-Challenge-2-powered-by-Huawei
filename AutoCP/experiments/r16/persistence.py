"""Independent replication of Q11's descriptive resource-matched comparisons from the 07:57 public snapshot."""
from pathlib import Path
import csv,itertools,statistics
out=Path(__file__).parent
src='board0757'
data=list(csv.DictReader((out/(src+'-anonymous.csv')).open()))
ids={}
for x in csv.DictReader((Path('build/cf2291/r16')/src/'submissions.csv').open()):
    ids.setdefault(int(x['rank']),[]).append(x['id'])
def save(name,rows):
    with (out/name).open('w',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
for x in data:
    for k in ('rank','entry','seconds_from_first','ms','memory_bytes'):x[k]=int(x[k])
    x['score']=float(x['score'])
    x['time']=x['seconds_from_first']
    x['id']=ids[x['rank']][x['entry']-1]
groups={k:list(v) for k,v in itertools.groupby(data,key=lambda x:x['rank'])}
def ratio(a,b):return max(a,b)/min(a,b) if a and b else float('inf')
def solve(hours=6,ms=1.05,mem=1.10,high=913,first=False,own_anchor=False):
    def match(a,b):
        return (a['toolchain']==b['toolchain'] and min(a['ms'],b['ms'])>=4000
                and ratio(a['ms'],b['ms'])<=ms and ratio(a['memory_bytes'],b['memory_bytes'])<=mem)
    results=[]
    for rk,group in groups.items():
        before=[];peak=0
        for x in group:
            before.append(peak)
            peak=max(peak,x['score'])
        pairs=[]
        for i,x in enumerate(group):
            if not 909.5<=x['score']<=911 or before[i]>x['score']+.5:continue
            for j in range(i+1,len(group)):
                y=group[j]
                if y['time']-x['time']>3600*hours:break
                if y['score']<high or (first and before[j]>=high) or not match(x,y):continue
                pairs.append((y['time']-x['time'],i,j))
        if not pairs:continue
        gap,i,j=min(pairs)
        x=group[i];y=group[j]
        u=[t for t in group[:i+1] if x['time']-t['time']<=21600 and match(t,x)][-5:]
        v=[t for t in group[j:] if t['time']-y['time']<=21600 and match(t,y if own_anchor else x)][:5]
        def series(g):return sorted(t['score'] for t in g)
        low=series(u);post=series(v)
        def inside(q):return statistics.mean(q[1:-1])
        results.append(dict(rank=rk,entry0=i+1,entry1=j+1,start_id=x['id'],end_id=y['id'],gap=gap,
               old=x['score'],new=y['score'],old_ms=x['ms'],new_ms=y['ms'],
               old_memory=x['memory_bytes'],new_memory=y['memory_bytes'],
               best_delta=round(max(before[j],y['score'])-max(before[i],x['score']),3),
               prior=' '.join(t['id'] for t in u),later=' '.join(t['id'] for t in v),
               left=len(low),right=len(post),median0=statistics.median(low),median1=statistics.median(post),
               delta=round(statistics.median(post)-statistics.median(low),4),
               trimmed=round(inside(post)-inside(low),4) if min(len(u),len(v))>=3 else '',
               separation=round(min(post)-max(low),4)))
    return results
main=solve()
for x in main:print(*(x[k] for k in ('rank','entry0','entry1','left','right','delta','trimmed','separation')))
save('public_steps.csv',main)
save('public_steps_local_anchor.csv',solve(own_anchor=True))
cases=[{},dict(hours=.5),dict(hours=2),dict(hours=24),dict(ms=1.02),dict(mem=1.05),dict(ms=1),dict(first=True),dict(high=913.5),dict(high=914)]
counts=[]
for params in cases:
    res=solve(**params)
    counts.append(dict(change=str(params),count=len(res),ranks=' '.join(str(x['rank']) for x in res)))
save('public_sensitivity.csv',counts)
print([x['count'] for x in counts])
