"""Local independent checks of the user's M 4eec778 / H07-before / T22 and T27."""
from trial import *
from decimal import Decimal,getcontext
from functools import lru_cache
from fractions import Fraction
getcontext().prec=60
FIND=HERE/'findings'/'stars'
def layout(r,blocks,padding=0):
    needs=[-1];vertices=[];parts=[]
    for a in range(r):
        vertices.append(len(needs));needs.extend([-1,0])
    for owners in blocks:
        group=[]
        for x in owners:
            group.append(len(needs));needs.append(vertices[x])
        parts.append(group);needs.append(0)
    needs.extend([0]*padding+[-1])
    return vertices,parts,needs
def subsets(r,edges):
    core=sorted({x for edge in edges for x in edge})
    idx={x:i for i,x in enumerate(core)}
    links=[0]*len(core)
    for i,j in edges:
        links[idx[i]]|=1<<idx[j];links[idx[j]]|=1<<idx[i]
    f=bytearray(1<<len(core))
    best=[-1]*(r+1);example=[0]*(r+1)
    for b in range(len(f)):
        low=b&-b;t=b^low
        if low:f[b]=f[t]+(t&links[low.bit_length()-1]).bit_count()
        j=b.bit_count()
        if f[b]>best[j]:best[j]=f[b];example[j]=b
    for j in range(len(core)+1,r+1):best[j]=best[j-1];example[j]=example[j-1]
    return best,[{core[i]for i in range(len(core)) if b>>i&1} for b in example]
def predicted(r,edges,d,f):
    h=(d-1)//2
    return 1+max(a+2*min(h-a,f[a]) for a in range(min(r,h)+1))
def actual(needs):
    # No color formula. Enumerate attainable legal prefixes before the required z->0 arc.
    n=len(needs);last=n-1;end=(1<<n)-1;mask_z=1<<last
    before=[0 if x<0 else 1<<x for x in needs]
    @lru_cache(None)
    def tail(s,i):
        if s==end:return 0
        best=2*n;bits=end^s
        while bits:
            k=bits&-bits;bits^=k;j=k.bit_length()-1
            if before[j]&~s:continue
            best=min(best,int(i+1!=j)+tail(s|k,j))
        return best
    left={(0,-2):0};out={}
    while left:
        new={}
        for (s,i),d in left.items():
            t=s.bit_count()+1
            cost=d+int(i>=0 and i+1!=last)+1+tail(s|mask_z|1,0)
            out[t]=min(out.get(t,n),cost)
            for j in range(1,last):
                if s>>j&1 or before[j]&~s:continue
                key=s|(1<<j),j
                new[key]=min(new.get(key,n),d+int(i>=0 and i+1!=j))
        left=new
    tail.cache_clear()
    return out
def small():
    g=tests=0
    for n in range(1,5):
        pairs=list(itertools.combinations(range(n),2))
        for s in range(len(pairs)+1):
            if n==4 and s>2:break
            for graph in itertools.combinations(pairs,s):
                a,b,edges=layout(n,graph);g+=1
                d=actual(edges);f,e=subsets(n,graph)
                for rad in range(1,len(edges)):
                    t=max(t for t,v in d.items() if v<=rad)
                    assert t==predicted(n,graph,rad,f)
                    tests+=1
    print('topological subset DP',g,tests,flush=True)
def distance(q):
    base=set(zip(range(len(q)-1),range(1,len(q))))
    return len(base-set(zip(q,q[1:])))
def stable(n,selected):return [x for x in range(n) if x in selected]+[x for x in range(n) if x not in selected]
def small_product():
    total=0
    for t in range(1,5):
        v,p,need=layout(t,[list(range(t))]*t);n=len(need)
        prof=collections.defaultdict(int)
        for mask in range(1<<t):
            pos=[j for j in range(t) if mask>>j&1]
            for pieces in itertools.product(range(1<<len(pos)),repeat=t):
                ids={v[j] for j in pos}|{n-1}
                ids.update(p[i][pos[j]] for i,u in enumerate(pieces) for j in range(len(pos)) if u>>j&1)
                q=stable(n,ids)
                cost=distance(q);a=len(pos);b=sum(k>0 for k in pieces)
                assert len(ids)-1<=a*(b+1) and cost>=1+2*(a+b)
                prof[cost]=max(prof[cost],len(ids)-1);total+=1
        for d in range(1,n):
            h=min(2*t,(d-1)//2)
            assert max(v for k,v in prof.items() if k<=d)==(h+1)**2//4
    print('block choices',total,flush=True)
def inputs(name,need):
    n=len(need);assert n==500
    pair=name!='M27'
    if pair:
        o=[49974]+[49500]*(n-2)+[49526];B=6200112526
    else:o=[100]*(n-1)+[101];B=12525980
    header=[f'{n} 1 {B}']+[f'0 {a} 1 1' for a in o]
    for i in range(n):
        header.append(' '.join('0' if i==j else '100' if i==n-1 and j==0 else '83' if pair and j==0 else '85' if pair else '40' for j in range(n)))
    header.extend([' '.join(['0']*n)]*n)
    arc=[f'{x+1} {i+1}' for i,x in enumerate(need) if x>=0]
    assert len(arc)==(474 if pair else 478)
    raw=('\n'.join(header+[str(len(arc))]+arc+[f'1 {n}']*n)+'\n').encode()
    p=casefile(name);OUT.mkdir(exist_ok=True,parents=True)
    if not p.exists():p.write_bytes(raw)
    else:assert p.read_bytes()==raw
    meta=p.with_suffix('.json')
    if not meta.exists():dump(meta,dict(name=name,n=n,B=B,sha256=sha(p)))
    else:assert json.loads(meta.read_text())['sha256']==sha(p)
    return bench.parse(p)
def details(z,name,tag,q):
    order=np.asarray(q);pos=np.argsort(order)
    assert len(q)==z.n and sorted(q)==list(range(z.n))
    assert all(pos[u]<pos[v] for u,v in z.edges)
    assert all(z.windows[x,0]<=k<=z.windows[x,1] for k,x in enumerate(q))
    value=0;s=0;length=int(z.L)
    for i,x in enumerate(q):
        value+=int(z.p[x])*length+int(z.q[x])*int(z.o[x]);length+=int(z.o[x])
        if i:s+=int(z.s[q[i-1],x])
    score=Decimal(s)/Decimal(1000*(z.n-1))*(-Decimal(value)/Decimal(int(z.B))).exp()
    obs=bench.inspect(z,' '.join(str(a+1) for a in q))
    assert value==obs['cost'] and (value<=z.B)==(obs['status']=='ok')
    if value<=z.B:assert abs(float(score)-obs['score'])<1e-9
    return dict(case=name,tag=tag,cost=value,B=int(z.B),formula=score,status=obs['status'],d=distance(q),t=q.index(z.n-1)+1,
        seam=bool(pos[0]==pos[z.n-1]+1),score=obs['score'],input_sha=sha(casefile(name)),order=[x+1 for x in q])
def t22():
    data=[];graph=[(i,j) for i in range(20)for j in range(i+1,20)if i//5!=j//5]
    for num in (0,1):
        name='M22-'+str(num)
        if num:graph[graph.index((0,5))]=(0,1)
        v,b,edges=layout(24,graph)
        if not num:prior=edges
        else:assert sum(u!=v for u,v in zip(prior,edges))==1
        z=inputs(name,edges)
        a=details(z,name,'base',list(range(500)))
        f,masks=subsets(24,graph)
        assert f[5]==9+num
        D=next(d for d in range(1,500) if predicted(24,graph,d,f)>=26)
        S=masks[6-num]
        chosen=[i for i,q in enumerate(graph) if set(q)<=S][:10]
        left={499}|{v[i] for i in S}|{j for i in chosen for j in b[i]}
        w=details(z,name,'witness',stable(500,left))
        assert w['t']==27-num and w['d']==D==33-2*num and w['cost']==z.B-500*(1-num)
        assert w['formula']-a['formula']>Decimal('.01') and a['cost']==z.B
        data.extend([a,w]);print(name,'F5',f[5],'delta',float(w['formula']-a['formula']),'d',w['d'],'fee',w['cost'],flush=True)
    return data
def t27():
    name='M27';v,b,edges=layout(20,[list(range(20))]*20,38);z=inputs(name,edges)
    root=details(z,name,'base',list(range(500)))
    def witness(a,c,tag):
        use={499}|set(v[:a])|{b[i][j]for i in range(c) for j in range(a)}
        return details(z,name,tag,stable(500,use))
    w=witness(4,4,'four-by-four');blank=witness(0,0,'empty');full=witness(20,20,'all')
    shift=witness(1,0,'over');q=list(range(500));q[1],q[2]=q[2],q[1]
    stay=details(z,name,'swap',q)
    assert [(x['d'],x['cost']-z.B) for x in [root,w,blank,full,shift,stay]]==[(0,-479),(17,0),(1,20),(81,-400),(3,19),(3,-479)]
    for x,y,k,prob in [(root,w,5,Fraction(5,17)),(stay,shift,3,Fraction(479,498)),(blank,full,5,Fraction(1,20))]:
        assert x['d']*(1-prob)+y['d']*prob==k and x['cost']*(1-prob)+y['cost']*prob<=z.B
        p=Decimal(prob.numerator)/prob.denominator;v0=root['formula']
        assert min((1-p)*x['formula']+p*y['formula'],((1-p)*x['formula'].ln()+p*y['formula'].ln()).exp())>v0+Decimal('.01')
    curve=[]
    for d in range(500):
        if d==0:curve.append(root['formula']);continue
        volume=max(a*(b+1) for a in range(21)for b in range(21) if 1+2*(a+b)<=d)
        assert volume==(min(40,(d-1)//2)+1)**2//4
        curve.append(root['formula'] if volume<20 else (Decimal(40)+Decimal(60)/499)*(Decimal(-1)+Decimal(volume-20)/int(z.B)).exp())
    assert min(d for d,x in enumerate(curve) if x>=curve[0]+Decimal('.01'))==17
    for log in [False,True]:
        arr=[x.ln() if log else x for x in curve];env=[]
        for d in range(500):
            a,c=(0,17) if d<=17 else (17,81) if d<=81 else (81,499)
            env.append(arr[a]+(arr[c]-arr[a])*(d-a)/(c-a))
            assert env[-1]+Decimal('1e-50')>=arr[d]
        assert all(env[i+2]-2*env[i+1]+env[i]<Decimal('1e-50') for i in range(498))
        g=[(x.exp() if log else x)-curve[0] for x in env]
        assert g[3]<Decimal('.01')<g[4]
        print('M27',log,'envelope gains d=3,4',float(g[3]),float(g[4]),flush=True)
    return [root,w,blank,full,shift,stay]
def summary(label,save=False):
    rows=load(label);detail=[]
    for r in sorted(rows,key=lambda r:(r['case'],r['version'])):
        if r['status'] not in ('ok','budget'):print('failed',r['case'],r['version']);continue
        q=details(readcase(r['case'])[0],r['case'],r['version'],[x-1 for x in r['order']])
        assert abs(q['score']-r['score'])<1e-8
        print(r['case'],r['version'],q['seam'],q['d'],q['t'],r['status'],q['score'])
        detail.append(q)
    if save:
        table(FIND/'unrestricted.csv',[{k:v for k,v in row.items()if k!='order'}for row in detail])
def go(lab,slots,until,save):
    data=t22()+t27()
    if save:
        FIND.mkdir(exist_ok=True)
        table(FIND/'cases.csv',[{k:v for k,v in a.items()if k!='order'} for a in data])
        with (FIND/'witnesses.txt').open('w',encoding='ascii',newline='\n')as f:
            for a in data:print(a['case'],a['tag'],*a['order'],file=f)
    if lab:
        jobs=[(v+'-raw',k,4.52,0) for k in ['M22-0','M22-1','M27']for v in ['AL262','A299','V203','V204','V205','V206']]
        random.Random(435139).shuffle(jobs);execute(lab,jobs,slots,until,False,timeout=5.)
        summary(lab,save)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--small',action='store_true');p.add_argument('--run');p.add_argument('--save',action='store_true')
    p.add_argument('--slots',type=int,default=2);p.add_argument('--until');o=p.parse_args()
    if o.small:small();small_product()
    go(o.run,o.slots,dt.datetime.fromisoformat(o.until).timestamp() if o.until else None,o.save)
