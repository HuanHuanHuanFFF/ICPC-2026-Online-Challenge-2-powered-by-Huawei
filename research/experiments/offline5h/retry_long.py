"""An entire resource-affected batch is repeated. Never replace an individual row by the higher score."""
from horizon import *
subset=[('A299','dev0-sparse500'),('AL262','dev0-blocky480'),('Probe','dev0-swap425'),('AL262','dev0-dense480')]
def retry():
    tasks=[(v,k,900,132738288173) for v,k in subset]
    assert set(tasks).issubset(jobs())
    return tasks
def show(save):
    base={(r['version'],r['case']):r for r in load('far900')}
    rep={(r['version'],r['case']):r for r in load('farRetry')}
    if not rep:return
    out=[]
    for key,q in rep.items():
        p=base[key];assert all(q[k]==p[k] for k in ['source_sha','exe_sha','input_sha','seed','seconds'])
        assert p['status']==q['status']=='ok'
        out.append(dict(case=key[1],version=key[0],seconds=q['seconds'],seed=q['seed'],old_cpu=p['cpu'],cpu=q['cpu'],wall=q['wall'],
            score=q['score'],previous=p['score'],delta=q['score']-p['score'],steps=q['steps'],prior_steps=p['steps'],loops=q['loops'],
            prior_loops=p['loops'],cost=q['cost'],input_sha=q['input_sha'],source_sha=q['source_sha']))
    print('retry',len(out),sum(q['delta'] for q in out),[q['cpu'] for q in out],flush=True)
    if save:
        assert set(rep)==set(subset)
        table(save,out)
        with save.with_suffix('.txt').open('w',encoding='ascii',newline='\n') as f:
            for k,r in rep.items():print(k[1],k[0],*r['order'],file=f)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--run',action='store_true');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--save',type=Path);p.add_argument('--until');a=p.parse_args()
    if a.run:execute('farRetry',retry(),a.slots,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None,True)
    show(a.save)
