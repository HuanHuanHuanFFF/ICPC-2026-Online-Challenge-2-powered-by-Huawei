"""Estimate timing sensitivity on the independent re-evaluation set. Do not access the holdout."""
import statistics as st,itertools,sys,csv,json,collections
from prepare import a,r,d,source,sha
sys.path.insert(0,str(a.parent/'reference15'))
from analyze import Instance,write_rows
def family(x):
    ins=collections.defaultdict(set)
    outs=collections.defaultdict(set)
    for i,j in x.arcs:ins[j].add(i);outs[i].add(j)
    n=x.n
    L={i:x.limits[i][0] for i in range(1,n+1)}
    H={i:x.limits[i][1] for i in range(1,n+1)}
    topo=[i for i in L if not ins[i]]
    left={i:len(ins[i]) for i in L}
    prev={};post={};height={}
    for i in topo:
        prev[i]=ins[i].union(*(prev[y] for y in ins[i]))
        height[i]=1+max((height[y] for y in ins[i]),default=0)
        t=0
        for lo in sorted(L[y] for y in prev[i]):t=max(t+1,lo)
        L[i]=max(L[i],t+1)
        for y in outs[i]:
            left[y]-=1
            if not left[y]:topo.append(y)
    assert len(topo)==n
    for i in topo[::-1]:
        post[i]=outs[i].union(*(post[y] for y in outs[i]))
        t=n+1
        for hi in sorted((H[y] for y in post[i]),reverse=True):t=min(t-1,hi)
        H[i]=min(H[i],t-1)
    simple=inner=0
    for i in topo:
        a0=sum(not (post[y]&prev[i]) for y in ins[i])
        b0=sum(not (post[i]&prev[y]) for y in outs[i])
        simple+=a0<=1 and b0<=1 and a0+b0>0
        inner+=a0==1 and b0==1
    h=max(height.values());m=len(x.arcs);fixed=sum(L[i]==H[i] for i in topo)
    if 4*m<n or fixed*2>n:return 0
    if simple*3>=2*n and inner*6>=n:return 2
    return int((simple*5>=2*n and inner*10>=n and h>=5)or(h>=14 and m<=3*n and inner*12>=n))
if __name__=='__main__':
    inputs=json.loads((a/'recheck.json').read_bytes())
    fam={}
    for rec in inputs:
        p=r/'recheck'/rec['name']
        assert sha(p)==rec['sha256']
        fam[p.name]=family(Instance(p))
    print('eligible',[(key.split('-')[0],value) for key,value in fam.items() if value])
    if '--routing' in sys.argv:sys.exit()
    raw=list(csv.DictReader((a/'R16Repeat.csv').open()))
    assert len(raw)==384
    rows=[];final=[]
    for solver in sorted({x['solver'] for x in raw}):
        runs=[x for x in raw if x['solver']==solver]
        assert len(runs)==48
        for case in sorted(fam):
            sample=sorted((x for x in runs if x['case']==case),key=lambda x:x['rep'])
            assert [s['rep'] for s in sample]==list('0123')
            v=[float(x['points'] or 0) for x in sample]
            spread=[abs(x-y) for x,y in itertools.combinations(v,2)]
            rows.append(dict(solver=solver,case=case,gate=fam[case],bad=sum(not x['points'] for x in sample),
                   mean=st.mean(v),low=min(v),high=max(v),sd=st.stdev(v),pair_abs=st.mean(spread),
                   longest=max(float(x['elapsed']) for x in sample)))
        g=[x for x in rows if x['solver']==solver]
        totals=[sum(float(x['points']or 0) for x in runs if x['rep']==k) for k in '0123']
        final.append(dict(solver=solver,failures=sum(x['bad'] for x in g),max_seconds=max(x['longest'] for x in g),
             abs_single=st.mean(x['pair_abs'] for x in g),mean_sum=st.mean(totals),min_sum=min(totals),
             max_sum=max(totals),sd_sum=st.stdev(totals)))
    for x in rows:
        for version in ('V44.3','V131','NoCross'):
            x['delta_'+version]=x['mean']-next(r['mean'] for r in rows if r['solver']==version and r['case']==x['case'])
    write_rows(a/'repeat_detail.csv',rows)
    write_rows(a/'repeat_summary.csv',final)
    for f in final:print(f['solver'],f['failures'],*[round(f[k],4) for k in ('mean_sum','sd_sum','max_seconds','abs_single')])
