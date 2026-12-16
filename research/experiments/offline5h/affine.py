"""Generate and certify exact-budget instances without passing a witness to any solver."""
from trial import *
import itertools
AFF=WORK/'affine'
FAMILIES=['uniform','rail','pins','dag','dual','shards']
def mkdriver():
    s=al().split('int main(){')[0]+'\n'+(HERE/'affine.hpp').read_text()+'\n'+(HERE/'affine_driver.cpp').read_text()
    p=build.SRC/'affine-driver.cpp'
    p.write_bytes(s.encode())
    build.compile_solver('affine-driver',p,build.PARENTS['AL262'])
def case_specs(count):
    for i in range(count):
        for j,f in enumerate(FAMILIES):
            n=[440,489,500,418,466,454][(j+2*i)%6]
            yield (f'aff{i}-{f}{n}',f,n,112358521+100021*i+3579*j)
def make_text(f,n,seed):
    r=np.random.default_rng(seed);ids=r.permutation(n);ii=np.arange(n);rev=np.argsort(ids)
    o=r.integers(0,50001,n);p=r.integers(1,10001,n);q=r.integers(1,10001,n)
    Q=r.integers(3,101,n)
    left=r.integers(1,max(2,n//3),n);right=r.integers(1,max(2,n//3),n)
    left[r.random(n)<.31]=0;right[r.random(n)<.29]=0
    lo=np.maximum(ii-left,0);hi=np.minimum(ii+right,n-1)
    pin=r.random(n)<.19
    if f=='uniform':
        p[:]=6727
    elif f=='rail':
        o[:]=4500+4*p
    elif f=='dual':
        o[:]=17211
    elif f=='pins':
        o[~pin]=48500-4*p[~pin];lo[pin]=hi[pin]=ii[pin]
    elif f=='dag':
        p[:]=4243
    elif f=='shards':
        width=max(3,n//3)
        g=ii//width;lo=np.maximum(lo,g*width);hi=np.minimum(hi,(g+1)*width-1)
        for j in range(max(g)+1):
            active=(g==j)&~pin
            o[active]=((3500+411*j)+(2+j%3)*p[active])
        lo[pin]=hi[pin]=ii[pin]
    elif f=='unrestricted':pass
    else:raise ValueError(f)
    edges=set()
    if f=='dag':
        for _ in range(2*n):
            i,j=sorted(r.choice(n,size=2,replace=False))
            if o[i]<o[j]:edges.add((int(ids[i]+1),int(ids[j]+1)))
    L=int(r.integers(11,190000))
    lines=[f'{n} {L} {10**15}']
    lines.extend(f'{Q[i]} {o[i]} {p[i]} {q[i]}' for i in rev)
    for u in [101,1001]:
        a=r.integers(0,u,(n,n));np.fill_diagonal(a,0)
        fmt=[str(i) if u==101 else ('%.3f'%(i/1000)) for i in range(u)]
        lines.extend(' '.join(map(fmt.__getitem__,row.tolist())) for row in a)
    lines.append(str(len(edges)));lines.extend('%d %d'%e for e in sorted(edges))
    lines.extend(f'{lo[i]+1} {hi[i]+1}' for i in rev)
    return ('\n'.join(lines)+'\n').encode()
def call(data):
    p=subprocess.run([str(BIN/'affine-driver.exe')],input=data,capture_output=True,creationflags=PRIO,timeout=5)
    if p.returncode:raise RuntimeError((p.returncode,p.stderr[:400]))
    lines=p.stdout.decode().splitlines()
    if lines[0]=='reject':return None
    _,cost,k=lines[0].split()
    assert int(k)==len(lines[2:])
    return {'cost':int(cost),'order':list(map(int,lines[1].split())),
            'dual':[list(map(int,x.split())) for x in lines[2:]]}
def tighten(z):
    n=z.n;pred=[set() for _ in range(n)];succ=[set() for _ in range(n)]
    lo,hi=[a.tolist() for a in z.windows.T]
    for x,y in z.edges:pred[y].add(int(x));succ[x].add(int(y))
    pool=set(range(n));top=[]
    while pool:
        x=next(i for i in pool if not (pool&pred[i]))
        top.append(x);pool.remove(x)
        for y in pred[x].copy():
            pred[x]|=pred[y];lo[x]=max(lo[x],lo[y]+1)
        lo[x]=max(lo[x],len(pred[x]))
    for x in top[::-1]:
        for y in succ[x].copy():
            succ[x]|=succ[y];hi[x]=min(hi[x],hi[y]-1)
        hi[x]=min(hi[x],n-1-len(succ[x]))
    return pred,lo,hi
def certify(z,cert):
    # Deliberately separate from the C++ matching procedure; integer dual inequalities only.
    order=[x-1 for x in cert['order']]
    sc=bench.score(z,order)
    assert sc['status']=='ok' and sc['cost']==cert['cost']
    o=z.o.tolist();p=z.p.tolist()
    pred,lo,hi=tighten(z)
    ids,slots,h,u,v=map(list,zip(*cert['dual']))
    ids=[x-1 for x in ids];slots=[k-1 for k in slots]
    assert slots==[k for k,x in enumerate(order) if lo[x]<hi[x]]
    assert sorted(ids)==sorted(order[k] for k in slots)
    m=len(ids);slotset=set(slots)
    L=[];R=[]
    for k in slots:
        L.append(sum(o[x] for j,x in enumerate(order) if j<k and j not in slotset))
        R.append(sum(p[x] for j,x in enumerate(order) if j>k and j not in slotset))
    gap=0;edges=0
    for i,x in enumerate(ids):
        for j,y in enumerate(ids[:i]):
            if y not in pred[x] and x not in pred[y] and lo[x]<hi[y] and lo[y]<hi[x]:
                assert o[x]*p[y]-p[x]*o[y]==h[i]-h[j]
                edges+=1
        for j,k in enumerate(slots):
            if lo[x]<=k<=hi[x]:
                slack=h[i]*(m-1-j)+L[j]*p[x]+R[j]*o[x]-u[i]-v[j]
                assert slack>=0
                if order[k]==x:gap+=slack
    assert gap==0
    return m,edges
def gen(count):
    AFF.mkdir(exist_ok=True);OUT.mkdir(exist_ok=True)
    for name,f,n,seed0 in case_specs(count):
        p=casefile(name);cp=AFF/(name+'.json')
        data=make_text(f,n,seed0)
        c=call(data)
        if c is None:
            print(name,'REJECT',flush=True);continue
        data=data.replace(str(10**15).encode(),str(c['cost']).encode(),1)
        if p.exists():assert p.read_bytes()==data
        p.write_bytes(data)
        z=bench.parse(p);k,m=certify(z,c)
        assert c['cost']==z.B
        record=dict(name=name,kind=f,n=n,seed=seed0,sha256=sha(p),B=z.B,active=k,pairs=m,m=len(z.edges),numpy=np.__version__)
        dump(p.with_suffix('.json'),record)
        dump(cp,dict(**c,**record))
        print(name,z.B,k,m,len(z.edges),flush=True)
def test(count):
    ok=reject=num=checked=0
    for i in range(count):
        f=(FAMILIES+['unrestricted'])[i%7];n=3+i%6
        data=make_text(f,n,8971981+103*i)
        c=call(data)
        if c is None:reject+=1;continue
        t=WORK/'verify-affine-small.in';t.write_bytes(data)
        z=bench.parse(t);certify(z,c)
        best=10**30
        lo,hi=z.windows.T.tolist()
        edges=z.edges.tolist()
        for a in itertools.permutations(range(n)):
            num+=1
            if any(k<lo[x] or k>hi[x] for k,x in enumerate(a)):continue
            pos=[0]*n
            for j,x in enumerate(a):pos[x]=j
            if any(pos[x]>=pos[y] for x,y in edges):continue
            checked+=1;best=min(best,bench.score(z,a)['cost'])
        assert c['cost']==best
        ok+=1
    print('tiny',ok,reject,num,checked)
def compare_raw(count,label,names,cutoff,cap):
    jobs=[]
    for name,*_ in case_specs(count):
        if casefile(name).is_file():
            for v in names:jobs.append((v+'-raw',name,4.43 if v in ['Probe','Area'] else 4.52,0))
    execute(label,jobs,cap,cutoff,False,timeout=6.5)
def brief(label):
    data=load(label);groups=collections.defaultdict(dict)
    for r in data:groups[r['case']][r['version']]=r
    for case,a in sorted(groups.items()):
        print(case,' '.join(k+':'+str(v['cost']-v['B'] if 'cost' in v else v['status']) for k,v in sorted(a.items())))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--make',action='store_true');p.add_argument('--gen',action='store_true')
    p.add_argument('--test',type=int,default=0);p.add_argument('--compare')
    p.add_argument('--label',default='aff5');p.add_argument('--count',type=int,default=2)
    p.add_argument('--slots',type=int,default=1);p.add_argument('--until')
    opt=p.parse_args()
    if opt.make:mkdriver()
    if opt.test:test(opt.test)
    if opt.gen:gen(opt.count)
    if opt.compare:
        compare_raw(opt.count,opt.label,opt.compare.split(','),
                    dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,opt.slots)
    brief(opt.label)
