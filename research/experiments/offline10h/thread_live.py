"""T60 uses the observed history and current record only. No future or input-derived target."""
from thread_hint import *
def samples(c,z,late):
    if late:
        r=loadraw(c,100,7,z.n)['a']
        for a in read(HERE/'evidence/novelty.csv'):
            if a['case']==c and float(a['interval'])>=10:
                i=int(a['index']);yield i,r[max(0,i-65):i],float(a['gain'])
    else:
        record=read(HERE/'corridor/data/c43.csv')
        for j,t in enumerate([3,1,4,0,5]):
            r=loadraw(c,5,t,z.n)['a']
            x=next(v for v in record if v['case']==c and int(v['run'])==j)
            assert abs(float(x['root'])-sol(z,r[-1])[-1])<1.e-8
            yield j,r[-65:],float(x['delta'])
def students(past,rng):
    p=past[-1];n=len(p)
    for lag in (1,4,12,31,64):
        if lag>=len(past):continue
        q=past[-1-lag];r0={x:i for i,x in enumerate(p)};r1={x:i for i,x in enumerate(q)}
        start=time.perf_counter_ns()
        u,v,_=minimal(p,q,1)
        build0=time.perf_counter_ns()-start
        for w in [1,3]:
            yield lag,'kept',w,u,build0
            yield lag,'reversed',w,v,build0
        # Candidates not requiring the best antichain.
        h,t=arcs(np.array([p,q]));diff={x for x in p if h[x]!=t[x]}
        yield lag,'tail',1,[x for x in p if x in diff],0
        yield lag,'donor',1,[x for x in q if x in diff],0
        amount=len(u)
        z=set(rng.sample(p,amount))
        yield lag,'random',1,[x for x in p if x in z],0
        z=set(sorted(p,key=lambda x:-abs(r0[x]-r1[x]))[:amount])
        yield lag,'moved',1,[x for x in p if x in z],0
        yield lag,'moved2',1,[x for x in q if x in z],0
        yield lag,'half',1,[x for x in p if rng.randrange(2)],0
def experiment(label,late):
    rows=[];time0=[];best=[]
    for c in dev():
        if memory()<1950:break
        z,h=run.readcase(c)
        group=list(samples(c,z,late));rng=random.Random(52941027+int(h[:6],16))
        if not group:continue
        a=[];jobs=[];info=[]
        for i,(j,history,gain) in enumerate(group):
            p=history[-1].tolist();root=sol(z,p)[-1];a.append(p)
            for lag,k,w,r,dt0 in students(history.astype(int).tolist(),rng):
                info.append(dict(case=c,ref=j,lag=lag,mode=k,base=gain,old=root,find_ns=dt0));jobs.append((i,r,w))
        spec=dict(input=h,code=exe_info('thread_dp')['source_sha'],jobs=build.sha(json.dumps([a,jobs]).encode()))
        filename=BASE/(label+'_'+c+'.json')
        if not filename.exists():
            seq,t=batch(z,a,jobs,label);dump(filename,dict(spec=spec,seq=seq,usage=t))
        d=json.loads(filename.read_text());assert d['spec']==spec
        seq=d['seq'];t=d['usage']
        time0.append(dict(case=c,**t))
        high=0.
        for y,x in zip(info,seq,strict=True):
            assert not x['skipped'] and (x['ok'] or y['mode'] in ('donor','moved2')),(y,x)
            if not x['ok']:x['valid']=0
            gain=max(0.,x['gain']) if x['valid'] else 0.
            rows.append(dict(**y,w=x['w'],ms=x['ns']/1e6,cells=x['cells'],size=x['size'],valid=x['valid'],gain=gain,extra=max(0,gain-y['base'])))
            if gain>max(1.e-10,high):
                high=gain;pick=dict(case=c,input_sha=h,ref=y['ref'],source=label,mode=y['mode'],lag=y['lag'],w=x['w'],score=x['score'],gain=gain,order=' '.join(map(str,x['order'])))
        if high>1.e-10:best.append(pick)
        print(c,len(jobs),round(t['wall'],3),round(high,7),flush=True)
    if rows:
        write(WORK/(label+'-records.csv'),rows)
        write(HERE/'evidence'/(label+'-usage.csv'),time0)
        if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
        report(label,rows)
def report(label,rows):
    out=[]
    for mode,w in sorted({(x['mode'],x['w']) for x in rows}|{('all',0)}):
        for lag in [0,1,4,12,31,64]:
            a=collections.defaultdict(list)
            for x in rows:
                if (not lag or x['lag']==lag) and (not w or x['w']==w and x['mode']==mode):a[x['case'],x['ref']].append(x)
            if not a:continue
            m=[max(y,key=lambda x:x['gain']) for y in a.values()]
            extra=sum(x['extra'] for x in m)
            r=dict(mode=mode,width=w,lag=lag,n=len(m),refused=sum(not x['valid'] for t in a.values() for x in t),wins=sum(x['gain']>1.e-10 for x in m),extra=sum(x['extra']>1.e-10 for x in m),
                  met=sum(x['base']>1.e-10 and x['gain']>=x['base']-1.e-9 for x in m),avg=np.mean([x['gain'] for x in m]),over=extra/len(m),best=max(x['extra'] for x in m),
                  ms=sum(x['ms'] for t in a.values() for x in t)/len(m),size=np.mean([x['size'] for x in m]))
            out.append(r)
            if not lag:print(mode,w,len(m),r['wins'],r['extra'],r['met'],*(round(r[k],6) for k in ['avg','over','ms']))
    write(HERE/'evidence'/(label+'-summary.csv'),out)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--late',action='store_true');a.add_argument('--short',action='store_true')
    q=a.parse_args()
    if q.late:experiment('t60late',True)
    if q.short:experiment('t60short',False)
