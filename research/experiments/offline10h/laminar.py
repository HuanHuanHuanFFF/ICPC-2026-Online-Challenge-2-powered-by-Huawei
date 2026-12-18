"""T86: exact integer DP for triangle components of T47 with inherited translations."""
from junction import *
import triad
D=WORK/'nest';D.mkdir(exist_ok=True)
def glue(hpp,main):
    s=program();s=s[:s.index('    int cases;rd(')]
    i=s.index('H val[1<<K][K]');j=s.index('using namespace Junction;')
    return s[:i]+'}\n'+hpp+'\n'+s[j:]+main
def make():
    tail=r'''
    int cases,band0,short0;rd(&cases,1);rd(&band0,1);rd(&short0,1);
    using namespace Nest;
    for(int i=0;i<h;i++){
        auto st=tick();warm(order[i].data());Nest::solve(band0,short0);Nest::recover();
        L ns=tick()-st;
        printf("%d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld",i,ns,M.intervals,M.checks,M.bridges,M.versions,M.pruned,M.open,M.joins,M.kept,M.one_layer,M.breach);
        printf(" %d %d %d %d %d %d %d %d %d %lld ",M.turns,M.levels,M.pass,M.changes,M.max_shift,M.used_l,M.used_r,M.g,M.e,M.cost);
        show(M.value);
        for(int k=1;k<=n;k++)printf(" %d",made[k]);puts("");fflush(stdout);
    }
}
'''
    s=glue((HERE/'laminar.hpp').read_text(),tail)
    return compile_cpp('triNest',s,('T86',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
FIELDS='index ns intervals checks bridges versions pruned open joins kept outer breach turns levels passed changes max_shift short long g e cost delta'.split()
def query(z,orders,label,band=2,short=3):
    path=D/(label+'.bin')
    binfile(z,orders,[],path)
    with path.open('ab') as f:np.array([band,short],'<i4').tofile(f)
    t,o,e=invoke([BIN/'triNest.exe'],path,timeout=180)
    assert t['exit']==0,(t,e)
    results=[]
    for i,(x,row) in enumerate(zip(orders,o.decode().splitlines(),strict=True)):
        bits=list(map(int,row.split()));p=bits[len(FIELDS):];v=dict(zip(FIELDS,bits[:len(FIELDS)],strict=True))
        assert v['index']==i
        old=sol(z,x);w=sol(z,p);assert w and (w[2]<=z.B)==bool(v['passed'])
        assert w[:3]==(v['g'],v['e'],v['cost']) and tangent(z,old,w)==v['delta']>=0
        b,c=arcs(np.array([x,p]));assert np.sum(b!=c)==v['changes']
        yes=bool(v['passed']) and w[3]>old[3]+1.e-10
        v.update(band=band,limit=short,root=old[3],proposed=w[3],gain=w[3]-old[3] if yes else 0.,order=p if yes else [])
        results.append(v)
    return results,t
def cases_micro(n,g):
    z=SimpleNamespace(n=n,Q=1303*n,p=g.integers(1,10001,n),o=g.integers(0,50001,n),q=g.integers(1,10001,n),
        L=3651,B=10**15,s=g.integers(0,100001,(n,n)),r=g.integers(0,1001,(n,n)),windows=np.array([[0,n-1]]*n))
    a=g.permutation(n);z.edges=a[np.argwhere(np.zeros((n,n),int))]
    return z,a
def test():
    """Enumerate support sets and the actual successor permutation independently of scores."""
    rng=np.random.default_rng(684917227)
    stats=[];seen=set()
    def rotations(n,band,limit):
        # Repeatedly append a triple in increasing order of minimum cut.
        def walk(holes,triples):
            yield tuples0(triples,n)
            for a,b,c in itertools.combinations(holes,3):
                if limit and min(c-b,b-a)>limit:continue
                h=0
                for x,y,z in triples:
                    if a>z:continue
                    if x<a<b<c<y:h+=z-y
                    elif y<a<b<c<z:h-=y-x
                    else:break
                else:
                    if abs(h)<=band:
                        yield from walk([x for x in holes if x>a and x!=b and x!=c],triples+[(a,b,c)])
        yield from walk(list(range(n+1)),[])
    def tuples0(tri,n):
        h=list(range(n+1))
        for a,b,c in tri:h[a]=b;h[b]=c;h[c]=a
        seq=[];x=0
        while h[x]!=n:
            x=h[x]+1;seq.append(x-1);assert len(seq)<=n
        assert len(seq)==n
        return tuple(seq)
    for n in [2,4,5,6,7,8,9,10,11,12]:
        for band,limit in [(n,0),(0,1),(1,3),(2,1)]:
            rows=list(rotations(n,band,limit))
            assert len(set(rows))==len(rows)
            if band==n:
                assert len(rows)==sum(math.comb(n+1,3*k)*math.comb(3*k,k)//(2*k+1) for k in range((n+1)//3+1))
            W=np.array(rows,dtype=int)
            for trial in range(5):
                z,a=cases_micro(n,rng)
                if trial==1:z.edges=a[np.argwhere(np.triu(rng.random((n,n))<.20,1))]
                if trial in [2,3]:
                    for i,x in enumerate(a):z.windows[x]=[rng.integers(i+1),rng.integers(i,n)]
                if trial==3:
                    z.edges=a[np.argwhere(np.triu(rng.random((n,n))<.12,1))]
                    z.o[:]=0
                if trial==4:z.Q=1;z.s[a[:-1],a[1:]]=0
                x=(a+1).tolist();old=sol(z,x)
                if trial in (1,2):z.B=old[2]
                y,t=query(z,[x],'micro',band,limit);v=y[0]
                # Integer tangent used directly on whole permutations.
                U=a[W];idx=np.argsort(U,axis=1)
                ok=np.all((idx>=z.windows[:,0])&(idx<=z.windows[:,1]),axis=1)
                for j,k in z.edges:ok&=idx[:,j]<idx[:,k]
                U=U[ok];O=z.o[U];C=(z.p[U]*(z.L+O.cumsum(axis=1)-O)).sum(axis=1)+z.o@z.q
                G=z.Q+z.s[U[:,:-1],U[:,1:]].sum(axis=1);R=z.r[U[:,:-1],U[:,1:]].sum(axis=1)
                delta=max(tangent(z,old,(int(g),int(r),int(c),0)) for g,r,c in zip(G,R,C))
                assert v['delta']==delta,(n,trial,band,limit,delta,v)
                stats.append(dict(n=n,trial=trial,band=band,limit=limit,total=len(rows),legal=len(U),target=delta,turns=v['turns'],depth=v['levels'],over=1-v['passed'],ns=v['ns'],breach=v['breach']))
    write(HERE/'evidence/t86-small.csv',stats)
    print('micro',len(stats),*[sum(x[k] for x in stats) for k in ['total','legal','over','breach']],max(x['depth'] for x in stats))
def real(label,suite,group,count,band,limit):
    rows=[];best=[];times=[]
    for c in group:
        if memory()<2000:print('drain',memory());break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        spec=dict(sha=h,code=exe_info('triNest')['source_sha'],orders=build.sha(np.array(a,'i4').tobytes()),h=band,l=limit)
        path=D/(label+'_'+c+'.json')
        if not path.exists():
            obs,t=query(z,a,label,band,limit);dump(path,dict(spec=spec,rows=obs,t=t))
        q=json.loads(path.read_text());assert q['spec']==spec
        obs=q['rows'];times.append(dict(case=c,**q['t']))
        for y in obs:
            k,lag,gain=tags[y['index']]
            rows.append(dict(case=c,key=k,lag=lag,target=gain,**{u:v for u,v in y.items() if u!='order'}))
            if y['gain']>1.e-10:best.append(dict(case=c,input_sha=h,source=suite,key=k,score=y['proposed'],gain=y['gain'],order=' '.join(map(str,y['order']))))
        print(c,len(a),round(q['t']['wall'],3),round(max(x['gain'] for x in obs),7),sum(x['turns'] for x in obs),flush=True)
    if not rows:return
    write(HERE/'evidence'/(label+'-time.csv'),times);write(HERE/'evidence'/(label+'-records.csv'),rows)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    print(label,len(rows),len(best),sum(v['delta']>0 for v in rows),
          *[sum(v[k] for v in rows) for k in ['turns','outer','breach','joins','gain']],sum(a['cpu'] for a in times))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true')
    a.add_argument('--suite');a.add_argument('--label',default='t86');a.add_argument('--dev',default='0,1,2,3');a.add_argument('--count',type=int,default=1000)
    a.add_argument('--band',type=int,default=2);a.add_argument('--limit',type=int,default=3);a.add_argument('--cases')
    p=a.parse_args()
    if p.make:make()
    if p.test:test()
    if p.suite:real(p.label,p.suite,p.cases.split(',') if p.cases else dev(*map(int,p.dev.split(','))),p.count,p.band,p.limit)
