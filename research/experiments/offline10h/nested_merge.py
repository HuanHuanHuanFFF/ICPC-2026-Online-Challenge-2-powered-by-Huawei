"""T87. Single top-level interleaving is now replaced by a sequence of them,
with a compiled nesting language at each interior run."""
from laminar import *
import functools
D2=WORK/'nested_merge';D2.mkdir(exist_ok=True)
def build2():
    tail=r'''
    int cases,band0,short0;rd(&cases,1);rd(&band0,1);rd(&short0,1);
    for(int i=0;i<h;i++){
        auto st=tick();warm(order[i].data());Nest::solve(band0,short0);Nest::recover();
        auto mid=tick();Strand::solve();auto &q=Strand::Z;
        printf("%d %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %d %d %d %lld ",i,mid-st,tick()-mid,q.states,q.starts,q.changes,q.saved,q.tries,q.hit,q.better,q.finals,q.last,q.d1,q.r1,q.c1);
        Nest::show(q.before);putchar(' ');Nest::show(q.after);
        for(int k=1;k<=n;k++)printf(" %d",Nest::made[k]);puts("");fflush(stdout);
    }
}
'''
    s=glue((HERE/'laminar.hpp').read_text()+'\n'+(HERE/'nested_merge.hpp').read_text(),tail)
    return compile_cpp('nested_merge',s,('T87',build.sha(s.encode())),['-O3','-std=gnu++23','-march=native'])
FIELDS2='index prep solve states starts changes saved tries hit better finals last g e cost before after'.split()
def ask(z,orders,label,band,limit):
    path=D2/(label+'.bin');binfile(z,orders,[],path)
    with path.open('ab') as f:np.array([band,limit],'<i4').tofile(f)
    t,o,e=invoke([BIN/'nested_merge.exe'],path,timeout=360)
    assert t['exit']==0,(t,e)
    out=[]
    for i,(x,row) in enumerate(zip(orders,o.decode().splitlines(),strict=True)):
        bits=list(map(int,row.split()));p=bits[len(FIELDS2):];v=dict(zip(FIELDS2,bits[:len(FIELDS2)],strict=True))
        assert v['index']==i
        old=sol(z,x);w=sol(z,p);assert w and w[:3]==(v['g'],v['e'],v['cost'])
        assert tangent(z,old,w)==v['after']>=v['before']>=0
        b,c=arcs(np.array([x,p]));assert np.sum(b!=c)==v['changes']
        pos={u:k for k,u in enumerate(x)}
        info=decompose(tuple(pos[u] for u in p))
        assert info and info[1]<=band and (not limit or info[2]<=limit),(info,v,x,p)
        yes=w[2]<=z.B and w[3]>old[3]+1.e-10
        v.update(band=band,limit=limit,outer=info[0],shift=info[1],short=info[2],inner=info[3],largest=info[4],
            passed=int(w[2]<=z.B),root=old[3],proposed=w[3],gain=w[3]-old[3] if yes else 0.,order=p if yes else [])
        out.append(v)
    return out,t
def decompose(order):
    """Directly inspect the permutation of heads, with root cuts numbered 0..n."""
    n=len(order)
    nxt=[None]*(n+1)
    for a,b in zip([-1]+list(order),list(order)+[n]):nxt[a+1]=b
    seen=set();groups=[]
    for i in range(n+1):
        if nxt[i]==i or i in seen:continue
        cycle=[];j=i
        while j not in seen:cycle.append(j);seen.add(j);j=nxt[j]
        u=sorted(cycle);d=len(u);k=d//2
        if d%2==0 or any(nxt[x]!=u[(l+k)%d] for l,x in enumerate(u)):return
        groups.append(u)
    # Every nested component must occupy only one gap of each ancestor.
    shift=width=top=inside=0
    for i,r in enumerate(groups):
        h=0;outer=True
        for a in groups[:i]:
            if r[0]>a[-1]:continue
            j=sum(x<r[0] for x in a)-1
            if not (0<=j<len(a)-1 and r[-1]<a[j+1]):return
            outer=False
            k=len(a)//2
            if j<k:h+=a[k+j+1]-a[k]
            else:h-=a[k]-a[j-k]
        if outer:top+=1
        else:
            if len(r)!=3:return
            inside+=1;shift=max(shift,abs(h));width=max(width,min(r[1]-r[0],r[2]-r[1]))
    return top,shift,width,inside,max(map(len,groups),default=0)
def complete(n):
    @functools.lru_cache(None)
    def f(m):
        if not m:return 1
        def power(s,b):
            if not b:return int(s==0)
            return sum(f(q)*power(s-q,b-1) for q in range(s+1))
        power=functools.lru_cache(None)(power)
        return sum(power(m-d,d) for d in range(1,m+1,2))
    return f(n+1)
def test2():
    g=np.random.default_rng(6610491);stats=[]
    for n in range(2,10):
        pool=[]
        for u in itertools.permutations(range(n)):
            info=decompose(u)
            if info is not None:pool.append((u,info))
        # A strictly nested cycle of size 5 needs 3+5=8 active corners.
        if n<=6:assert len(pool)==complete(n)
        for band,limit in [(n,0),(0,1),(1,3),(2,1)]:
            W=np.array([u for u,t in pool if t[1]<=band and (not limit or t[2]<=limit)],int)
            for trial in range(8):
                z,a=cases_micro(n,g)
                if trial&1:z.edges=a[np.argwhere(np.triu(g.random((n,n))<.16,1))]
                if trial&2:
                    for i,x in enumerate(a):z.windows[x]=[g.integers(i+1),g.integers(i,n)]
                if trial==5:z.o[:]=0
                if trial==7:z.Q=1;z.s[a[:-1],a[1:]]=0
                x=(a+1).tolist();old=sol(z,x)
                if trial&4:z.B=old[2]
                y,t=ask(z,[x],'micro',band,limit);v=y[0]
                U=a[W];idx=np.argsort(U,axis=1)
                ok=np.all((idx>=z.windows[:,0])&(idx<=z.windows[:,1]),axis=1)
                for j,k in z.edges:ok&=idx[:,j]<idx[:,k]
                U=U[ok];O=z.o[U];C=(z.p[U]*(z.L+O.cumsum(axis=1)-O)).sum(axis=1)+z.o@z.q
                G=z.Q+z.s[U[:,:-1],U[:,1:]].sum(axis=1);R=z.r[U[:,:-1],U[:,1:]].sum(axis=1)
                delta=max(tangent(z,old,(int(gain),int(r),int(c),0)) for gain,r,c in zip(G,R,C))
                assert v['after']==delta,(n,trial,band,limit,delta,v)
                stats.append(dict(n=n,trial=trial,band=band,limit=limit,total=len(W),legal=len(U),target=delta,inner=v['inner'],outer=v['outer'],over=1-v['passed'],after=v['solve'],added=int(delta>v['before'])))
    write(HERE/'evidence/t87-small.csv',stats)
    print('micro',len(stats),*[sum(x[k] for x in stats) for k in ['total','legal','over','inner','added']],max(x['outer'] for x in stats))
def run2(label,suite,group,count,band,limit):
    rows=[];best=[];times=[]
    for c in group:
        if memory()<2000:print('drain',memory());break
        z,h,a,tags=triad.subset(c,suite,count)
        if not a:continue
        spec=dict(sha=h,code=exe_info('nested_merge')['source_sha'],orders=build.sha(np.array(a,'i4').tobytes()),h=band,l=limit)
        path=D2/(label+'_'+c+'.json')
        if not path.exists():
            obs,t=ask(z,a,label,band,limit);dump(path,dict(spec=spec,rows=obs,t=t))
        q=json.loads(path.read_text());assert q['spec']==spec
        obs=q['rows'];times.append(dict(case=c,**q['t']))
        for y in obs:
            k,lag,gain=tags[y['index']]
            rows.append(dict(case=c,key=k,lag=lag,target=gain,**{u:v for u,v in y.items() if u!='order'}))
            if y['gain']>1.e-10:best.append(dict(case=c,input_sha=h,source=suite,key=k,score=y['proposed'],gain=y['gain'],order=' '.join(map(str,y['order']))))
        print(c,len(a),round(q['t']['wall'],3),round(max(x['gain'] for x in obs),7),sum(x['after']>x['before'] for x in obs),flush=True)
    if not rows:return
    write(HERE/'evidence'/(label+'-time.csv'),times);write(HERE/'evidence'/(label+'-records.csv'),rows)
    if best:write(HERE/'evidence'/(label+'-winners.csv'),best)
    print(label,len(rows),len(best),sum(v['after']>0 for v in rows),sum(v['after']>v['before'] for v in rows),
        *[sum(v[k] for v in rows) for k in ['outer','inner','tries','gain']],sum(a['cpu'] for a in times))
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true')
    a.add_argument('--suite');a.add_argument('--label',default='t87');a.add_argument('--dev',default='0,1,2,3');a.add_argument('--count',type=int,default=1000)
    a.add_argument('--band',type=int,default=2);a.add_argument('--limit',type=int,default=3);a.add_argument('--cases')
    p=a.parse_args()
    if p.make:build2()
    if p.test:test2()
    if p.suite:run2(p.label,p.suite,p.cases.split(',') if p.cases else dev(*map(int,p.dev.split(','))),p.count,p.band,p.limit)
