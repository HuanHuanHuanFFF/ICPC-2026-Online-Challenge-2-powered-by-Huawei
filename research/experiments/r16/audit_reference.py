from prepare import r,a,d,sha
import json,sys,statistics,gzip,collections
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,audit_trace,delta,write_rows,edges
root=d/'R16Ref1'
out=a/'ref'
out.mkdir(exist_ok=True)
cfg=json.loads((root/'run.json').read_bytes())
assert sha(root/'probe.cpp')==cfg['probe']
for f,h in cfg['inputs'].items():assert h==sha(root/'inputs'/f)
rows=[]; stats=[]; traj=[]; orders=[]
for k in ('chains','wide','tight'):
    problem=Instance(root/'inputs'/f'bench0-{k}.in')
    jobs=[]
    for path in sorted(root.glob(f'{k}-*.json')):
        z=audit_trace(problem,root,json.loads(path.read_bytes()))
        jobs.append(z)
        rows.append({m:n for m,n in z.items() if m not in ('seq','snapshots','seen','history')})
        traj.extend(z['history'])
        orders.append(dict(id=z['id'],order=' '.join(map(str,z['seq']))))
    short=[x for x in jobs if x['group']==0 and x['budget']==5]
    first=next(x for x in short if x['restart']==0)
    counter=collections.Counter(e for x in short for e in edges(x['seq']))
    for g,t,num in [(0,5,60),(0,25,12),(0,100,3),(0,300,1),(1,300,1)]:
        selected=[x for x in jobs if x['group']==g and x['budget']==t]
        assert sorted(z['restart'] for z in selected)==list(range(num))
        top=max(selected,key=lambda x:x['score'])
        initial=next(z for z in selected if z['restart']==0)
        vals=[x['score'] for x in selected]
        est=dict(case=k,group=g,t=t,n=num,champion=top['id'],best=max(vals),mean=statistics.mean(vals),worst=min(vals),single=initial['score'],
            total_trees=sum(x['trees'] for x in selected),elapsed=sum(x['elapsed'] for x in selected),wall=sum(x['wall'] for x in selected),
            edges_missing_from_60=sum(counter[e]==0 for e in edges(top['seq'])),persistent_edges=sum(counter[e]>=54 for e in edges(top['seq'])),**delta(problem,first['seq'],top['seq']))
        stats.append(est)
        print(k,g,t,num,'single/best',round(est['single'],5),round(est['best'],5),'new',est['edges_missing_from_60'],'calls',est['total_trees'],flush=True)
write_rows(out/'runs.csv',rows)
write_rows(out/'summary.csv',stats)
write_rows(out/'trajectory.csv',traj)
write_rows(out/'orders.csv',orders)
print('Records',sum(x['records'] for x in rows))
