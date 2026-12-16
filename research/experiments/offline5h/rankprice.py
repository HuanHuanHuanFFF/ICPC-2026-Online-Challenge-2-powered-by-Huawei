"""Lagrange coordinate exploration in the fully affine projection; dump verifiable dual certificates."""
from conflict import *
from cut_archive import WIT
PRICED=WORK/'rankprice'
def injected():
    src=body()
    src=one(src,'void run(double stop,I cutoff){',(HERE/'rankprice.hpp').read_text()+'\nvoid run(double stop,I cutoff){')
    return one(src,'    z->search(0);',r'''    Price::run(*z,6);
    using namespace Price;
    printf("%lld %lld %lld %lld %d %d %d %lld %lld %d %d %.6f\n",cheap.c,initial,lower,peak,updates,sweeps,valid,zero,firstCheck,m,int(edges.size()),cpu());
    for(int i=1;i<=m;i++)printf("%d %d %lld %lld %lld %d %d\n",id[i],slot[i],h[id[i]],z->U[i],z->V0[i],z->col[i],z->pos[i]);
    for(auto e:edges)printf("%d %d %lld\n",e.x,e.y,e.val);''')
def compile_lab():
    main=r'''
void probe(){
    using namespace Sweep;
    prepare();
    if(!num){puts("pinned");return;}
    vector<int> witness;
    if(!field(0,witness)){puts("refused");return;}
    for(int j=1;j<=num;j++)column(j,num+1,0);
    for(int i=1;i<=num;i++)augment(i);
    RankCut::run(cpu()+5,-1);
    for(int i=1;i<=n;i++)printf("%d%c",cheap.a[i],i==n?'\n':' ');
}
int main(){read();cheap.c=1LL<<62;construct(0.);probe();}
'''
    src=al().split('int main(){')[0]+'\n'+injected()+'\n'+main
    p=build.SRC/'r25.cpp'
    p.write_bytes(src.encode())
    build.compile_solver('r25',p,build.PARENTS['AL262'])
def query(raw):
    pr=subprocess.run([str(BIN/'r25.exe')],input=raw,timeout=12,capture_output=True,creationflags=PRIO)
    if pr.returncode:raise RuntimeError((pr.returncode,pr.stderr[:400]))
    return pr.stdout.decode()
def verify(raw,data):
    name=PRICED/'temp.in';name.write_bytes(raw)
    z=bench.parse(name);pred,lo,hi=closure(z)
    pins={lo[i]:i for i in range(z.n) if lo[i]==hi[i]}
    if data.startswith('pinned'):
        assert len(pins)==z.n
        return None
    t,*rest=data.strip().splitlines()
    stats=dict(zip('upper initial lower peak updates sweeps valid zero start m count'.split(),map(int,t.split()[:-1])))
    stats['secs']=float(t.split()[-1]);m=stats['m']
    assert stats['initial']<=stats['lower']==stats['peak']<=stats['upper']
    assert len(rest)==m+stats['count']+1
    rows=np.array([list(map(int,s.split())) for s in rest[:m]],dtype=np.int64)
    nodes,slot,h,u,v,col,pos=rows.T
    a=nodes-1;j=slot-1;c=col-1;p=pos-1
    assert set(a)==set(range(z.n))-set(pins.values()) and sorted(c)==list(range(m)) and np.all(c[p]==np.arange(m))
    assert sorted(j)==list(j) and set(j)==set(range(z.n))-set(pins)
    L=np.array([sum(int(z.o[x]) for k,x in pins.items() if k<b) for b in j],dtype=np.int64)
    R=np.array([sum(int(z.p[x]) for k,x in pins.items() if k>b) for b in j],dtype=np.int64)
    A=h[:,None]*np.arange(m-1,-1,-1)+z.p[a,None]*L+z.o[a,None]*R
    for i,x in enumerate(a):
        for k in range(i):
            y=a[k]
            if x not in pred[y] and y not in pred[x]:assert h[i]-h[k]==z.o[x]*z.p[y]-z.o[y]*z.p[x]
    off=0;cost=A.copy();lam=[]
    for line in rest[m:-1]:
        x,y,w=map(int,line.split());x-=1;y-=1
        assert w>=0 and a[x] in pred[a[y]]
        lam.append((x,y,w))
        off+=w
        cost[x]+=w*np.arange(1,m+1);cost[y]-=w*np.arange(1,m+1)
    allowed=(np.array(lo)[a,None]<=j)&(j<=np.array(hi)[a,None])
    red=cost-u[:,None]-v
    assert np.all(red[allowed]>=0) and np.all(red[c,np.arange(m)]==0) and np.all(allowed[c,np.arange(m)])
    order=np.array(list(map(int,rest[-1].split())))-1
    r=bench.inspect(z,rest[-1])
    assert r['status'] in ['ok','budget'] and r['cost']==stats['upper']
    loc=np.argsort(order)
    assert all(loc[x]==k for k,x in pins.items())
    ii=np.searchsorted(j,loc[a])
    assert stats['zero']+sum(A[np.arange(m),ii])==stats['upper']
    assert stats['lower']==stats['zero']+off+sum(u)+sum(v)
    stats['lag']=int(sum(w*(ii[y]-ii[x]-1) for x,y,w in lam))
    stats['regret']=int(sum(red[np.arange(m),ii]));stats['active']=sum(w>0 for x,y,w in lam)
    assert stats['lag']+stats['regret']==stats['upper']-stats['lower']
    stats['B']=z.B
    return stats
def small_run(count):
    q=collections.Counter()
    for op,bounds,edges in small_tests(count):
        raw=miniature(op,bounds,edges);s=verify(raw,query(raw));q['n']+=1
        if s is None:continue
        best=10**18
        for order in itertools.permutations(range(len(op))):
            if any(not (bounds[v][0]<=i<=bounds[v][1]) for i,v in enumerate(order)):continue
            if any(order.index(i)>order.index(j) for i,j in edges):continue
            best=min(best,j10.cost(order,op))
        assert s['lower']<=best<=s['upper'],(op,bounds,edges,s,best)
        q['active']+=s['active']>0;q['exact']+=s['lower']==best;q['reached']+=s['upper']==best;q['nonempty']+=1
    print(dict(q),flush=True)
def scan_set(save=None):
    stats=[]
    for x in map(json.loads,WIT.read_text().splitlines()):
        name=x['case'];raw=casefile(name).read_bytes()
        data=query(raw)
        p=PRICED/(name+'.txt')
        p.write_text(data,encoding='ascii',newline='\n')
        s=verify(raw,data);stats.append(dict(case=name,**s))
        print(name,*(s[k] for k in ['secs','updates','active','lag','regret']),s['lower']-s['initial'],s['upper']-s['B'],flush=True)
        if not x['timeout']:assert s['lower']<=x['optimum']<=s['upper']
    if save:table(save,stats)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--small',type=int)
    p.add_argument('--scan',action='store_true');p.add_argument('--save',type=Path)
    a=p.parse_args()
    PRICED.mkdir(parents=True,exist_ok=True)
    if a.make:compile_lab()
    if a.scan:scan_set(a.save)
    if a.small:small_run(a.small)
