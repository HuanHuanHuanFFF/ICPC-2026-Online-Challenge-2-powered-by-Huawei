"""Full physical permutation rows versus joint lookup table and signed comparison observations."""
from clock_basis import pairfee
from joint_clock import Joint
from itertools import combinations,permutations,chain
from random import Random
from math import gcd
from functools import reduce
from collections import Counter
import json
def inspan(cols,F):
 B={}
 def red(x):
  v=x[:]
  for p,w in sorted(B.items()):
   if v[p]:
    a=w[p];b=v[p];v=[a*c-b*d for c,d in zip(v,w)];g=reduce(gcd,(abs(z)for z in v),0)
    if g>1:v=[c//g for c in v]
  return v
 for col in cols:
  v=red(col);p=next((j for j,z in enumerate(v)if z),None)
  if p is not None:B[p]=v
 return not any(red(F))
def sets(a):
 for k in range(len(a)+1):yield from combinations(a,k)
def run():
 stat=Counter();r=Random(573909)
 for n in [3,4,5,6]:
  allp=list(combinations(range(n),2))
  graphs=[list(s)for s in sets(allp)]if n<=4 else[[p for p in allp if r.random()<.39]for u in range(22 if n==5 else 12)]
  for E in graphs:
   stat['posets']+=1;V=[(r.randrange(4),r.randrange(1,6))for u in range(n)]
   pi=[p for p in permutations(range(n))if all(p.index(u)<p.index(v)for u,v in E)];at=[[x.index(u)for u in range(n)]for x in pi];F=[pairfee(V,p)for p in pi];stat['feasible_orders_for_inputs']+=len(pi)
   for M in sets(list(range(n))):
    if n==6 and r.random()<.45:continue
    J=Joint(V,E,M);qs=[(a,b)for a,b in allp if b in J.inc[a]];w={e:r.randrange(1,5)for e in qs};static=J.static(w);tables={}
    fibers={};remidx=[]
    for k,pos in enumerate(at):
     m=tuple(pos[u]for u in M);ref=fibers.setdefault(m,k)
     if ref!=k:remidx.append((k,ref))
     order=tuple(sorted(M,key=lambda u:pos[u]));z,rows=tables.setdefault(order,J.branch_table(order,static))if order not in tables else tables[order]
     money=sum(c for(u,v),c in static.items()if pos[u]<pos[v])+z+sum(ro[pos[u]]for u,ro in rows.items())
     assert money==F[k];stat['actual_joint_observation_tariffs_repriced']+=1
    masks=list(sets(qs))if n<=4 else[()] + [tuple(e for e in qs if r.random()<p)for p in(.15,.3,.55,.8,1)]
    irem=lambda ar:[ar[i]-ar[j]for i,j in remidx]
    fp=irem(F);cs={e:irem([int(a[e[0]]<a[e[1]])for a in at])for e in qs};min_st=sum(w.values())+1
    for Q in masks:
     q=set(Q);result=J.nonlinear(q);b={};ok=True
     for p,c in zip(at,F):
      k=tuple(p[u]for u in M)+tuple(p[a]<p[b]for a,b in Q)
      if k in b and b[k]!=c:ok=False;break
      b[k]=c
     assert ok==(result is None);stat['arbitrary_nonlinear_joint_and_bit_queries']+=1
     if result is not None:
      a,b=J.witness(result);pos=lambda word:tuple(word.index(u)for u in M)+tuple(word.index(u)<word.index(v)for u,v in Q)
      assert all(x in pi for x in map(tuple,[a,b]))and pos(a)==pos(b)and pairfee(V,a)!=pairfee(V,b);stat['literal_two_or_three_position_cheap_counters']+=1
     span=inspan([cs[e]for e in Q],fp);claim=J.static(allow=q);assert (claim is not None)==span;stat['exact_scalar_subspace_tests']+=1
     if span:min_st=min(min_st,sum(w[e]for e in Q))
    if n<=4:
     assert min_st==sum(w[e]for e in static);stat['all_subsets_optimal_scalar_cost']+=1
 return dict(stat)
if __name__=='__main__':print(json.dumps(run(),indent=1))
