"""Independent arithmetic checks of M H07-after T32 and T34, followed by unbounded-radius runs."""
from stars import *
from cold import VERSIONS
def mk(name,op,edges,intervals,S,good):
    n=len(op);B=n+sum((n-i)*x for i,x in enumerate(op));assert n==500
    lines=[f'{n} 1 {B}']+[f'0 {x} 1 1' for x in op]
    for i in range(n):lines.append(' '.join('0' if i==j else '100' if (i,j) in good else str(S) for j in range(n)))
    lines+=[' '.join(['0']*n)]*n+[str(len(edges))]+[f'{x+1} {y+1}' for x,y in edges]+[f'{a+1} {b+1}' for a,b in intervals]
    blob=('\n'.join(lines)+'\n').encode()
    p=casefile(name);OUT.mkdir(parents=True,exist_ok=True)
    if not p.exists():p.write_bytes(blob)
    else:assert p.read_bytes()==blob
    t=p.with_suffix('.json')
    if not t.exists():dump(t,dict(name=name,n=n,B=B,sha256=sha(p)))
    else:assert json.loads(t.read_text())['sha256']==sha(p)
    return bench.parse(p)
def evaluate(z,name,flag,q):
    n=len(q);loc=[0]*n;amount=1;value=score=0
    assert sorted(q)==list(range(n))
    for i,x in enumerate(q):
        a,b=z.windows[x];assert a<=i<=b
        loc[x]=i;value+=amount+int(z.o[x]);amount+=int(z.o[x])
        if i:score+=int(z.s[q[i-1],x])
    failed=[(u,v) for u,v in z.edges if loc[u]>=loc[v]]
    assert value<=z.B
    delta=distance(q)
    S=Decimal(score)/(1000*(n-1))*(-Decimal(value)/int(z.B)).exp()
    return dict(case=name,tag=flag,cost=value,B=int(z.B),score=float(S),d=delta,violations=len(failed),order=[x+1 for x in q])
def pure():
    n=500;root=list(range(n));sets=[];unforced=[(0,499)]*n
    def check(name,need,extra,S,d,split,chosen):
        edges=[(x,i)for i,x in enumerate(need)if x>=0]
        z=mk(name,[1+extra]+[1]*499,edges,unforced,S,set())
        a=evaluate(z,name,'root',root);b=evaluate(z,name,'target',stable(n,chosen))
        assert a['cost']==z.B and b['violations']==0 and b['cost']==z.B-extra*len(chosen) and b['d']==d
        val=lambda t:Decimal(S)*((Decimal(extra*t)/int(z.B)-1).exp()-Decimal(-1).exp())
        assert val(split-1)<Decimal('.01')<=val(split) and len(chosen)>=split and b['score']-a['score']>.01
        print(name,'arcs',len(edges),'B',z.B,'V',len(chosen),'d',d,'gain',b['score']-a['score'],flush=True)
        sets.extend([a,b])
    check('M32single',[-1 if i%2==0 else 0 for i in root],1,50,138,69,set(range(2,140,2)))
    original=[(i,j) for i in range(20)for j in range(i+1,20)if i//5!=j//5]
    for k in (0,1):
        g=original[:]
        if k:g[g.index((0,5))]=(0,1)
        v,b,need=layout(24,g);need[-1]=0
        F,M=subsets(24,g)
        d0=next(d for d in range(500)if predicted(24,g,d+1,F)-1>=25)
        assert d0==32-2*k
        q=M[6-k];chunks=[i for i,e in enumerate(g) if set(e)<=q][:10]
        selected={v[i] for i in q}|{t for i in chunks for t in b[i]}
        check('M32g'+str(k),need,2,70,d0,25,selected)
    v,b,need=layout(20,[list(range(20))]*20,38);need[-1]=0
    check('M32matrix',need,2,70,18,25,set(v[:5])|{x for p in b[:4]for x in p[:5]})
    top=[max(a*(c+1) for a in range(21)for c in range(21)if 2*(a+c)<=d)for d in range(500)]
    assert top[17]==20 and top[18]==25 and top[80]==420
    f=lambda x:70*(Decimal(x)/63375-1).exp()
    assert (f(420)-f(0))*4/80<Decimal('.01') and f(Decimal(420)*5/80)-f(0)>Decimal('.01')
    return sets
def wheel():
    name='M34wheel'
    G=[(0,t)for t in range(1,8)]+sorted(set(tuple(sorted((i,1+i%7)))for i in range(1,8)))
    pairs=[((i,u),(i,v))for i in range(8)for u,v in itertools.combinations(range(3),2)]
    pairs+=[((i,c),(j,c))for i,j in G for c in range(3)]
    occ=collections.defaultdict(list);edges=[];high=set()
    t=1
    for i,(x,y) in enumerate(pairs):
        h=1 if i<24 else 2
        a,b,c,d=[t+k*h for k in range(4)]
        edges.append((a,d))
        if i<24:high.add((a,d))
        occ[x].append((a,c));occ[y].append((d,b))
        t=d+1+int(i<65)
    assert t+44==500 and len(edges)==66 and len(set(x for e in edges for x in e))==132
    to1=list(range(500));mapping=collections.defaultdict(list)
    for x,o in occ.items():
        for j,(a,c) in enumerate(o):
            to1[a]=c;to1[c]=o[(j+1)%len(o)][0];mapping[x]+=[a,c]
    assert sorted(to1)==list(range(500)) and sum(j!=v for j,v in enumerate(to1))==264
    win=[tuple(sorted([j,i]))for j,i in enumerate(to1)]
    outputs=[998-a-b for a,b in win]
    z=mk(name,outputs,edges,win,50,high)
    assert z.B==sum((i+1)**2+(a+1)*(b+1)for i,(a,b)in enumerate(win))-500**2
    def order(cols):
        q=list(range(500))
        for v,c in enumerate(cols):
            if c!=-1:
                for i in mapping[v,c]:q[to1[i]]=i
        return q
    full=[];witness={};seen=0
    for x in itertools.product([-1,0,1,2],repeat=8):
        if any(x[i]>=0 and x[i]==x[j]for i,j in G):continue
        q=order(x)
        a=evaluate(z,name,'vertex',q)
        h=sum(y>=0 for y in x);d=20*h+16*int(x[0]>=0)
        assert a['violations']==0 and a['d']==d and a['cost']==z.B
        assert abs(a['score']-(50+100*h/499)/math.e)<1.e-11
        seen+=1
        if h==8:raise AssertionError(x)
        if h not in witness or d<witness[h]['d']:witness[h]=dict(a,tag='h'+str(h))
    assert [witness[i]['d']for i in range(8)]==[20*i for i in range(8)]
    assert witness[7]['score']-witness[0]['score']<.55
    gold=None
    for i,e in enumerate(G):
        x=next(y for y in itertools.product(range(3),repeat=8) if all(y[u]!=y[v] for u,v in G if (u,v)!=e))
        collection=[];slots=collections.Counter();arcs=collections.Counter()
        for h in range(3):
            q=order([(j+h)%3 for j in x])
            a=evaluate(z,name,f'miss{i}-{h}',q)
            assert a['d']==176 and a['violations']==1 and a['cost']==z.B and a['score']>witness[0]['score']+.58
            loc=np.argsort(q);bad=[j for j,(u,v) in enumerate(edges)if loc[u]>loc[v]]
            assert len(bad)==1 and (bad[0]-24)//3==i
            slots.update(enumerate(q));arcs.update(zip(q,q[1:]))
            collection.append(a)
        if gold is None:gold=slots,arcs
        assert gold==(slots,arcs)
        full+=collection
    print('M34wheel',z.B,'legal colorings',seen,'d minima',[witness[i]['d']for i in range(8)],'local',len(full),
          'true gain',witness[7]['score']-witness[0]['score'],'local gain',full[0]['score']-witness[0]['score'],flush=True)
    return list(witness.values())+full
def run(lab,save,until):
    rows=pure()+wheel()
    if save:
        table(FIND/'late.csv',[{k:v for k,v in a.items()if k!='order'} for a in rows])
        with (FIND/'late-orders.txt').open('w',encoding='ascii',newline='\n')as f:
            for a in rows:print(a['case'],a['tag'],*a['order'],file=f)
    if lab:
        tasks=[(v+'-raw',c,4.52,0)for c in sorted(set(a['case']for a in rows))for v in VERSIONS]
        random.Random(445269).shuffle(tasks)
        execute(lab,tasks,2,until,False,timeout=5.)
        for r in load(lab):
            if r['status']=='ok':print(r['case'],r['version'],r['score'],distance([x-1 for x in r['order']]))
            else:print('FAIL',r['case'],r['version'],r['status'])
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');p.add_argument('--run');p.add_argument('--until')
    a=p.parse_args();run(a.run,a.save,dt.datetime.fromisoformat(a.until).timestamp() if a.until else None)
