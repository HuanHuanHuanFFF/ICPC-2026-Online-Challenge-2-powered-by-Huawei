"""Independent audit and breakdown of a sealed production panel.
Use --judged after the separate reference scorer has finished.
"""
from formal import *
def verify(label,judged):
    programs=read(E/(label+'-binaries.csv'));inputs=read(E/(label+'-inputs.csv'))
    plan=read(E/(label+'-plan.csv'))
    values=read(E/(label+'-results.csv'));vs=list(dict.fromkeys(x['v'] for x in programs))
    seeds=sorted({x['seed'] for x in programs})
    rec={(x['case'],x['seed'],x['v']):x for x in values}
    assert len(rec)==len(values)==len(plan)==len(inputs)*len(programs)
    assert len(set(x['input_sha'] for x in inputs))==len(inputs)
    assert all(x['stop']<=y['start'] for x,y in zip(values,values[1:]))
    assert all(float(x['points'])==(float(x['score']) if x['admitted']=='1' else 0.) for x in values)
    if judged:
        q=[]
        for i in sorted({r['index'] for r in programs}):q+=read(E/(label+'-judge-'+i+'.csv'))
        assert len(q)==len(values)
        judge={(x['case'],x['seed'],x['v']):x for x in q}
        assert set(judge)==set(rec)
    results=[];sums=[];changes=[]
    for a in inputs:
        c=a['case'];g={}
        if judged:z=bench.parse(loc(c))
        for h in programs:
            t=(c,h['seed'],h['v']);r=rec[t]
            assert r['input_sha']==a['input_sha'] and r['source_sha']==h['sha'] and r['exe_sha']==h['exe']
            g[h['v'],h['seed']]=float(r['points'])
            if judged:
                m=judge[t]
                assert (m['verdict']=='valid')==(r['status']=='ok')
                if m['order']:
                    x=np.fromstring(m['order'],sep=' ',dtype=np.int64)-1
                    assert len(x)==z.n and set(x)==set(range(z.n))
                    pos=np.argsort(x)
                    assert np.all(pos>=z.windows[:,0]) and np.all(pos<=z.windows[:,1])
                    assert all(pos[i]<pos[j] for i,j in z.edges)
                    # Compute suffix bill by one backward scan with native Python integers.
                    p=0;cost=int(z.L)*sum(map(int,z.p))
                    for i in x[::-1]:
                        cost+=int(z.o[i])*(p+int(z.q[i]));p+=int(z.p[i])
                    D=int(z.Q)+sum(int(z.s[i,j]) for i,j in zip(x,x[1:]))
                    H=sum(int(z.r[i,j]) for i,j in zip(x,x[1:]))
                    score=100*D/(int(z.Q)+100000*(z.n-1))*math.exp(-cost/int(z.B)-H/500000.) if cost<=z.B else 0.
                    assert cost==int(r['cost']) and abs(score-float(r['score']))<1.e-9
        scores={v:sum(g[v,y] for y in seeds)/len(seeds) for v in vs}
        results.append(dict(case=c,panel=a['panel'],family=a['family'],**scores))
        for u,v in itertools.combinations(vs,2):
            d=[g[v,y]-g[u,y] for y in seeds]
            changes.append(dict(case=c,panel=a['panel'],family=a['family'],a=u,b=v,delta=statistics.mean(d),mn=min(d),mx=max(d),wins=sum(x>0 for x in d),loss=sum(x<0 for x in d)))
    batch=read(E/(label+'-effects.csv'))
    for r in batch:
        if r['index']!='all':continue
        x=[q for q in changes if q['a']==r['a'] and q['b']==r['b'] and (r['panel']=='all' or r['panel']==q['panel'] or r['panel']=='non-special' and q['panel']!='structure')]
        assert abs(float(r['mean'])-statistics.mean(q['delta'] for q in x))<1.e-10
        d=sorted(x,key=lambda y:y['delta'])
        t=sum(s['delta'] for s in x)
        sums.append(dict(panel=r['panel'],a=r['a'],b=r['b'],n=len(d),mean=r['mean'],median=r['median'],lo=r['lo'],hi=r['hi'],trim=statistics.mean(v['delta'] for v in d[1:-1]),remove_max=(t-d[-1]['delta'])/(len(d)-1),best=d[-1]['case'],high=d[-1]['delta'],worst=d[0]['case'],low=d[0]['delta'],all_win=sum(q['mn']>0 for q in d),all_loss=sum(q['mx']<0 for q in d)))
    write(E/(label+'-paired.csv'),sums);write(E/(label+'-case-means.csv'),results)
    if judged:
        print('verified',len(q) if isinstance(q,list) else len(rec),len(judge),sum(x['verdict']=='valid' for x in judge.values()),sum(float(x['judge_cpu']) for x in judge.values()))
    print('panel',label,len(values),len(inputs),vs)
if __name__=='__main__':
    z=argparse.ArgumentParser();z.add_argument('label');z.add_argument('--judged',action='store_true')
    v=z.parse_args();verify(v.label,v.judged)
