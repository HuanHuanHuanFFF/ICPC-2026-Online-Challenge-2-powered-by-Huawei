"""Independent physical delta tests and cross-cut moment invariance across new member sets."""
from pathlib import Path
import itertools,random,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/moment-pairs-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(667532739197)
word=lambda p:' '.join(map(str,p))
def write(f,n,B,V,S,Ri,W):
   f.write_text('\n'.join(map(word,[(n,1,B),*V,*S,*Ri,(0,),*W]))+'\n')
   return Instance(f)
def cost(w,V):
   L=1;res=0
   for x in w:
      _,o,p,q=V[x-1];res+=p*L+q*o;L+=o
   return res
def cross(w,V,cut):
   return sum(V[x-1][1]for x in w[:cut])*sum(V[x-1][2]for x in w[cut:])
def apply(a,P,Q):
   z=a[:]
   for i,x in zip(P,Q):z[i-1]=x
   return z
domains=0;checked=0;balanced=0;extChanged=0
for trial in range(250):
   n=R.randrange(7,42);a=list(range(1,n+1));R.shuffle(a);B=10**14
   P=R.sample(range(1,n+1),4);types=[a[x-1]for x in P]
   V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
   if trial%2==0:
      P.sort();types=[a[x-1]for x in P]
      s0=R.randrange(2100,5400);m0=R.randrange(13000,22000)
      for u,v in ((0,1),(2,3)):
         p=R.randrange(s0//3,s0*2//3);o=R.randrange(m0//3,m0*2//3)
         V[types[u]-1]=(21,o,p,1);V[types[v]-1]=(22,m0-o,s0-p,1)
   E=[[R.randrange(101)for _ in a]for _ in a];rr=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
   f=D/'last.in';I=write(f,n,B,V,E,rr,[(1,n)]*n)
   old=I.judge(word(a).encode())
   data=[];want=[]
   for Q in itertools.permutations(types):
      z=apply(a,P,Q);z0=I.judge(word(z).encode());assert z0['valid']
      data.append(word((*P,*Q)));want.append([z0[k]-old[k]for k in ('cost','quality_milli','risk_milli')])
      if trial%2==0 and set(Q[:2])==set(types[2:]):
         cut=(P[1]+P[2])//2
         assert set(a[:cut])!=set(z[:cut]) and cross(a,V,cut)==cross(z,V,cut)
         balanced+=1;extChanged+=z0['cost']!=old['cost']
   req=f'{word(a)}\n{len(data)}\n'+'\n'.join(data)+'\n'
   c=subprocess.run(['bin/momentpairs-replay'],input=f.read_bytes()+req.encode(),capture_output=True,check=True,timeout=4)
   got=[list(map(int,z.split()))for z in c.stdout.decode().splitlines()];assert got==want,(trial,P,V,want,got)
   domains+=1;checked+=len(want)
# A blind balanced across-cut exchange: each side keeps exact O and p moments but sends both tasks.
n=54;a=list(range(1,n+1));P=[19,20,36,37];Q=[36,37,19,20]
A=apply(a,P,Q)
dat=[(20,1,24,1)]*n
for x,o,p in ((19,7,12),(20,13,8),(36,9,13),(37,11,7)):
    dat[x-1]=(20,o,p,1)
B=cost(a,dat);assert cost(A,dat)==B and cross(a,dat,27)==cross(A,dat,27)
oldEdges=set(zip(a,a[1:]));newEdges=set(zip(A,A[1:]));E=[[100 if (x,y)in newEdges else 74 if (x,y)in oldEdges else 0 for y in a]for x in a]
R0=[[0]*n for _ in a];W=[(min(P),max(P))if x in P else (x,x)for x in a]
f=D/'moment-preserving.in';I=write(f,n,B,dat,E,R0,W)
base=I.judge(word(a).encode());goal=I.judge(word(A).encode())
raw=I.judge(word(apply(a,P,[36,20,19,37])).encode());other=I.judge(word(apply(a,P,[19,37,36,20])).encode())
maximal=max(e['score']for e in (I.judge(word(apply(a,P,q)).encode())for q in itertools.permutations(P))if e['valid'])
c=subprocess.run(['bin/momentpairs-replay'],input=f.read_bytes()+(word(a)+'\n0\n').encode(),capture_output=True,check=True,timeout=4)
stats=list(map(int,c.stderr.decode().split()[1:]))
assert goal['score']==maximal and I.judge(c.stdout)==goal and goal['cost']==B, (stats,c.stdout,base,goal,maximal)
assert (not raw['valid'] or raw['score']<base['score'])and (not other['valid']or other['score']<base['score'])
result=dict(graphs=domains,delta_checked=checked,cross_moment_invariant=balanced,
   cross_moment_but_other_cost_changes=extChanged,witness=dict(n=n,positions=P,cut=27,baseline=base,
       individual_A=raw,individual_B=other,new=goal,trace=stats),
   scope='exact fee delta for four physical task changes and cross-cut fee invariance under balanced O/p moments; no global optimality of production search')
(D/'summary.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result),flush=True)
