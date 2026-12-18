"""Independent exact binary-slot oracle with true rank-one charge, directed DAG and risk."""
from pathlib import Path
import json, subprocess, sys, random, itertools
sys.path.insert(0,'bench_evidence')
from judge import Instance
p=Path('evidence/cyclefrontier-proof');p.mkdir(parents=True,exist_ok=True)
r=random.Random(17604924451)
def word(x):return ' '.join(map(str,x))
def cost(w,v):
    o=50;c=0
    for i in w:_,x,y,z=v[i-1];c+=o*y+x*z;o+=x
    return c
def build(n):
 a=list(range(1,n+1));r.shuffle(a);b=a[:]
 h=r.randint(2,n//2);T=[[]for _ in range(h)]
 t=list(range(n));r.shuffle(t)
 for i,x in enumerate(t):T[i%h].append(x)
 for u in T:
    if len(u)>1 and r.random()<.92:
       for j,k in zip(u,u[1:]+u[:1]):b[j]=a[k]
 pa={x:i for i,x in enumerate(a,1)};pb={x:i for i,x in enumerate(b,1)}
 D=[(x,y)for x in a for y in a if pa[x]<pa[y]and pb[x]<pb[y]and r.random()<.22]
 W=[(r.randint(1,min(pa[x],pb[x])),r.randint(max(pa[x],pb[x]),n))for x in range(1,n+1)]
 v=[(r.randrange(101),r.randrange(50001),r.randint(1,10000),r.randint(1,10000))for x in a]
 G=[[r.randrange(101)for _ in a]for _ in a]
 X=[[f'{r.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 B=max(cost(a,v),cost(b,v))if r.randrange(5) else 10**15
 f=p/'last.in';f.write_text('\n'.join(map(word,[(n,50,B),*v,*G,*X,(len(D),),*D,*W]))+'\n')
 return f,a,b
def allwords(a,b):
 pos={x:i for i,x in enumerate(a)};seen=set();z=[]
 for i in range(len(a)):
    c=[];j=i
    while j not in seen:seen.add(j);c.append(j);j=pos[b[j]]
    if len(c)>1:z.append(c)
 for bits in itertools.product([False,True],repeat=len(z)):
    w=a[:]
    for c,x in zip(z,bits):
       if x:
          for i in c:w[i]=b[i]
    yield w
def replay(f,a,b,k):
 out=subprocess.run(['bin/cyclefrontier-v2-replay'],input=f.read_text()+word(a)+'\n'+word(b)+'\n'+str(k)+'\n',text=True,capture_output=True,check=True,timeout=8)
 return out.stdout.strip(),out.stderr.strip()
rows=[]
for i in range(380):
 n=r.randrange(8,21);f,a,b=build(n);I=Instance(f)
 S=[I.judge(word(w).encode())for w in allwords(a,b)]
 assert S[0]['valid']and S[-1]['valid']
 best=max(x['score']for x in S if x['valid'])
 y,t=replay(f,a,b,0);z=I.judge(y.encode())
 assert z['valid']and abs(z['score']-best)<1e-9,(i,best,z,t)
 rows.append(dict(i=i,n=n,attempted=len(S),legal=sum(x['valid']for x in S),finds_better=best>max(S[0]['score'],S[-1]['score'])+1e-9,trace=t))
root=Path('paired_cuts/frontier-fixture')
large=[]
for key in ('frontier-360','frontier-495','linked-360','linked-498'):
 f=root/(key+'.in');I=Instance(f);a=list(map(int,(root/(key+'.A')).read_text().split()));b=list(map(int,(root/(key+'.B')).read_text().split()))
 answer=I.judge((root/(key+'.oracle')).read_bytes());assert answer['valid']
 for cap in (1,10,-1,0):
    q,t=replay(f,a,b,cap);z=I.judge(q.encode());assert z['valid']
    if cap in (0,-1):assert abs(z['score']-answer['score'])<1e-9 and 'exact 1' in t,(key,cap,t,z)
    large.append(dict(case=key,cap=cap,observed=z,expected=answer['score'],trace=t))
summ=dict(small=dict(cases=len(rows),words=sum(x['attempted']for x in rows),legal=sum(x['legal']for x in rows),strict_gain=sum(x['finds_better']for x in rows)),large=large)
(p/'summary.json').write_text(json.dumps(summ,indent=2)+'\n')
(p/'small.jsonl').write_text('\n'.join(map(json.dumps,rows))+'\n')
print(summ['small'],flush=True)
print([(d['case'],d['cap'],d['observed']['score'],d['trace'])for d in large],flush=True)
