"""R23 exact reference solver for the fully affine case, never a standalone submission."""
from sweep import *
import j10
DIR=WORK/'conflict'
def body():
    s=sweep_code()
    s=one(s,'void run(double end){', (HERE/'conflict.hpp').read_text()+'\nvoid run(double end){')
    return one(s,'if(ok&&feasible)return;', 'if(ok&&feasible)return;if(!z&&!ok)RankCut::run(end,B);')
def production_test():
    from release import production
    lab=production('V202').decode()
    src=one(lab,sweep_code(),body())
    f=build.SRC/'plain-cut.cpp';f.write_bytes(src.encode())
    build.compile_solver('R23-raw',f,build.PARENTS['AL262'])
def driver():
    src=al().split('int main(){')[0]+'\n'+body()+r'''
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    if(!Sweep::RankCut::check(cheap)){puts("no legal start");return 2;}
    if(!rankdriver(cpu()+atof(getenv("CONFLICT_SECONDS"))))return 1;
    using namespace Sweep::RankCut;
    printf("%lld %lld %d %d %d %d %d %.6f\n",cheap.c,first,nodes,ways,dive,leaves,int(timeout),cpu());
    for(int j=1;j<=n;j++)printf("%d%c",cheap.a[j],j==n?'\n':' ');
}
'''
    ins=r'''bool rankdriver(double end){
    using namespace Sweep;
    prepare();
    if(!num)return true;
    vector<int> witness;
    if(!field(0,witness)){puts("refused");return false;}
    for(int j=1;j<=num;j++)column(j,num+1,0);
    for(int i=1;i<=num;i++)augment(i);
    RankCut::run(end,-1);
    return true;
}
'''
    src=one(src,'int main(){',ins+'int main(){')
    f=build.SRC/'r23.cpp';f.write_bytes(src.encode())
    build.compile_solver('r23',f,build.PARENTS['AL262'])
def solve(data,sec=2.):
    pr=subprocess.run([str(BIN/'r23.exe')],input=data,timeout=sec+5,capture_output=True,creationflags=PRIO,
        env=dict(os.environ,CONFLICT_SECONDS=str(sec)))
    if pr.returncode==1 and pr.stdout.strip()==b'refused':return None
    if pr.returncode:raise ValueError((pr.returncode,pr.stdout[:100],pr.stderr[:400]))
    a,q=pr.stdout.decode().splitlines()
    h=a.split()
    z=dict(zip('optimum lower nodes splits depth leaves timeout'.split(),map(int,h[:-1])))
    return dict(z,time=float(h[-1]),order=list(map(int,q.split())))
def miniature(op,bounds,edges):
    n=len(op)
    return ('\n'.join([f'{n} 1 {10**12}']+[f'1 {o} {p} 1' for o,p in op]+[' '.join(['0']*n)]*(2*n)+[str(len(edges))]+
        [f'{i+1} {j+1}' for i,j in edges]+[f'{i+1} {j+1}' for i,j in bounds])+'\n').encode()
def small_tests(count):
    r=random.Random(97969)
    yield [(1,1),(0,3),(0,3),(4,1),(1,1),(7,6),(1,1)],[(0,4),(1,1),(2,6),(3,3),(2,5),(0,5),(4,6)],[(5,2)]
    for it in range(count):
        n=r.choice([3,4,5,6,6,7,7,8])
        perm=r.sample(range(n),n);rank={i:perm.index(i) for i in perm}
        bounds=[(r.randrange(rank[i]+1),r.randrange(rank[i],n)) for i in perm]
        bounds=[bounds[rank[x]] for x in range(n)]
        if it%3==0:bounds=[(0,n-1)]*n
        op=[]
        for l,h in bounds:
            a=r.randrange(1,11)
            op.append((r.randrange(24),r.randrange(1,15)) if l==h else (24-2*a,a) if it&1 else (a,5))
        edges=[(x,y) for x,y in itertools.combinations(perm,2) if r.random()<.32]
        yield op,bounds,edges
def small(count):
    totals=collections.Counter()
    for op,bounds,edges in small_tests(count):
        n=len(op)
        ans=solve(miniature(op,bounds,edges))
        if not ans:raise AssertionError((op,bounds,edges))
        best=10**18
        for q in itertools.permutations(range(n)):
            totals['perms']+=1
            if any(not (bounds[v][0]<=i<=bounds[v][1]) for i,v in enumerate(q)):continue
            if any(q.index(i)>q.index(j) for i,j in edges):continue
            best=min(best,j10.cost(q,op));totals['legal']+=1
        order=[u-1 for u in ans['order']]
        assert ans['timeout']==0 and ans['optimum']==best==j10.cost(order,op),(op,bounds,edges,ans,best)
        assert all(bounds[v][0]<=i<=bounds[v][1] for i,v in enumerate(order))
        assert all(order.index(i)<order.index(j) for i,j in edges)
        totals['count']+=1;totals['deep']+=ans['nodes']>1;totals['splits']+=ans['splits']
        totals['maxdepth']=max(totals['maxdepth'],ans['depth'])
        if totals['count']==1:print('J10',ans,flush=True)
    print(dict(totals))
def generate(f,n,seed,k):
    data=make_text(f,n,seed).decode().splitlines()
    window=[list(map(int,x.split())) for x in data[-n:]]
    tasks=[list(map(int,x.split())) for x in data[1:n+1]]
    rr=random.Random(seed*1019+k)
    # Recover the generator's window witness. It is never passed to the tested solvers.
    pi=np.random.default_rng(seed).permutation(n)
    assert all(window[j][0]<=i+1<=window[j][1] for i,j in enumerate(pi))
    assert int(data[-n-1])==0
    pairs=[]
    for i in range(n):
        a=pi[i]
        if window[a][0]==window[a][1]:continue
        for j in range(i+2,min(i+90,n)):
            b=pi[j]
            if window[b][0]>=window[a][1] or window[b][0]==window[b][1]:continue
            if tasks[a][1]*tasks[b][2]<=tasks[a][2]*tasks[b][1]:continue
            pairs.append((int(a+1),int(b+1)))
    edges=rr.sample(pairs,k)
    data[-n-1:-n]=[str(len(edges))]+[f'{i} {j}' for i,j in edges]
    return ('\n'.join(data)+'\n').encode()
def scan(sec,start,end):
    DIR.mkdir(parents=True,exist_ok=True)
    for i in range(start,end):
        f=['uniform','rail','pins'][i%3]
        n=[443,500,472][i%3];k=[1,2,4,7,12,20][i//3%6]
        seed=17113837+509*i
        name=f'conf{i}-{f}{k}'
        blob=generate(f,n,seed,k)
        meta=DIR/(name+'.json')
        if not meta.exists():
            ans=solve(blob,sec)
            if ans is None:raise ValueError(name)
            raw=b' '.join(blob.split(b'\n')[0].split()[:2]+[str(ans['optimum']).encode()])+b'\n'+blob.split(b'\n',1)[1]
            p=casefile(name);p.write_bytes(raw)
            z=bench.parse(p)
            v=bench.inspect(z,' '.join(map(str,ans['order'])))
            assert v['status']=='ok' and v['cost']==ans['optimum']
            dump(meta,dict(case=name,f=f,n=n,seed=seed,k=k,input_sha=sha(p),seconds=sec,**ans))
        a=json.loads(meta.read_text())
        print(name,*(a[j] for j in ('timeout','time','nodes','splits','depth','leaves')),a['optimum']-a['lower'],flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--small',type=int);p.add_argument('--lab',action='store_true')
    p.add_argument('--scan',type=int);p.add_argument('--start',type=int,default=0);p.add_argument('--seconds',type=float,default=2.)
    a=p.parse_args()
    if a.make:driver()
    if a.lab:production_test()
    if a.small:small(a.small)
    if a.scan:scan(a.seconds,a.start,a.scan)
