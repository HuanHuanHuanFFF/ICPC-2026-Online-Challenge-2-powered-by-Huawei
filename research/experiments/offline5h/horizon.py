"""Further independent long trajectories. A single 900s schedule is compared to 3x300s."""
from trial import *
def jobs():
    groups=sorted({r['case'] for r in load('focus')})
    assert len(groups)==6
    r=random.Random(74512591)
    r.shuffle(groups)
    todo=[]
    for j in range(3):
        for i,k in enumerate(groups):todo.append((BASE[(i+j)%3],k,900,132738288173))
    return todo
def arcs(r):return set(zip(r['order'],r['order'][1:]))
def report(dest):
    prev=load('focus');main=load('ref');other=load('repeat100');latest=load('far900')
    res=[];cnt=collections.Counter()
    for r in latest:
        case=r['case'];v=r['version']
        same=lambda s:s['case']==case and s['version']==v
        p=next(t for t in prev if same(t));a=next(t for t in main if same(t) and t['seconds']==100)
        b=next(t for t in other if same(t))
        short=[t for t in main if same(t) and t['seconds']==5]
        assert len(short)==5 and p['status']==a['status']==b['status']==r['status']=='ok'
        s0=set.union(*(arcs(t) for t in short))
        one,two,goal=arcs(a),arcs(b),arcs(r)
        groups=dict(both=(one&two)-s0,single=(one^two)-s0,all5=set.intersection(*(arcs(t) for t in short)))
        z={k:r[k] for k in 'case version seconds seed status score cost B quality E wall cpu peak_ws events input_sha source_sha'.split()}
        z.update(prior=p['score'],d300=r['score']-p['score'],d100=r['score']-.5*(a['score']+b['score']),
             dmax=r['score']-max(t['score'] for t in prev if t['case']==case),
             new=len(goal-(s0|one|two|arcs(p))))
        for j,c in groups.items():
            z[j]=len(c);z['kept_'+j]=len(c&goal)
        res.append(z)
    if not res:return
    print('rows',len(res),'cpu',sum(q['cpu'] for q in res))
    for k in ['d300','d100','dmax']:
        print(k,np.mean([q[k] for q in res]),sum(q[k]>1.e-9 for q in res))
    for k in ['both','single','all5']:
        print(k,sum(q['kept_'+k] for q in res),sum(q[k] for q in res))
    print('new',sum(q['new'] for q in res))
    for name in sorted(set(q['case'] for q in res)):
        rows=[q for q in res if q['case']==name]
        print(name,len(rows),*[round(np.mean([q[k] for q in rows]),5) for k in ['d300','d100','dmax']],round(max(q['dmax'] for q in rows),5))
    if dest:
        assert len(res)==18
        table(dest,res)
        with dest.with_suffix('.txt').open('w',encoding='ascii',newline='\n') as f:
            for r in latest:print(r['case'],r['version'],*r['order'],file=f)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--run',action='store_true');p.add_argument('--slots',type=int,default=4)
    p.add_argument('--until');p.add_argument('--save',type=Path);o=p.parse_args()
    if o.run:execute('far900',jobs(),o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,True)
    report(o.save)
