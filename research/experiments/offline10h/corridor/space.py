"""C47 structural stratification. Compute tags from the actual inputs, including position windows."""
from scan import *
import json
rows=read(out/'c47.csv')
cases={}
for c in sorted(set(r['case'] for r in rows)):
    p=old/'cases'/(c+'.in')
    metadata=json.loads(p.with_suffix('.json').read_text())
    n,m=metadata['n'],metadata['m']
    data=p.read_bytes();assert sha(data)==metadata['sha256']
    win=[tuple(map(int,l.split())) for l in data.splitlines()[-n:]]
    assert all(len(w)==2 for w in win)
    restricted=sum(a!=1 or b!=n for a,b in win)
    kind=('both' if restricted else 'DAG') if m else ('windows' if restricted else 'free')
    cases[c]=dict(case=c,n=n,arcs=m,restricted=restricted,group=kind)
save(out/'spaces.csv',list(cases.values()))
gain={(x['case'],x['j']):float(x['gain']) for x in rows if x['k']=='1'}
ans=[]
for aggregate in [False,True]:
    for kind in sorted(set(x['group'] for x in cases.values())):
        for k in [1,2,3,4]:
            block=[r for r in rows if cases[r['case']]['group']==kind and int(r['k'])==k and (r['j']=='-1')==aggregate]
            val=lambda x:np.array([float(r[x]) for r in block])
            extra=val('gain')-np.array([gain[r['case'],r['j']] for r in block])
            s=dict(group=kind,archive=int(aggregate),k=k,n=len(block),dags=np.mean([cases[r['case']]['arcs'] for r in block]),valid=val('valid').sum(),choices=val('options').mean(),ms=val('ns').mean()/1e6,mean=val('gain').mean(),add=extra.mean(),wins=(extra>1.e-8).sum(),loss=(extra<-1.e-8).sum())
            ans.append(s)
            print(*(round(x,8) if isinstance(x,float) else x for x in s.values()))
save(out/'space-summary.csv',ans)
