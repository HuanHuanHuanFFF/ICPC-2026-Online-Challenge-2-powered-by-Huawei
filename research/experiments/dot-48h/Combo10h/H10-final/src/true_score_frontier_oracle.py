"""Compare complete real-score skyline against brute force and independent small-risk tilings."""
from pathlib import Path
import hashlib,random,itertools,math,subprocess,json,sys
from decimal import Decimal,getcontext
sys.path.insert(0,'bench_evidence')
from judge import Instance
getcontext().prec=70
D=Path('evidence/true-score-frontier-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(72189762103)
word=lambda x:' '.join(map(str,x))
def fee(x,V):
 O=1;y=0
 for j in x:
    _,o,p,q=V[j-1];y+=O*p+o*q;O+=o
 return y
def put(f,n,B,V,E,RR,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*E,*RR,(len(A),),*A,*W]))+'\n')
 return Instance(f)
def val(x):
    return (Decimal(x['quality_milli']).ln() if x['quality_milli']else Decimal(-10**9))-Decimal(x['cost'])/x['budget']-Decimal(x['risk_milli'])/500000
def run(f,I,exe='truescorefrontier-replay'):
 z=subprocess.run(['bin/'+exe],input=f.read_bytes(),capture_output=True,check=True,timeout=3)
 return I.judge(z.stdout),list(map(int,z.stdout.split())),z.stderr.decode().strip().splitlines()[0].split()
count=passed=shapes=legals=proofs=0
for k in range(192):
 n=R.randrange(3,9);ids=list(range(1,n+1));h=list(ids);R.shuffle(h)
 V=[(R.randrange(5,75),R.randrange(55),R.randrange(1,23),R.randrange(1,15))for _ in ids]
 A=[(x,y)for i,x in enumerate(h)for y in h[i+1:]if R.random()<.21]
 W=[(1,n)]*n
 for i,x in enumerate(h,1):
    if k%3:W[x-1]=(R.randint(1,i),R.randint(i,n))
 E=[[R.randrange(101)for _ in ids]for _ in ids]
 RR=[[f'{R.randrange(1001)/1000:.3f}'for _ in ids]for _ in ids]
 def fits(q):
    p={x:i for i,x in enumerate(q,1)}
    return all(p[x]<p[y]for x,y in A)and all(l<=p[x]<=r for x,(l,r) in enumerate(W,1))
 subset=[q for q in itertools.permutations(ids)if fits(q)]
 assert subset
 B=min(fee(q,V)for q in subset)+R.randrange(120 if k%3 else 2)
 f=D/'last.in';I=put(f,n,B,V,E,RR,A,W)
 q,x,m=run(f,I)
 count+=1
 if not q['valid']:
    assert m[1]=='0'and not x,(q,m);continue
 ref=[I.judge(word(v).encode())for v in subset if fee(v,V)<=B]
 assert all(s['valid']for s in ref)
 mx=max(map(val,ref));assert val(q)==mx,(k,q,m,mx)
 passed+=1;proofs+=m[2]=='1';shapes+=math.factorial(n);legals+=len(ref)
f=Path('evidence/integer-smith-bands-proof/unsupported-log.in');I=Instance(f)
exact,path,t=run(f,I)
legacy,initial,u=run(f,I,'integerbands-replay')
assert t[2]=='1' and path==[1,3,2] and val(exact)>val(legacy),(exact,path,t,legacy)
surprise=dict(path=path,scalar_path=initial,exact_score=exact['score'],old_score=legacy['score'],
              score_delta=exact['score']-legacy['score'],certified=True)
wide=[]
for f in [Path('evidence/taxed-frontier-proof/overlap-498.in'),
          Path('evidence/sliding-fee-lattice-proof/domino-499.in')]:
    I=Instance(f);q,path,t=run(f,I)
    assert q['valid']and t[2]=='1'and q['cost']==q['budget'],(f,t,q)
    wide.append(dict(case=f.name,source_sha256=hashlib.sha256(f.read_bytes()).hexdigest(),n=len(path),
        budget=q['budget'],score=q['score'],trace=t,certified=t[2]=='1'))
r=dict(tiny_requested=count,tiny_completed=passed,tiny_certified=proofs,
       true_physical_profiles=shapes,legal_under_budget=legals,unsupported=surprise,wide=wide)
(D/'summary.json').write_text(json.dumps(r,indent=2)+'\n')
print(json.dumps(r),flush=True)
