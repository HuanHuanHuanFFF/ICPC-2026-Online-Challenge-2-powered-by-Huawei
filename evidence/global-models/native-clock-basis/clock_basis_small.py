"""Independent exact rational linear-span oracle using FULL native schedules, arbitrary
physical one-hot columns, and every subset of scalar named order quotes."""
from math import gcd
from functools import reduce
from itertools import chain,combinations,permutations
from random import Random
from collections import Counter
import json
from clock_basis import Basis,pairfee
def clean(q):
 g=reduce(gcd,(abs(a)for a in q),0);return [a//g for a in q]if g>1 else q
def rem(B,v):
 v=list(v)
 for p,b in sorted(B.items()):
  if v[p]:
   x=b[p];y=v[p];v=clean([a*x-c*y for a,c in zip(v,b)])
 return v
def plus(B,v):
 q=rem(B,v);p=next((i for i,x in enumerate(q)if x),None)
 if p is None:return B
 if q[p]<0:q=[-x for x in q]
 return {**B,p:q}
def test(n,E,V,r,large=False):
 be=Basis(V,E);ed=list(be.W);W={e:r.randrange(1,5)for e in ed};cc=[r.randrange(5)for u in V];bu=Basis(V,E,W,cc)
 words=[p for p in permutations(range(n))if all(p.index(u)<p.index(v)for u,v in E)]
 for pi in words:assert be.value(pi)==bu.value(pi)==pairfee(V,pi)
 out['complete_feasible_orders_exactly_priced']+=len(words);out['raw_random_posets']+=1
 if large:return
 ids=range(n);at=[[w.index(u)for u in ids]for w in words];F=[sum(V[w[i]][0]*V[w[j]][1] for i in range(n)for j in range(i+1,n))for w in words]
 paircols=[[int(pos[u]<pos[v])for pos in at]for u,v in ed];clock={u:[[int(pos[u]==s)for pos in at]for s in range(n)]for u in ids}
 topo=bu.top;allowed=set(ed);best=(10**8,10**8)
 for k in range(n+1):
  for L0 in combinations(topo,k):
   if any(tuple(sorted((u,v)))in allowed for u,v in combinations(L0,2)):continue
   U,H,_=bu.fit(L0);B={}
   B=plus(B,[1]*len(words))
   for u in L0:
    for v in clock[u]:B=plus(B,v)
   # Normalize away task×actual rank data first. No adjacent exchange, reachability
   # interval, component, or mode is used in this independent lower oracle.
   target=rem(B,F);cols=[rem(B,c)for c in paircols]
   qbest=1+sum(W.values())
   def f(t,D,paid):
    nonlocal qbest
    if paid>=qbest:return
    out['exact_subsets_or_prefixes_checked']+=1
    if not any(rem(D,target)):qbest=paid;return
    if t==len(ed):return
    f(t+1,D,paid)
    h=plus(D,cols[t])
    if h is not D:f(t+1,h,paid+W[ed[t]])
   f(0,{},0);claims=sum(W[e]for e in H)
   assert qbest==claims,(E,V,L0,qbest,claims)
   cheapest=qbest+sum(cc[u]for u in L0);best=min(best,(cheapest,len(L0)));out['fixed_chains_independently_optimized']+=1
 assert best==(bu.paid+bu.clocking,len(bu.chain));out['global_min_cost_and_min_landmarks']+=1
r=Random(135109);out=Counter()
for n in (2,3,4,5):
 pairs=list(combinations(range(n),2))
 if n<=4:graphs=[[e for j,e in enumerate(pairs)if mask>>j&1]for mask in range(1<<len(pairs))]
 else:graphs=[[e for e in pairs if r.random()<.47]for _ in range(40)]
 for E in graphs:
  V=[(r.randrange(5),r.randrange(1,6))for _ in range(n)];test(n,E,V,r)
for j in range(64):
 n=6+j%2;E=[e for e in combinations(range(n),2)if r.random()<.34];V=[(r.randrange(12),r.randrange(1,10))for u in range(n)];test(n,E,V,r,large=True)
print(json.dumps(dict(out),indent=1))
