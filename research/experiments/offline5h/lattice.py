"""Offline exact extension. A cut in each direction defines an entire path-DP cost layer."""
from twins import *
LAT=WORK/'lattice'
def compiler_lattice():
    src=al().split('int main(){')[0]+'\n'+sweep_code()+'\nnamespace Sweep{\n'+(HERE/'lattice.hpp').read_text()+r'''
}
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    Sweep::Lattice::run(atoi(getenv("LAT_K")),atof(getenv("LAT_SEC")));
}
'''
    p=build.SRC/'lat.cpp';p.write_bytes(src.encode())
    build.compile_solver('lat',p,build.PARENTS['AL262'])
def operate(data,k,sec,program='lat'):
    begin=time.perf_counter()
    proc=subprocess.Popen([str(BIN/(program+'.exe'))],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,
        creationflags=PRIO,env=dict(os.environ,LAT_K=str(k),LAT_SEC=str(sec)))
    try:out,err=proc.communicate(data,timeout=sec+15)
    except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
    if proc.returncode:raise RuntimeError((proc.returncode,err[:350]))
    cpu,rss=telemetry(proc);wall=time.perf_counter()-begin
    lines=out.decode().strip().splitlines()
    if lines[0]=='skip':return None
    m,r,K,tries,*marked=map(int,lines[0].split()[1:]);assert len(marked)==r
    core=[list(map(int,t.split())) for t in lines[1:m+1]]
    cuts=[list(map(int,t.split()[1:]))for t in lines[m+1:-2]]
    qty,pieces,nodes,tests,lb,ub,complete=map(int,lines[-2].split()[1:-1])
    assert qty==len(cuts) and all(len(q)==m+2 for q in cuts) and lb==max(t[1] for t in cuts)<=ub
    return dict(m=m,r=r,K=K,tries=tries,marked=marked,core=core,cuts=cuts,qty=qty,pieces=pieces,nodes=nodes,
        tests=tests,peak=lb,upper=ub,complete=complete,seconds=float(lines[-2].split()[-1]),cpu=cpu,wall=wall,peak_ws=rss,
        order=list(map(int,lines[-1].split())))
def small_lattice(count):
    from conflict import miniature
    stats=collections.Counter();g=random.Random(38456452)
    for i in range(count):
        n=g.randint(6,8);r=g.randint(3,min(n-3,5));p=g.randint(3,10)
        f=[(g.randint(0,18),p) for j in range(n)]
        for j in g.sample(range(n),r):f[j]=(g.randint(0,18),p+g.randint(1,8))
        bounds=[(0,n-1)]*n
        if i%2:bounds=[(g.randint(0,max(0,j-1)),g.randint(min(n-1,j+1),n-1))for j in range(n)]
        edges=[(x,y)for x,y in itertools.combinations(range(n),2) if i%5==0 and g.random()<.11]
        val=operate(miniature(f,bounds,edges),r,3);stats['inputs']+=1
        if not val:stats['skip']+=1;continue
        best=10**18
        for seq in itertools.permutations(range(n)):
            stats['perms']+=1
            if any(not bounds[x][0]<=k<=bounds[x][1] for k,x in enumerate(seq)):continue
            if any(seq.index(x)>seq.index(y)for x,y in edges):continue
            best=min(best,j10.cost(seq,f));stats['legal']+=1
        assert val['peak']<=best<=val['upper'] and (not val['complete'] or best==val['upper'])
        stats['proof']+=val['complete'];stats['strict_bundle']+=bool(val['complete'] and val['peak']<val['upper'])
        stats['cuts']+=val['qty'];stats['r'+str(val['r'])]+=1
    print('small',dict(stats),flush=True)
def many_data(n,f,k,seed):
    lines=make_text(f,n,seed).decode().splitlines()
    W=[list(map(int,z.split())) for z in lines[-n:]]
    g=random.Random(731931+seed)
    for x in g.sample([i for i,(a,b) in enumerate(W) if b-a>=40],k):
        A=lines[x+1].split();A[1:3]=[str(g.randint(0,50000)),str(g.randint(1,10000))]
        lines[x+1]=' '.join(A)
    return ('\n'.join(lines)+'\n').encode()
def tasks():
    for k in range(3,7):
        for i,f in enumerate(['uniform','rail','pins','dual','dag','shards']):
            yield f'lat{k}-{f}',[391,476,432,499,363,448][(k+i)%6],f,k,468108889+98443*k+3833*i
def scan(sec,count):
    LAT.mkdir(parents=True,exist_ok=True)
    for name,n,f,k,seed in list(tasks())[:count]:
        dest=LAT/(name+'.json')
        if not dest.exists():
            data=many_data(n,f,k,seed);res=operate(data,k,sec)
            if not res:print(name,'skipped',flush=True);continue
            dump(dest,dict(case=name,n=n,kind=f,nominal=k,seed=seed,source=sha(build.SRC/'lat.cpp'),exe=sha(BIN/'lat.exe'),cutoff=sec,
                input_sha=build.sha(data),**res))
        r=json.loads(dest.read_text())
        print(name,'r',r['r'],'exact',r['complete'],'steps',r['qty'],'nodes',r['nodes'],'extra',r['upper']-r['peak'],'sec',r['seconds'],flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--small',type=int);p.add_argument('--scan',type=int)
    p.add_argument('--seconds',type=float,default=5)
    a=p.parse_args()
    if a.make:compiler_lattice()
    if a.scan:scan(a.seconds,a.scan)
    if a.small:small_lattice(a.small)
