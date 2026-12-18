"""Distinguish minimum ideal exchange (provable) from constructing a time-feasible order in it."""
from pathlib import Path
import random,itertools,subprocess,sys,json
sys.path.insert(0,'bench_evidence')
from judge import Instance
R=random.Random(854177530)
d=Path('evidence/orthogonal-ideal-proof');d.mkdir(parents=True,exist_ok=True)
def word(q):return ' '.join(map(str,q))
def save(path,n,B,V,S,Q,W,dep):
 path.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Q,(len(dep),),*dep,*W]))+'\n')
 return Instance(path)
def tiny(t):
 n=R.randrange(6,14);a=list(range(1,n+1));R.shuffle(a);D=[(x,y)for i,x in enumerate(a)for y in a[i+1:]if R.random()<.24]
 ix={x:i for i,x in enumerate(a,1)}
 W=[(R.randint(1,ix[x]),R.randint(ix[x],n))for x in range(1,n+1)]
 B=n*(n+3)//2; V=[(1,1,1,1)]*n
 G=[[R.randrange(101)for _ in a]for _ in a];R0=[[0]*n for _ in a]
 p=d/'last.in';I=save(p,n,B,V,G,R0,W,D)
 # The solver has already tightened launch/deadline bounds along all DAG arcs.
 l=[u for u,_ in W];r=[v for _,v in W]
 for u in a:
    for x,y in D:
       if x==u:l[y-1]=max(l[y-1],l[x-1]+1)
 for u in reversed(a):
    for x,y in D:
       if y==u:r[x-1]=min(r[x-1],r[y-1]-1)
 W=list(zip(l,r))
 k=R.randrange(2,n);old=set(a[:k]);x=R.choice(a[k:])
 expected=None;tested=0;fixed={x}|{u for u in a if W[u-1][1]<=k}
 for b in itertools.combinations(a,k):
    s=set(b);tested+=1
    if not fixed<=s or any(W[u-1][0]>k for u in s)or any(v in s and u not in s for u,v in D):continue
    count=len(s-old)
    if expected is None or count<expected:expected=count
 for style in (0,1):
    r=subprocess.run(['bin/orthogonalideal-cert'],input=p.read_text()+word(a)+f'\n{k} {x} {style}\n',text=True,capture_output=True,timeout=6,check=True)
    q=list(map(int,r.stdout.split()))
    if expected is None:assert q==[-1],(t,expected,q,a,D,W,x,k)
    else:
       s=set(q);assert len(s)==k and fixed<=s and len(s-old)==expected and not any(v in s and u not in s for u,v in D),(t,expected,q,a,D,W,x,k)
 return dict(n=n,tested=tested,feasible=expected is not None,minimum=expected)
tests=[tiny(i)for i in range(360)]
def graph(n,fixed):
 a=list(range(1,n+1));b=a[:];c=a[:]
 path=d/('fixed.in'if fixed else 'free-prefix.in')
 V=[(1,1,1,1)]*n;B=n*(n+3)//2
 D=[(x,x+1)for x in range(1,n)if x%10]
 W=[(x,x)for x in a]if fixed else [(1,n)]*n
 target=[*range(n-9,n+1),*range(1,n-9)] if not fixed else a
 e= set(zip(target,target[1:]))
 G=[[100 if (x,y)in e else 2 for y in a]for x in a]
 I=save(path,n,B,V,G,[[0]*n for _ in a],W,D)
 z=subprocess.run(['bin/orthogonalideal-replay'],input=path.read_text()+word(a)+'\n'+word(b)+'\n'+word(c)+'\n0\n',text=True,capture_output=True,timeout=8,check=True)
 score=I.judge(z.stdout.encode());assert score['valid'],score
 k,x,h=map(int,z.stderr.split('ORTHOSeed ')[-1].split())
 if fixed:assert k==0 and list(map(int,z.stdout.split()))==a
 else:
    assert k>0 and h>0,(score,z.stderr)
    assert x not in set(a[:k]) and x in list(map(int,z.stdout.split()))[:k]
 return dict(score=score,old=I.judge(word(a).encode()),trace=z.stderr.strip(),p=k,x=x,changed=h)
f0=graph(130,False);f1=graph(130,True)
s=dict(theorem=dict(cases=len(tests),enumerated_sets=sum(r['tested']for r in tests),exchange_exists=sum(r['feasible']for r in tests),max_minimum=max(r['minimum']for r in tests if r['feasible'])),construction=f0,fixed_control=f1)
(d/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
(d/'small.jsonl').write_text('\n'.join(map(json.dumps,tests))+'\n')
print(json.dumps(s),flush=True)
