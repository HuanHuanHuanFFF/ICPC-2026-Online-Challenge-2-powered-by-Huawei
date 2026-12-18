"""Physical enumeration for integer-certified fixed-band DP; includes unsupported nonlinear optimum."""
from pathlib import Path
import itertools,random,math,json,subprocess,sys,hashlib
from decimal import Decimal as D0,getcontext
sys.path.insert(0,'bench_evidence')
from judge import Instance
getcontext().prec=60
D=Path('evidence/integer-smith-bands-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(1307231599)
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
 r=subprocess.run(['bin/integerbands-replay'],input=f.read_bytes(),capture_output=True,check=True,timeout=3)
 words=r.stderr.decode().split()[1:]
 m=tuple(map(int,words[:8]))
 assert m[0] and m[1],(f,words)
 got=I.judge(r.stdout);assert got['valid']
 return got,list(map(int,r.stdout.split())),m
def exact_value(a):
 return D0(a['quality_milli']).ln()-D0(a['cost'])/a['budget']-D0(a['risk_milli'])/500000
domains=144;profiles=legal=certified=optimal=0
rough=[]
for seed in range(domains):
  shape=[R.randrange(2,5) for _ in range(R.randrange(2,4))];n=sum(shape);ids=list(range(1,n+1));R.shuffle(ids)
  P=[];V=[None]*n;W=[(1,n)]*n;DAG=[];offset=0
  for j,k in enumerate(shape):
     b=list(ids[offset:offset+k]);P.append(b)
     for i,x in enumerate(b):
        pp=R.randrange(2,5)
        O=(20*j)*pp+i*(seed%3!=0)
        V[x-1]=(R.randrange(1,101),O,pp,R.randrange(1,5))
        W[x-1]=(R.randint(offset+1,offset+i+1),R.randint(offset+i+1,offset+k)) if seed%2 else (offset+1,offset+k)
        for y in b[i+1:]:
           if R.random()<.27:DAG.append((x,y))
     offset+=k
  # Every geometic band is forced by original absolute windows. Verify complete true search.
  def is_order(w):
     rank={x:t for t,x in enumerate(w,1)}
     return all(rank[x]<rank[y]for x,y in DAG) and all(W[x-1][0]<=rank[x]<=W[x-1][1]for x in ids)
  V0=[sum((list(b)for b in seq),[])for seq in itertools.product(*(itertools.permutations(b)for b in P))]
  V1=[w for w in V0 if is_order(w)]
  B=min(fee(a,V)for a in V1)+R.randrange(18)
  G=[[R.randrange(101)for _ in ids]for _ in ids]
  Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in ids]for _ in ids]
  f=D/'last.in';I=data(f,n,B,V,G,Ri,DAG,W)
  options=[I.judge(word(a).encode())for a in V1 if fee(a,V)<=B]
  assert all(r['valid']for r in options)
  got,q,m=run(f,I)
  best=max(map(exact_value,options));err=best-exact_value(got)
  assert err>=0
  if m[4]:assert err==0,(seed,got,m,err)
  else:rough.append(str(err))
  profiles+=len(V0);legal+=len(options);certified+=bool(m[4]);optimal+=err==0
# Three physical legal orders. Middle lies above both in log score, yet above the straight cost/risk chord,
# so it is strictly NOT a winner of any positive scalarized affine slope.
F=D/'unsupported-log.in'
I=data(F,3,3,[(34,0,1,1),(33,0,1,1),(33,0,1,1)],
       [[0,0,'0.201'],['0.199',0,0],[0,0,0]],
       [[0,0,'0.998'],['0.998',0,0],[0,'0.005',0]],[(1,3)],[(1,3)]*3)
rows=[I.judge(word(a).encode())for a in ((1,2,3),(1,3,2),(2,1,3))]
assert all(r['valid']for r in rows)
assert [r['quality_milli']for r in rows]==[100000,100201,100400]
assert [r['risk_milli']for r in rows]==[0,1003,1996]
assert 1003*400>1996*201
values=list(map(exact_value,rows));assert values[1]>max(values[0],values[2])
got,seq,m=run(F,I);assert m[4]==0 and exact_value(got)<values[1]
unsupported_certificate=bool(m[4])
wide=[]
for kind,f in [('zero',Path('evidence/exact-smith-bands-proof/band-chain-192.in')),
               ('positive',Path('evidence/budget-smith-bands-proof/gcd15-160.in'))]:
    I=Instance(f);q,path,m=run(f,I);assert m[4]==1
    wide.append(dict(kind=kind,size=len(path),cost=q['cost'],budget=q['budget'],score=q['score'],
                     trace=m,sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
j=dict(domains=domains,all_groups_permutations=profiles,legal_true_budget=legal,integer_certificates=certified,
       true_optima_by_60_digit_decimal=optimal,unclosed_max=max(map(float,rough),default=0),
       unsupported=dict(n=3,winner=(1,3,2),heights=[str(a) for a in values],solver=seq,
                        certified=unsupported_certificate),
       wide=wide)
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps(j),flush=True)
