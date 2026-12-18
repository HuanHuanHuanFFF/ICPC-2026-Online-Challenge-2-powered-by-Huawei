from pathlib import Path
import itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path('evidence/suture-archive-proof');p.mkdir();R=random.Random(55915801)
def word(x):return ' '.join(map(str,x))
def run(f,plan):
 z=subprocess.run(['bin/suture-replay'],input=f.read_text()+f'{len(plan)} 0\n'+'\n'.join(map(word,plan))+'\n',check=True,capture_output=True,text=True,timeout=10)
 out=Instance(f).judge(z.stdout.encode());assert out['valid'];return out,z.stderr.strip()

size=0;qualified=[]
for trial in range(131):
 n=R.randrange(5,13);A=list(range(1,n+1));R.shuffle(A)
 O={x:R.randrange(50001)for x in A};P={x:R.randrange(1,10001)for x in A};L=472
 def C(a):return L*sum(P.values())+sum(O.values())+sum(O[x]*P[y]for i,x in enumerate(a)for y in a[i+1:])
 starts=sorted({0,n,*[R.randrange(1,n)for _ in range(R.randrange(1,4))]});plans=[]
 for j in range(R.randrange(3,10)):
  z=A[:]
  for a,b in zip(starts,starts[1:]):
   s=z[a:b];R.shuffle(s);z[a:b]=s
  plans.append(z)
 cs=[{x:i+1 for i,x in enumerate(a)}for a in plans]
 J=sorted(A);windows=[(R.randint(1,min(y[x]for y in cs)),R.randint(max(y[x]for y in cs),n))for x in J]
 edges=[(x,y)for x in J for y in J if all(z[x]<z[y]for z in cs)and R.random()<.10]
 B=max(map(C,plans));S=[[R.randrange(101)for y in J]for x in J];T=[[R.randrange(1001)/1000 for y in J]for x in J]
 raw=[(n,L,B)]+[(2,O[x],P[x],1)for x in J]+S+T+[(len(edges),)]+edges+windows
 f=p/'last.in';f.write_text('\n'.join(map(word,raw))+'\n');I=Instance(f)
 goal=max(I.judge(word(a).encode())['score']for a in plans)
 for n0,a in enumerate(plans):
  for n1,b in enumerate(plans):
   if n0==n1:continue
   for k in range(1,n):
     if set(a[:k])!=set(b[:k]):continue
     d=I.judge(word(a[:k]+b[k:]).encode());size+=1
     if d['valid']:goal=max(goal,d['score'])
 z,t=run(f,plans);assert abs(z['score']-goal)<1e-8,(trial,plans,goal,z,t)
 qualified.append(dict(n=n,score=z['score'],trace=t))

n=8;A=list(range(1,9));B=[1,2,4,3,5,6,7,8];C=[1,2,3,4,6,5,7,8];D=B[:4]+C[4:]
M={(x,y):78 for a in (A,B,C,D)for x,y in zip(a,a[1:])};M[4,5]=90;M[4,6]=0;M[3,5]=0;M[3,6]=100
L=100;b=L*n+n*(n+1)//2
raw=[(n,L,b)]+[(1,1,1,1)]*n+[[M.get((x,y),0)for y in A]for x in A]+[[0]*n]*n+[(0,)]+[(1,4)]*4+[(5,8)]*4
f=p/'third-party-free.in';f.write_text('\n'.join(map(word,raw))+'\n');I=Instance(f)
r,t=run(f,[A,B,C]);best=I.judge(word(D).encode());roots=[I.judge(word(x).encode())for x in (A,B,C)];assert r==best
for z in (B,C):
 for u,v in ((A,z),(z,A)):
  for k in range(1,n):
   if set(u[:k])==set(v[:k]):assert I.judge(word(u[:k]+v[k:]).encode())['score']<=roots[0]['score']+1e-10
meta={'domains':len(qualified),'splices_enumerated':size,'third_parent':{'roots':roots,'new':best,'trace':t},'scopes':qualified}
(p/'results.json').write_text(json.dumps(meta,indent=2)+'\n');del meta['scopes'];print(json.dumps(meta))
