"""Brute-force budget-lattice fixed-band states and an exact 160-task resource example."""
from pathlib import Path
import itertools,random,math,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/budget-smith-bands-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(670433125979)
word=lambda x:' '.join(map(str,x))
def fee(a,V):
 O=1;c=0
 for x in a:
    _,o,p,q=V[x-1];c+=O*p+o*q;O+=o
 return c
def data(f,n,B,V,G,Ri,arcs,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(arcs),),*arcs,*W]))+'\n')
 return Instance(f)
def run(f,I):
 r=subprocess.run(['bin/budgetsmithbands-replay'],input=f.read_bytes(),capture_output=True,check=True,timeout=5)
 words=r.stderr.decode().split()[1:]
 shape=tuple(map(int,words[:8]))
 assert shape[0] and shape[1],(f,words)
 q=I.judge(r.stdout);assert q['valid']
 return q,list(map(int,r.stdout.split())),shape,float(words[-1])
cases=[]
for seed in range(180):
  shape=[R.randrange(2,5)for _ in range(R.randrange(2,4))];n=sum(shape);ids=list(range(1,n+1));R.shuffle(ids)
  P=[];V=[None]*n;W=[(1,n)]*n;DAG=[];p=0;offset=R.randrange(5,19)
  for j,k in enumerate(shape):
     b=list(ids[p:p+k]);P.append(b)
     for i,x in enumerate(b):
        pp=R.randrange(1,18)
        O=(10*j)*pp + i*(1 if seed%3 else 0)
        V[x-1]=(R.randrange(101),O,pp,R.randrange(1,20))
        if seed%2:
           l=R.randint(1,p+i+1);r=R.randint(p+i+1,n)
           W[x-1]=(l,r)
        for y in b[i+1:]:
           if R.random()<.35:DAG.append((x,y))
     p+=k
  smith=sum((sorted(b,key=lambda x: V[x-1][1]/V[x-1][2])for b in P),[])
  # Separate bands have huge order penalties; within one width place on a real small budget.
  B=max(fee(ids,V),fee(smith,V))+offset
  G=[[R.randrange(101)for _ in ids]for _ in ids]
  Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in ids]for _ in ids]
  f=D/'last.in';I=data(f,n,B,V,G,Ri,DAG,W)
  allq=[]
  for seq in itertools.product(*(itertools.permutations(b)for b in P)):
     w=sum((list(b)for b in seq),[])
     z=I.judge(word(w).encode())
     if z['valid']:allq.append(z)
  got,q,m,gap=run(f,I)
  maximum=max(v['score']for v in allq)
  assert got['score']<=maximum+2e-9
  if m[4]:assert maximum-got['score']<2e-9
  cases.append(dict(max=maximum,obtained=got['score'],profiles=math.prod(map(math.factorial,shape)),
      valid=len(allq),cert=bool(m[4]),delta=maximum-got['score']))
# 40 small groups, positive budget, gcd 15. Independent per-block physical cost and scoring DP.
k=4;bands=40;n=k*bands;a=list(range(1,n+1));P=[a[i:i+k]for i in range(0,n,k)]
V=[(1,60*(x//k)+5*(x%k>=2),3,1)for x in range(n)]
root_min=fee(a,V);B=root_min+30
G=[[R.randrange(101)for _ in a]for _ in a]
Ri=[[0]*n for _ in a]
f=D/'gcd15-160.in';I=data(f,n,B,V,G,Ri,[],[(1,n)]*n)
memory={(0,0):(0,[])}
for b in P:
 slope={}
 before=fee(b,V)
 for w in itertools.permutations(b):
    delta=fee(w,V)-before
    inside=sum(G[x-1][y-1]for x,y in zip(w,w[1:]))
    for (used,last),(raw,root) in memory.items():
       if used+delta>30:continue
       q=raw+inside+(G[last-1][w[0]-1]if last else 0)
       key=(used+delta,w[-1])
       if key not in slope or q>slope[key][0]:slope[key]=(q,root+list(w))
 memory=slope
r=max(memory.items(),key=lambda x:math.log(n+x[1][0])-(root_min+x[0][0])/B)
known=I.judge(word(r[1][1]).encode());assert known['valid']
got,sol,m,gap=run(f,I)
assert abs(known['score']-got['score'])<2e-9 and m[6]==15 and m[4],(known,got,m,gap)
summary=dict(domains=len(cases),profiles=sum(z['profiles']for z in cases),legal_profiles=sum(z['valid']for z in cases),
     exact_certified=sum(z['cert']for z in cases),global_optima=sum(abs(z['delta'])<2e-9 for z in cases),
     max_unclosed=max((z['delta']for z in cases if not z['cert']),default=0.),
     wide=dict(n=n,bands=bands,budget=B,minimum=root_min,units=15,expected=known,actual=got,trace=m),
     scope='actual hard budget over complete fixed-band resource DP, certificates for nonlinear objective only on a closed tangent')
(D/'summary.json').write_text(json.dumps(summary,indent=2)+'\n'); print(json.dumps(summary),flush=True)
