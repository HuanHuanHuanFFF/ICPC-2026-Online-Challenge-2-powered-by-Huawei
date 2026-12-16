"""Two exceptional jobs. Emit dual cuts that a separate Python implementation can verify."""
from sweep import *
import j10
DUO=WORK/'grid'
def compiler():
    src=al().split('int main(){')[0]+'\n'+sweep_code()+'\nnamespace Sweep{\n'+(HERE/'grid.hpp').read_text()+r'''
}
int main(){
    read();cheap.c=1LL<<62;construct(0.);
    Sweep::Twin::run(cpu()+atof(getenv("GRID_LIFE")));
}
'''
    p=build.SRC/'twins.cpp';p.write_bytes(src.encode())
    build.compile_solver('twins',p,build.PARENTS['AL262'])
def getdata(f,n,seed):
    raw=make_text(f,n,seed).decode().splitlines()
    win=[list(map(int,s.split())) for s in raw[-n:]]
    longest=sorted(range(n),key=lambda i:(win[i][1]-win[i][0],i),reverse=True)
    for t,i in enumerate(longest[:2]):
        j=1 if f=='dual' else 2
        line=raw[i+1].split();h=50001 if j==1 else 10000;v=int(line[j])
        line[j]=str((v+int(h*(.51 if t==0 else .33))-(j==2))%h+(j==2))
        raw[i+1]=' '.join(line)
    return ('\n'.join(raw)+'\n').encode()
def trialcase(data,life=1.5):
    t=time.perf_counter()
    proc=subprocess.Popen([str(BIN/'twins.exe')],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=PRIO,
        env=dict(os.environ,GRID_LIFE=str(life)))
    try:out,err=proc.communicate(data,timeout=life+12)
    except subprocess.TimeoutExpired:proc.kill();proc.communicate();raise
    cpu,ws=telemetry(proc);wall=time.perf_counter()-t
    if proc.returncode:raise ValueError((proc.returncode,err[:240]))
    if out.strip()==b'refuse':return None
    out=out.replace(b'\r\n',b'\n')
    line=out.splitlines()
    x,y,m,k,g=map(int,line[0].split())
    cuts,updates,lb,cost0,missing=map(int,line[-2].split()[1:-1])
    order=list(map(int,line[-1].split()))
    assert len(line)==cuts+m+3 and (lb==cost0)==(not missing)
    return dict(x=x,y=y,m=m,K=k,grid=g,cuts=cuts,changed=updates,lower=lb,upper=cost0,missing=missing,
                seconds=float(line[-2].split()[-1]),wall=wall,cpu=cpu,peak_ws=ws,order=order),out
def mini_cases(count):
    r=random.Random(257497)
    for v in range(count):
        n=r.randrange(5,9);p=r.randrange(2,7)
        factors=[(r.randrange(0,25),p) for i in range(n)]
        for i in r.sample(range(n),2):factors[i]=(r.randrange(0,25),p+1+r.randrange(0,8))
        bounds=[(0,n-1)]*n
        if v%3:
            bounds=[(r.randint(0,max(i-1,0)),r.randint(min(i+1,n-1),n-1)) for i in range(n)]
            if v%3==2:
                i=r.randrange(n);bounds[i]=(i,i);factors[i]=(r.randrange(20),r.randrange(1,10))
        edges=[]
        if v%5==0:
            edges=[(i,j) for i in range(n) for j in range(i+1,n) if r.random()<.14]
        yield factors,bounds,edges
def small(count):
    from conflict import miniature
    stats=collections.Counter()
    for op,bounds,edges in mini_cases(count):
        raw=miniature(op,bounds,edges);n=len(op)
        res=trialcase(raw)
        stats['sample']+=1
        if not res:stats['not-two']+=1;continue
        r,stream=res
        best=10**15
        for p in itertools.permutations(range(n)):
            stats['perms']+=1
            if any(not (bounds[x][0]<=i<=bounds[x][1]) for i,x in enumerate(p)):continue
            if any(p.index(x)>p.index(y) for x,y in edges):continue
            best=min(best,j10.cost(p,op))
        assert r['lower']<=best<=r['upper'],(op,bounds,edges,r,best)
        assert edges or best==r['upper']==r['lower'],(op,bounds,edges,r,best)
        stats['exact']+=r['lower']==r['upper'];stats['closed']+=r['upper']==best
        stats['cuts']+=r['cuts'];stats['positions']+=r['grid']
    print(dict(stats),flush=True)
def suite(count):
    for case,f,n,seed in case_specs(count):yield case.replace('aff','duo'),f,n,seed
def scan(count,life):
    DUO.mkdir(parents=True,exist_ok=True)
    for name,f,n,seed in suite(count):
        data=getdata(f,n,seed);out=DUO/(name+'.json');cfile=DUO/(name+'.z')
        if not out.exists():
            q=trialcase(data,life)
            if q is None:print(name,'refused',flush=True);continue
            d,stream=q
            cfile.write_bytes(zlib.compress(stream,6))
            dump(out,dict(case=name,kind=f,n=n,seed=seed,source=sha(build.SRC/'twins.cpp'),certificate=sha(cfile),
                     preliminary=build.sha(data),exe=sha(BIN/'twins.exe'),cutoff=life,**d))
        r=json.loads(out.read_text())
        print(name,*(r[k] for k in ['grid','cuts','changed','seconds','missing']),r['upper']-r['lower'],flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--scan',type=int)
    p.add_argument('--small',type=int);p.add_argument('--sec',type=float,default=1.5)
    a=p.parse_args()
    if a.make:compiler()
    if a.scan:scan(a.scan,a.sec)
    if a.small:small(a.small)
