"""Create independent in-range exact-budget pressure with a Smith ratio cost certificate."""
from pathlib import Path
import json,hashlib,random
from fractions import Fraction
R=random.Random(2901266551321)
dst=Path('inputs/in-spec-exact')
dst.mkdir(exist_ok=True,parents=True)
word=lambda z:' '.join(map(str,z))
rows=[]
for j,(n,name)in enumerate([(183,'open'),(391,'narrowdag'),(479,'ties'),(500,'uniformarea')]):
 V=[]
 for x in range(n):
   p=R.randint(1,10000);o=R.randint(0,50000)
   if j==2:
       p=R.randint(10,120);o=(x%7)*p if x%4 else 0
   if j==3:
       p=R.randint(30,4300);o=p*11
   V.append((R.randrange(101),o,p,R.randint(1,10000)))
 ids=list(range(1,n+1))
 sol=sorted(ids,key=lambda x:(Fraction(V[x-1][1],V[x-1][2]),x))
 pos={k:i for i,k in enumerate(sol,1)}
 L0=R.randint(1,200000);O=L0;B=0
 for x in sol:
    _,o,p,q=V[x-1];B+=O*p+o*q;O+=o
 if j in (1,2):
   W=[]
   for x in ids:
      v=pos[x];slack=R.randint(1,32)if j==1 else R.randint(11,80)
      W.append((max(1,v-slack),min(n,v+slack)))
   possible=[(x,y)for i,x in enumerate(sol)for y in sol[i+1:min(len(sol),i+95)]]
   arcs=R.sample(possible, min(3300,len(possible)//7))
 else:W=[(1,n)]*n;arcs=[]
 S=[]
 for x in ids:
   S.append([R.randrange(101)if y!=x else 0 for y in ids])
 risk=[[f'{R.randrange(1001)/1000:.3f}'for y in ids]for x in ids]
 assert 1<=B<=10**15 and all(0<=o<=50000 and 1<=p<=10000 and 1<=q<=10000 for _,o,p,q in V)
 assert all(l<=pos[x]<=r for x,(l,r)in enumerate(W,1)) and all(pos[x]<pos[y]for x,y in arcs)
 f=dst/(name+'.in')
 f.write_text('\n'.join(map(word,[(n,L0,B),*V,*S,*risk,(len(arcs),),*arcs,*W]))+'\n')
 rows.append(dict(case=f.as_posix(),n=n,B=B,total_edges=len(arcs),in_sha256=hashlib.sha256(f.read_bytes()).hexdigest(),
   cert='positive p, unconstrained adjacent interchange minimized by nondecreasing O/p; that order permitted by every DAG arc and window, and its true cost equals B'))
(dst/'manifest.json').write_text(json.dumps(rows,indent=2)+'\n')
print(json.dumps(rows),flush=True)
