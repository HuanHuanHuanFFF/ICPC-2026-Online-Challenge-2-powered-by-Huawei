"""T34b. Separate the queried prefix strictly from the target order."""
from arms import *
from memory_edges import loadraw
def execute_one(z,history,klist,name):
    a=list(history[-33:]);i=len(a)-1
    assert len(a)>0
    jobs=[(i,0,k*10+v,5000000,0) for k in klist for v in [0,4]]
    # Never send any records after the queried root to the executable.
    return runq(z,a,jobs,name)
def confirm(label,klist,terminal=False):
    rows=[];time_rows=[];wins=[]
    early=read(WORK/'t34-records.csv')
    compare={(v['case'],v['index'],int(v['mode'])):v for v in early}
    d=read(HERE/'evidence/novelty.csv')
    tails=read(HERE/'corridor/data/c43.csv')
    for c in dev():
        z,h=run.readcase(c)
        queries=[]
        if terminal:
            for j,k in enumerate([3,1,4,0,5]):
                t=loadraw(c,5,k,z.n)['a'].astype(int)
                q=next(x for x in tails if x['case']==c and int(x['run'])==j)
                queries.append((str(j),t[-33:],0.,float(q['delta']),float(q['root'])))
        else:
            relevant=[x for x in d if x['case']==c]
            if not relevant:continue
            t=loadraw(c,100,7,z.n)['a'].astype(int)
            for q in relevant:
                j=int(q['index']);queries.append((str(j),t[max(j-33,0):j],float(q['interval']),float(q['gain']),float(q['before'])))
        if memory()<2420:raise RuntimeError('Low memory')
        for idx,q,lag,gain,base in queries:
            assert abs(sol(z,q[-1])[-1]-base)<1.e-8
            ans,t0=execute_one(z,q,klist,label);time_rows.append(dict(case=c,index=idx,**t0))
            for a in ans:
                m=a['mode'];x=max(0.,a['score']-base) if a.get('valid') else 0.
                old=compare.get((c,idx,m)) if not terminal else None
                if old is not None:assert int(old['labels'])==a['labels'] and abs(float(old['actual'])-x)<1.e-9
                rows.append(dict(case=c,index=idx,lag=lag,mode=m,checked=int(old is not None),valid=a.get('valid',0),base=base,goal=gain,gain=x,ns=a['plan_ns']+a['solve_ns'],plan=a['plan_ns'],width=a['peak'],cost=a['bound']))
                if terminal and x>gain+1.e-9:wins.append(dict(case=c,index=idx,mode=m,base=base,C43=gain,gain=x,score=a['score'],input_sha=h,order=' '.join(map(str,a['order']))))
        print(c,len(queries),len(rows),flush=True)
    write(WORK/(label+'-records.csv'),rows);write(WORK/(label+'-time.csv'),time_rows)
    if wins:write(HERE/'evidence'/(label+'-wins.csv'),wins)
    summary=[]
    for lag in ([0] if terminal else [0,1,10]):
        for m in sorted(set(x['mode'] for x in rows)):
            v=[x for x in rows if x['mode']==m and x['lag']>=lag]
            goal=sum(x['goal'] for x in v)
            z0=dict(lag=lag,mode=m,n=len(v),wins=sum(x['gain']>1.e-9 for x in v),valid=sum(x['valid'] for x in v),met=sum(x['gain']>=x['goal']-1.e-9 for x in v),higher=sum(x['gain']>x['goal']+1.e-9 for x in v),checked=sum(x['checked'] for x in v),capped=sum(min(x['goal'],x['gain']) for x in v),goal=goal,total=sum(x['gain'] for x in v),extra=sum(max(0.,x['gain']-x['goal']) for x in v),med_ms=np.median([x['ns'] for x in v])/1.e6,avg_ms=np.mean([x['ns'] for x in v])/1.e6,max_ms=max(x['ns'] for x in v)/1.e6)
            summary.append(z0);print(z0,flush=True)
    write(HERE/'evidence'/(label+'-summary.csv'),summary)
    write(HERE/'evidence'/(label+'-time.csv'),[dict(n=len(time_rows),start=time_rows[0]['start'],stop=time_rows[-1]['stop'],wall=sum(t['wall'] for t in time_rows),cpu=sum(t['cpu'] for t in time_rows),peak=max(t['peak_ws'] for t in time_rows))])
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--label',default='t34b');p.add_argument('--terminal',action='store_true');p.add_argument('--widths',default='7,11')
    v=p.parse_args();confirm(v.label,list(map(int,v.widths.split(','))),v.terminal)
