"""Validate actual C++ paid-cycle residual, forced edges and task rank intervals by physical enumeration."""
from pathlib import Path
import itertools,random,json,sys,subprocess,hashlib,functools
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/triangle-budget-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(590140170518)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
    O=1;c=0
    for x in a:
       _,o,p,q=V[x-1];c+=O*p+o*q;O+=o
    return c
def data(f,n,B,V,G,risk,W,arcs):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*risk,(len(arcs),),*arcs,*W]))+'\n')
    return Instance(f)
def run(f,I):
    r=subprocess.run(['bin/trianglebudget-audit'],input=f.read_bytes(),capture_output=True,check=True,timeout=3)
    lines=r.stdout.decode().strip().splitlines()
    summary=list(map(int,lines[0].split()[1:]))
    res={};win={};extra=[]
    for w in lines[1:]:
        k,*a=w.split();a=list(map(int,a))
        if k=='R':res[tuple(a[:2])]=a[2]
        elif k=='W':win[a[0]]=tuple(a[1:])
        elif k=='A':extra.append(tuple(a))
    assert summary[0],(f,summary)
    return summary,res,win,extra
ops=domains=candidates=feasible=packedCases=overlapCases=additional=0
maxPack=0;witness=None
for seed in range(280):
    n=R.randrange(4,9);ids=list(range(1,n+1));hidden=ids.copy();R.shuffle(hidden)
    V=[(R.randrange(2,10),R.randrange(36),R.randrange(1,17),R.randrange(1,5))for _ in ids]
    windows=[(1,n)]*n
    if seed%3: 
      for t,x in enumerate(hidden,1):
         windows[x-1]=(R.randint(1,t),R.randint(t,n))
    arcs=[(x,y)for i,x in enumerate(hidden)for y in hidden[i+1:]if R.random()<.30]
    G=[[R.randrange(101)for _ in ids]for _ in ids];risk=[[0]*n for _ in ids]
    orders=[]
    for v in itertools.permutations(ids):
       candidates+=1;p={x:i for i,x in enumerate(v,1)}
       if not all(p[x]<p[y]for x,y in arcs):continue
       if any(not windows[x-1][0]<=p[x]<=windows[x-1][1]for x in ids):continue
       orders.append((v,fee(v,V)))
    assert orders;B=min(c for _,c in orders)+R.choice((0,0,0,1,3,6,10,20))
    f=D/'last.in';I=data(f,n,B,V,G,risk,windows,arcs)
    m,res,win,extra=run(f,I)
    q,found,base,mandatory,pack,left,tri,added,bounds=m
    domains+=1;packedCases+=pack>0;overlapCases+=tri>=2;additional+=edges if (edges:=len(extra)-len(arcs))>0 else 0
    maxPack=max(pack,maxPack)
    def cmp(x,y):
       d=V[x-1][1]*V[y-1][2]-V[y-1][1]*V[x-1][2]
       return (d>0)-(d<0) or x-y
    smith=tuple(sorted(ids,key=functools.cmp_to_key(cmp)))
    assert fee(smith,V)==base
    # Separately check the reported compulsory charge, not just the final inequality.
    aft=[[False]*(n+1)for _ in range(n+1)]
    for x,y in arcs:aft[x][y]=True
    for k in ids:
      for x in ids:
       for y in ids:aft[x][y]=aft[x][y]or (aft[x][k]and aft[k][y])
    tightened=[list(x) for x in windows]
    for x in hidden:
       tightened[x-1][0]=max(tightened[x-1][0],1+sum(aft[z][x] for z in ids),
                             max((tightened[u-1][0]+1 for u,v in arcs if v==x),default=1))
    for x in reversed(hidden):
       tightened[x-1][1]=min(tightened[x-1][1],n-sum(aft[x][z] for z in ids),
                             min((tightened[v-1][1]-1 for u,v in arcs if u==x),default=n))
    compulsory=sum(V[y-1][1]*V[x-1][2]-V[x-1][1]*V[y-1][2] for i,x in enumerate(smith)for y in smith[i+1:]if aft[y][x]or tightened[y-1][1]<tightened[x-1][0])
    assert compulsory==mandatory and B-base-mandatory-pack==left
    for a,c in orders:
        p={x:i for i,x in enumerate(a,1)}
        relative=sum(w for (x,y),w in res.items()if p[x]>p[y])
        assert c-base-mandatory-pack>=relative,(seed,c,relative,m,a)
        ops+=1
        if c<=B:
            feasible+=1
            assert all(p[x]<p[y]for x,y in extra)
            assert all(l<=p[x]<=r for x,(l,r) in win.items())
    if pack and tri>=2 and not witness:
       w=D/'overlap.in';w.write_bytes(f.read_bytes())
       witness=dict(n=n,base=base,compulsory=compulsory,packed=pack,residual=left,triangles=tri,found=bool(found),
           absolute_min=min(c for _,c in orders),sha256=hashlib.sha256(w.read_bytes()).hexdigest())
# Wide patterns with provably disjoint exact triples, not general CF data.
wide=[]
for n in (81,498):
    ids=list(range(1,n+1));V=[(50,(i//3)*12+i%3,7,1)for i in range(n)]
    W=[((i//3)*3+1,(i//3)*3+3)for i in range(n)]
    arcs=[(x+2,x)for x in ids[::3]]
    canonical=sum(([x+2,x,x+1]for x in ids[::3]),[])
    B=fee(canonical,V);g=[[0]*n for _ in ids];ri=[[0]*n for _ in ids]
    for x,y in zip(canonical,canonical[1:]):g[x-1][y-1]=100
    f=D/f'triples-{n}.in';I=data(f,n,B,V,g,ri,W,arcs)
    m,res,win,extra=run(f,I)
    assert m[2]+m[3]+m[4]==B and m[4]==7*(n//3)and m[5]==0,(n,m)
    assert I.judge(word(canonical).encode())['valid']
    wide.append(dict(n=n,base=m[2],compulsory=m[3],packed=m[4],true_min=B,
        exact_finite_domain=2**(n//3),sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
j=dict(domains=domains,physical_permutations=candidates,legal_windows_and_DAG=ops,within_budget=feasible,
       packed_domains=packedCases,with_multiple_packing_terms=overlapCases,new_gated_arcs=additional,
       max_pack=maxPack,deterministic_example=witness,wide=wide)
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps(j),flush=True)
