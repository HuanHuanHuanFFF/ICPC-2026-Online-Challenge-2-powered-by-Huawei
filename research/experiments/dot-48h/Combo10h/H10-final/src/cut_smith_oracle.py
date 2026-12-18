"""True prefix-specific Smith lower bounds and an exact decoder that can reverse an old track."""
from pathlib import Path
import itertools,random,json,subprocess,sys
from fractions import Fraction
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/cut-smith-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(155426412812)
word=lambda q:' '.join(map(str,q))
def fee(x,v):
 h=1;c=0
 for i in x:
    _,o,p,q=v[i-1];c+=h*p+o*q;h+=o
 return c
def lb(S,v):
 key=lambda i:Fraction(v[i-1][1],v[i-1][2])
 n=len(v);x=sorted(S,key=key);y=sorted(set(range(1,n+1))-set(S),key=key)
 return fee(x+y,v)
domains=0;profiles=0
for t in range(280):
 n=R.randrange(4,9);a=list(range(1,n+1));p=R.randrange(1,n);S=set(R.sample(a,p))
 V=[(1,R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 cross=[];others=set(a)-S
 for u,v in itertools.product(itertools.permutations(S),itertools.permutations(others)):cross.append(fee(u+v,V))
 assert min(cross)==lb(S,V)
 domains+=1;profiles+=len(cross)
cases=[]
for n in (40,54,73,120,159,220,360,479,500):
 p=n//2;a=list(range(1,n+1));V=[(1,i,1,1)for i in a]
 old=[2,1]+a[2:]
 target=a[:];target[p-1],target[p]=target[p],target[p-1]
 S=set(target[:p]);B=fee(target,V)
 assert fee(old,V)==B and lb(S,V)==B and old[:2]!=target[:2] and set(old[:p])!=S
 E=set(zip(target,target[1:]));Z=[[100 if(x,y)in E else 1 for y in a]for x in a]
 f=D/f'new-members-{n}.in'
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*Z,*[[0]*n for _ in a],(0,),*([(1,n)]*n)]))+'\n')
 I=Instance(f);payload=(word(old)+'\n'+str(p)+' '+word(sorted(S))+'\n').encode()
 z=subprocess.run(['bin/cutsmith-replay'],input=f.read_bytes()+payload,
      check=True,capture_output=True,timeout=5)
 yes,track,exact,roundtrip,bound=map(int,z.stderr.decode().split()[1:])
 q=I.judge(z.stdout);v=I.judge(word(old).encode())
 assert yes and not track and exact and roundtrip==bound==B and q['valid']and q['cost']==B
 assert list(map(int,z.stdout.split()))==target
 cases.append(dict(n=n,p=p,B=B,root=v,result=q,old_tracks_found=bool(track)))
proof=dict(prefix_domains=domains,unrestricted_order_pairs=profiles,exact_reversed_track_hits=len(cases),
   details=cases,scope='exact minimum fee at a specified prefix membership ignoring geometry; when remaining fee slack vanishes the actual solver has a complete EDF test of the conditioned forced-order DAG')
(D/'summary.json').write_text(json.dumps(proof,indent=2)+'\n')
print(json.dumps({k:v for k,v in proof.items()if k!='details'}),flush=True)
