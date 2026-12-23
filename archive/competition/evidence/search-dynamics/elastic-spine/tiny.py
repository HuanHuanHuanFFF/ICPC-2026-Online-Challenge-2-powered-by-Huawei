import random,itertools,json,subprocess,tempfile,hashlib,sys
from pathlib import Path
from collections import Counter
r=random.Random(7431905);E=Path(sys.argv[1]).resolve();num=Counter()
with tempfile.TemporaryDirectory()as dd:
 d=Path(dd)
 for c in range(105):
  n=r.randrange(3,9);a=r.sample(range(n),n);ix=lambda x:a.index(x);W=[(ix(i)-r.randrange(ix(i)+1),ix(i)+r.randrange(n-ix(i)))for i in range(n)];D=[(x,y)for x,y in itertools.combinations(a,2)if r.random()<.16];O=[r.randrange(50)for x in a];P=[r.randrange(1,31)for x in a];Q=[r.randrange(51)for x in a];p=[r.randrange(1,21)for x in a];G=[[r.randrange(101)for x in a]for y in a];R=[[r.randrange(1001)for x in a]for y in a]
  def fees(q):
   H=1;C=0;S=0;F=0;last=-1
   for v in q:
    C+=H*P[v]+p[v]*O[v];H+=O[v]
    if last>=0:S+=G[last][v]*1000;F+=R[last][v]
    last=v
   return C,S,F
  base=fees(a);X=1000*sum(Q)+base[1];B=base[0]+r.choice([0,3,5000]);raw=f'{n} 1 {B}\n'+''.join(f'{Q[x]} {O[x]} {P[x]} {p[x]}\n'for x in range(n))+''.join(' '.join(map(str,row))+'\n'for row in G)+''.join(' '.join(f'{x//1000}.{x%1000:03}'for x in row)+'\n'for row in R)+str(len(D))+'\n'+''.join(f'{x+1} {y+1}\n'for x,y in D)+''.join(f'{l+1} {h+1}\n'for l,h in W);(d/'g').write_text(raw);(d/'a').write_text(' '.join(str(x+1)for x in a))
  valid=[]
  for q in itertools.permutations(a):
   num['full_literal_orders']+=1
   if all(W[x][0]<=i<=W[x][1]for i,x in enumerate(q))and all(q.index(x)<q.index(y)for x,y in D):valid.append((q,fees(q)))
  qs=[];expects=[]
  for j in range(16):
   w=r.randrange(0,5);m=r.randrange(0,3);F=r.sample(a,m);lp,lq=r.choice([(1,1),(105,100),(2,1)]);sp=[x for x in a if x not in F];ir={x:i for i,x in enumerate(sp)}
   calc=lambda cost: B*lq*(500000*cost[1]-X*cost[2])-500000*X*lp*cost[0]
   vals=[]
   for q,z in valid:
    if all(abs(i-ir[x])<=w for i,x in enumerate(v for v in q if v not in F)):
     vals.append((calc(z)-calc(base),-z[0],z));num['membership_checked']+=1
   vv=max(v[:2]for v in vals);zz={v[2]for v in vals if v[:2]==vv};expects.append((vv[0],zz));qs.append(f'{w} {m} {lp} {lq} '+' '.join(str(x+1)for x in F))
  rr=subprocess.run([E,d/'g',d/'a','--query'],input='\n'.join(qs),text=True,capture_output=True,check=True)
  for row,(v,zz)in zip(rr.stdout.splitlines(),expects,strict=True):
   u,*z=map(int,row.split());assert u==v and tuple(z)in zz,(a,D,u,v,z,zz);num['queries']+=1
print(json.dumps(dict(graphs=105,seed=7431905,binary=hashlib.sha256(E.read_bytes()).hexdigest(),**num)))
