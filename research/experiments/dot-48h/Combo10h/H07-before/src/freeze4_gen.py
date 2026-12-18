"""Owner-side synthetic holdouts (case ids/seeds only used here, never in a solver)."""
import hashlib,json,random,sys
from pathlib import Path
p=Path('inputs/frozen4')
p.mkdir(exist_ok=False)
fams=('braidband','hinged','lowq','riskfork','tiltedfee','multishell')
sizes=(186,253,336,411,498)
manifest=[]
def fmt(x):return f'{x//1000}.{x%1000:03d}'
for family in fams:
 for k,n in enumerate(sizes):
  seed=82837491851+fams.index(family)*71963893+k*2924011
  r=random.Random(seed);ids=list(range(n));r.shuffle(ids);a=ids[:];b=a[:];c=a[:]
  choice=list(range(3,n-3));r.shuffle(choice)
  fp={"hinged":min(19,n//17),"multishell":min(12,n//25),"tiltedfee":4}.get(family,3)
  fixed=set(choice[:fp]);remaining=[i for i in range(n) if i not in fixed]
  span={"braidband":40,"hinged":n,"lowq":32,"riskfork":n//2,"tiltedfee":n,"multishell":n//4}[family]
  for oo,z in [(b,1),(c,2)]:
   for l in range(0,len(remaining),span):
    R=min(len(remaining),l+span);slot=remaining[l:R]
    w=[a[i]for i in slot]
    if family in ('hinged','tiltedfee'):
      h=list(range(len(w)));r.shuffle(h);w=[x for _,x in sorted(zip(h,w))]
    else:
      w=[x for i,x in sorted(enumerate(w),key=lambda y:y[0]+r.gauss(0,span*.20 if z==1 else span*.29))]
    for i,x in zip(slot,w):oo[i]=x
  ix=[{x:j+1 for j,x in enumerate(o)} for o in (a,b,c)]
  DAG=[]
  for i,x in enumerate(a):
   for j in range(i+1,n):
    y=a[j]
    if ix[1][x]>=ix[1][y]or ix[2][x]>=ix[2][y]:continue
    local=j-i<=max(8,n//18)
    p0=(.026 if family=='multishell' else .011) if local else (.009 if family=='braidband' else .006)
    if r.random()<p0:DAG.append((x+1,y+1))
  windows=[];types=[r.randrange(6)for _ in a];L=r.randrange(1,200001)
  for x in range(n):
    if ix[0][x]-1 in fixed:windows.append((ix[0][x],ix[0][x]));continue
    u,v=min(d[x]for d in ix),max(d[x]for d in ix)
    D=max(2,(v-u)//6)
    windows.append((max(1,u-r.randrange(D+1)),min(n,v+r.randrange(D+1))))
  O=[(0 if r.random()<.095 else r.randrange(50001))for _ in a]
  if family=='tiltedfee':
   P=[max(1,min(10000,12000-3*O[x]//10+r.randrange(-500,501)))for x in range(n)]
  else:
   P=[r.randrange(1,10001)for _ in a]
  Q=[r.randrange(3 if family=='lowq' else 90)*1000 for _ in a]
  q=[r.randrange(1,10001)for _ in a]
  def fee(pi):
   A=0;h=L
   for x in pi:A+=h*P[x]+q[x]*O[x];h+=O[x]
   return A
  roots=[(fee(z),z)for z in (a,b,c)]
  budget=min(w[0]for w in roots)
  fac=[.00007,.006,.023,.071,.014][k] if family not in ('multishell','lowq') else [.006,.09,.02,.08,.035][k]
  B=int(budget*(1+fac))
  paths=[set(zip(j,j[1:]))for j in (a,b,c)]
  rn=[0]*n
  for x in a:rn[x]=r.randrange(0,17)
  S=[[0]*n for _ in a];R=[[0]*n for _ in a]
  for x in range(n):
   for y in range(n):
    if x==y:continue
    ap=[j for j,p0 in enumerate(paths)if (x,y)in p0]
    u=r.randrange(17000,85000)
    if types[x]==types[y]and family in ('multishell','braidband'):u+=r.randrange(4000,18001)
    if family=='lowq':u-=r.randrange(1000,70000)
    if ap:u+=r.randrange(18000,38001)
    if rn[x]==rn[y]and family not in ('tiltedfee','lowq'):u+=r.randrange(7000,21000)
    u=max(0,min(100000,u))
    if family=='riskfork':
     v=max(0,min(1000,u//114+r.randrange(-144,240)+(-380 if ap and ap[0]==2 else 0)))
    elif family=='hinged':
     v=r.randrange(0,1001)//3+(501 if (x*7+y)%5==0 else 0)
    else:v=r.randrange(0,1001)
    S[x][y]=u;R[x][y]=v
  name=f'{family}-{k}.in';out=p/name
  tmp=f'{n} {L} {B}\n'+''.join(f'{fmt(Q[x])} {O[x]} {P[x]} {q[x]}\n' for x in range(n))
  tmp+=''.join(' '.join(map(fmt,row))+'\n'for row in S+R)
  tmp+=str(len(DAG))+'\n'+''.join(f'{x} {y}\n'for x,y in DAG)
  tmp+=''.join(f'{x} {y}\n'for x,y in windows)
  out.write_text(tmp)
  manifest.append(dict(file=name,seed=seed,group='freeze4',family=family,n=n,sha256=hashlib.sha256(out.read_bytes()).hexdigest(),known_feasible_fee=budget,B=B))
  del tmp,S,R,DAG
Path('inputs/freeze4.json').write_text(json.dumps(manifest,indent=2)+'\n')
print('Frozen distinct 30 instances; no planted sequences are provided to solvers.')
