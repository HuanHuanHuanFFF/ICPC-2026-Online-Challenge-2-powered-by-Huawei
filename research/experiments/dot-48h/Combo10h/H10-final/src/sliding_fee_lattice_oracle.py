"""Complete small physical enumeration plus an independent long domino tiling resource DP."""
from pathlib import Path
import itertools,random,math,json,subprocess,sys,hashlib
from decimal import Decimal,getcontext
sys.path.insert(0,'bench_evidence')
from judge import Instance
getcontext().prec=60
taxed='--taxed' in sys.argv
D=Path('evidence/taxed-frontier-small' if taxed else 'evidence/sliding-fee-lattice-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(7242133407)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
    O=1;c=0
    for x in a:
        _,o,p,q=V[x-1];c+=O*p+o*q;O+=o
    return c
def data(f,n,B,V,G,Ri,arcs,W):
    f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(arcs),),*arcs,*W]))+'\n')
    return Instance(f)
def val(x):
    return Decimal(x['quality_milli']).ln()-Decimal(x['cost'])/x['budget']-Decimal(x['risk_milli'])/500000
def run(f,I):
    r=subprocess.run(['bin/taxedfrontier-replay' if taxed else 'bin/slidingfees-replay'],input=f.read_bytes(),capture_output=True,timeout=3,check=True)
    m=r.stderr.decode().splitlines()[0].split()[1:];s=list(map(int,m[:-1]))
    if not s[0]:return None,None,s
    q=I.judge(r.stdout);assert q['valid'],(f,r.stderr,q)
    return q,tuple(map(int,r.stdout.split())),s
rows=[];skip=[]
for seed in range(192):
    n=R.randrange(3,9);ids=list(range(1,n+1));hidden=ids.copy();R.shuffle(hidden)
    V=[(R.randrange(1,101),R.randrange(15),R.randrange(1,9),R.randrange(1,4))for _ in ids]
    W=[(1,n)]*n;arcs=[]
    for i,x in enumerate(hidden,1):
       if seed%3:W[x-1]=(R.randint(1,i),R.randint(i,n))
       for y in hidden[i:]:
          if R.random()<.27:arcs.append((x,y))
    def fits(v):
       p={x:i for i,x in enumerate(v,1)}
       return all(p[a]<p[b]for a,b in arcs) and all(l<=p[x]<=u for x,(l,u) in enumerate(W,1))
    words=[v for v in itertools.permutations(ids)if fits(v)]
    min_=min(fee(v,V)for v in words)
    B=min_+R.randrange(17) if seed%4 else min_+R.randrange(2000,2500)
    G=[[R.randrange(101)for _ in ids]for _ in ids]
    Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in ids]for _ in ids]
    f=D/'last.in';I=data(f,n,B,V,G,Ri,arcs,W)
    q,path,m=run(f,I)
    words=[v for v in words if fee(v,V)<=B]
    if not q:
       assert m[1]<=1 or m[8]>52,(seed,m)
       skip.append((seed,n,m))
       continue
    z=[I.judge(word(v).encode())for v in words];assert all(x['valid']for x in z)
    best=max(map(val,z));v=val(q);assert v<=best
    if m[2]:assert v==best,(seed,m,v,best)
    rows.append(dict(w=math.factorial(n),legal=len(words),certified=bool(m[2]),exact=v==best,loose=bool(m[4])))
wide=[]
for n,H,loose in [(499,48,False),(251,31,False),(101,0,True)]:
    ids=list(range(1,n+1));V=[(2,2*x,1,1)for x in ids]
    W=[(max(1,x-1),min(n,x+1))for x in ids];B=fee(ids,V)+2*H
    if loose:B=10**9;H=n//2
    G=[[R.randrange(101)for _ in ids]for _ in ids];Ri=[[0]*n for _ in ids]
    f=D/(f"domino-{n}.in");I=data(f,n,B,V,G,Ri,[],W)
    root=fee(ids,V)
    # Width-one displacement is exactly a 1-or-2 tile path; no fixed interior cut.
    physical=[{} for _ in range(n+1)];physical[0][0,0]=(0,())
    for t in range(n):
       for (k,last),(s,a)in physical[t].items():
          cand=[(k,(t+1,))]
          if k<H and t+2<=n:cand.append((k+1,(t+2,t+1)))
          for r,w in cand:
             p=s+(G[last-1][w[0]-1] if last else 0)+sum(G[x-1][y-1]for x,y in zip(w,w[1:]))
             row=physical[t+len(w)]
             if (r,w[-1]) not in row or p>row[r,w[-1]][0]:row[r,w[-1]]=p,a+w
    best=max((I.judge(word(a).encode())for p,a in physical[n].values()),key=val)
    q,path,m=run(f,I)
    assert q and m[2] and val(q)==val(best),(n,q,best,m)
    wide.append(dict(n=n,active_width=m[1],states=m[5],hard_unit_layers=m[8]+1,exact=q['cost']==B,
       value=q['score'],matches_independent=val(q)==val(best),base_fee=root,fee=q['cost'],budget=B,
       no_fixed_interior_cut=True,loose=loose,source_sha256=hashlib.sha256(f.read_bytes()).hexdigest(),trace=m))
a=dict(requested=len(rows)+len(skip),active=len(rows),certified=sum(x['certified']for x in rows),
    full_permutations=sum(x['w']for x in rows),legal_budget_words=sum(x['legal']for x in rows),
    soft_cases=sum(x['loose']for x in rows),wide=wide,exact=sum(x['exact']for x in rows),declined=skip)
(D/'summary.json').write_text(json.dumps(a,indent=2)+'\n')
print(json.dumps(a),flush=True)
