import itertools as T,json,random,subprocess,sys
from pathlib import Path
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path('evidence/transport-square-proof');p.mkdir();R=random.Random(730481415021)
def word(v):return ' '.join(map(str,v))
def persist(f,J,arc,V,O,P,mat):
 n=len(J);w=[(n,300,10**15)]+[(1,O[x],P[x],1)for x in range(1,n+1)]+mat+[[0]*n]*n+[(len(arc),)]+arc+V
 f.write_text('\n'.join(map(word,w))+'\n')
def solve(f,a,t,x,y,sets,mode):
 v=subprocess.run(['bin/causewaysquare-scope'],input=f.read_text()+word(a)+f'\n{t} {x} {y} {len(sets)} {mode}\n'+'\n'.join(map(word,sets))+'\n',capture_output=True,text=True,check=True,timeout=8)
 return [tuple(map(int,s.split()))for s in v.stdout.splitlines()]

stats=[];wins=0;no=0;checks=0
for i in range(252):
 n=R.randint(5,8);J=list(range(1,n+1));A=J[:];R.shuffle(A);m={x:j+1 for j,x in enumerate(A)}
 e=[(x,y)for x in J for y in J if m[x]<m[y] and R.random()<.15]
 W=[(R.randint(1,m[x]),R.randint(m[x],n))for x in J]
 f=p/'small.in';persist(f,J,e,W,[0]+[R.randrange(50001)for x in J],[0]+[R.randrange(1,10001)for x in J],[[R.randrange(101)for x in J]for y in J]);I=Instance(f)
 def d(a):return sum((m[x]-j)**2 for j,x in enumerate(a,1))
 def allow(a):return all(W[x-1][0]<=j<=W[x-1][1]for j,x in enumerate(a,1)) and all(a.index(x)<a.index(y)for x,y in e)
 feasible=[a for a in T.permutations(J)if allow(a)]
 t=R.randint(1,n-3);x,y=R.choice(J),R.choice(J)
 if x==y or i%3:x,y=R.choice(feasible)[t:t+2]
 sets=list(T.combinations((z for z in J if z not in (x,y)),t));ans={}
 for a in feasible:
  if a[t:t+2]!=(x,y):continue
  z=tuple(sorted(a[:t]));ans[z]=min(ans.get(z,10**9),d(a))
 O=solve(f,A,t,x,y,sets,0);U=solve(f,A,t,x,y,sets,1);assert len(O)==len(U)==len(sets)
 for z,o,u in zip(sets,O,U):
  good=z in ans
  assert bool(o[0])==bool(u[0])==good,(n,z,o,u,ans,e,W,A,t,x,y)
  if not good:no+=1;continue
  checks+=1
  for v in (o,u):assert v[0]==1 and I.judge(word(v[1:]).encode())['valid']and v[t+1:t+3]==(x,y)and tuple(sorted(v[1:t+1]))==z
  assert d(u[1:])==ans[z],(n,z,u,ans[z],A,e,W,t)
  wins+=d(u[1:])<d(o[1:]);stats.append(dict(n=n,motion_square=d(u[1:]),alternate_motion=d(o[1:])))

n=500;A=list(range(1,n+1));k=189;x=426;y=61;F=set(A[:k])-{x,y,4,18,70,105,135,145,176,179}
for z in reversed(A):
 if len(F)>=k:break
 if z not in (x,y):F.add(z)
assert len(F)==k
right=set(A)-F-{x,y};D=sorted(F)+[x,y]+sorted(right)
S=set(zip(D,D[1:]));f=p/'far-coarse-projection.in';persist(f,A,[],[(1,n)]*n,[0]+[1]*n,[0]+[1]*n,[[100 if (x,y)in S else 35 for y in A]for x in A]);I=Instance(f)
v=solve(f,A,k,x,y,[sorted(F)],1)[0];assert v[1:]==tuple(D),(v[:40],D[:40])
summary={'graphs':252,'adversarial_missing':no,'exact_transport_words':checks,'lower_motion_vs_heuristic':wins,'large_score':I.judge(word(D).encode()),'scopes':stats}
(p/'results.json').write_text(json.dumps(summary,indent=2)+'\n');del summary['scopes'];print(json.dumps(summary))
