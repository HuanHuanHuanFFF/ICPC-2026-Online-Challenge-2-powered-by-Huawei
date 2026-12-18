"""Exact cross-cut level-set identity and a blind far-moment witness excluded by near-moment buckets."""
from pathlib import Path
import itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/curve-moments-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(276955817953)
word=lambda q:' '.join(map(str,q))
algebra=0
for _ in range(16000):
  OL=R.randrange(1,25000001);PR=R.randrange(1,5000001)
  dO=R.randrange(1-OL,7000000);dP=R.randrange(-2000000,PR)
  assert (OL+dO)*(PR-dP)-OL*PR==dO*PR-OL*dP-dO*dP
  algebra+=1
def cost(w,V):
   h=1;s=0
   for x in w:
      _,o,p,q=V[x-1];s+=h*p+o*q;h+=o
   return s
def weighted(w,V):
   return sum(V[x-1][1]for x in w),sum(V[x-1][2]for x in w)
def apply(a,slots,q):
   b=list(a)
   for k,x in zip(slots,q):b[k-1]=x
   return b
n=60;a=list(range(1,n+1));P=[13,14,43,44];cut=30;V=[(16,1,1,1)for _ in a]
for x in range(1,13):V[x-1]=(16,3,1,1)
for x in range(15,19):V[x-1]=(16,0,1,1)
for x in range(45,61):V[x-1]=(16,1,2 if x<53 else 3,1)
for x,o,p in ((13,5,4),(14,7,4),(43,17,15),(44,19,17)):V[x-1]=(16,o,p,1)
V=[(q,o*300,p*300,r)for q,o,p,r in V]
T=apply(a,P,[43,44,13,14]);p0=weighted(a[:cut],V);q0=weighted(a[cut:],V)
p1=weighted(T[:cut],V);q1=weighted(T[cut:],V)
assert p0[0]==18000 and q0[1]==25200 and p1[0]==25200 and q1[1]==18000
assert p0[0]*q0[1]==p1[0]*q1[1]
B=cost(a,V);assert cost(T,V)==B and set(T[:cut])!=set(a[:cut])
base_set=set(zip(a,a[1:]));new_set=set(zip(T,T[1:]));S=[[100 if(x,y)in new_set else 68 if(x,y)in base_set else 0 for y in a]for x in a]
W=[(min(P),max(P))if x in P else(x,x)for x in a]
f=D/'area-equivalent.in'
f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*[[0]*n for _ in a],(0,),*W]))+'\n')
I=Instance(f);old=I.judge(word(a).encode());new=I.judge(word(T).encode())
ground=[I.judge(word(apply(a,P,r)).encode())for r in itertools.permutations(P)]
assert new['valid']and new['cost']==B and max(r['score']for r in ground if r['valid'])==new['score']
def run(program):
   input=f.read_bytes()+(word(a)+'\n0\n').encode()
   z=subprocess.run([program],input=input,capture_output=True,check=True,timeout=4)
   return I.judge(z.stdout),z.stderr.decode().strip(),list(map(int,z.stdout.split()))
moment=run('bin/momentpairs-replay');curve=run('bin/curvemoments-replay')
assert curve[2]==T and curve[0]==new and moment[2]==a and moment[0]==old,(moment,curve,old,new)
result=dict(algebra_checks=algebra,n=n,positions=P,cut=cut,original_moments=[p0,q0],changed_moments=[p1,q1],
    cross_fee=p0[0]*q0[1],full_fee=B,baseline=old,target=new,near_only=moment[1],curve=curve[1],
    true_optimal_in_given_four_slots=True,scope='cross fee level-set equality does not imply equal full cost in general; this witness uses deliberate cancellation of within-region deltas')
(D/'summary.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result),flush=True)
