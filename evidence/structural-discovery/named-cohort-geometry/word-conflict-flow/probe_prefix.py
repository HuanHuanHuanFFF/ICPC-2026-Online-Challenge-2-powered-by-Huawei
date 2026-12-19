"""Exploratory: test submodularity of true min invoice given a fixed prefix IDEAL on open native dates."""
from itertools import permutations
from random import Random
from collections import Counter
import json

def states(n,E,O,p):
 full=(1<<n)-1;pred=[0]*n
 for u,v in E:pred[v]|=1<<u
 Opre=[sum(O[v]for v in range(n)if S>>v&1)for S in range(full+1)]
 F={0:0};T={full:0};rows={}
 for s in range(full):
  if s not in F:continue
  row=[]
  for v in range(n):
   if s>>v&1 or pred[v]&~s:continue
   z=s|1<<v;c=Opre[s]*p[v];row.append((z,c));F[z]=min(F.get(z,10**20),F[s]+c)
  rows[s]=row
 for s in reversed(sorted(rows)):T[s]=min(c+T[j]for j,c in rows[s])
 return {s:F[s]+T[s]for s in F}
def test():
 rng=Random(127691);cnt=Counter();ex=None
 for z in range(2000):
  n=3+z%6;order=list(range(n));rng.shuffle(order);E=[(u,v)for i,u in enumerate(order)for v in order[i+1:] if rng.random()<.17]
  O=[rng.randrange(20)for _ in range(n)];p=[rng.randint(1,9)for _ in range(n)]
  F=states(n,E,O,p);cnt['graphs']+=1
  for a in F:
   for b in F:
    cnt['ideal_pairs']+=1
    if F[a]+F[b]<F[a|b]+F[a&b]:
     return dict(count=cnt,violation=dict(n=n,E=E,O=O,p=p,A=a,B=b,energies=[F[x]for x in (a,b,a|b,a&b)]))
 return dict(count=cnt,violation=None)
if __name__=='__main__':print(json.dumps(test(),indent=2))
