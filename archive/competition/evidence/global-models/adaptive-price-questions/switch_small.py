from pathlib import Path
import sys,itertools
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'rank-exchange-tariff'))
from rank_tariff import *
from rank_check import literal_fit
from itertools import combinations
from collections import Counter,defaultdict
from random import Random
import json
def solve(rows,n):
 # Untuned exact integer elimination; last column is rhs.
 base={}
 for row in rows:
  v=row[:]
  for j in sorted(base):
   if not v[j]:continue
   e=base[j];t=v[j];u=e[j];g=gcd(abs(t),abs(u));t//=g;u//=g;v=[u*x-t*y for x,y in zip(v,e)]
   g=0
   for x in v:g=gcd(g,abs(x))
   if g>1:v=[x//g for x in v]
  j=next((i for i,x in enumerate(v)if x),None)
  if j==n:return False
  if j is not None:base[j]=v
 return True
def main():
 rng=Random(881962);c=Counter();ex=None
 for rep in range(72):
  n=rng.randrange(3,7);pr=rng.uniform(.08,.7);E=[e for e in combinations(range(n),2)if rng.random()<pr];V=[(rng.randrange(13),rng.randrange(1,21))for i in range(n)]
  if rep%5==0:V=[(2*i+5,i+4)for i in range(n)]
  ed=list(intervals(n,E));D=arrowsFromV(V);S=list(alltop(n,E));pp=[{x:i for i,x in enumerate(p)}for p in S];base=[[int(p[t]==u)for u in range(n)for t in range(n)]for p in S];cs=[truepair(p,V)for p in S]
  tri=[(a,b,d)for a,b,d in combinations(range(n),3)if (a,b)in ed and (a,d)in ed and(b,d)in ed];bad=[t for t in tri if D[t[0],t[1]]+D[t[1],t[2]]-D[t[0],t[2]]]
  cand={tuple(),tuple(ed),*{tuple(sorted(rng.sample(ed,rng.randrange(min(4,len(ed))+1))))for i in range(5)}}
  for Q in cand:
   hit=all(any(e in Q for e in combinations(t,2))for t in bad);branches=defaultdict(list)
   for p,ix in zip(S,pp):branches[tuple(int(ix[a]<ix[b])for a,b in Q)].append(p)
   raw=all(literal_fit(n,arr,lambda p:truepair(p,V))for arr in branches.values());assert raw==hit
   rr=[]
   for a,b,d in tri:
    sg={(a,b):1,(b,d):1,(a,d):-1};rr.append([sg.get(e,0)for e in Q]+[D[a,b]+D[b,d]-D[a,d]])
   sym=solve(rr,len(Q));rows=[xx+[int(ix[a]<ix[b])for a,b in Q]+[value]for xx,ix,value in zip(base,pp,cs)]
   raw2=solve(rows,n*n+len(Q));assert raw2==sym and(not sym or hit)
   if hit and not sym and ex is None:ex=dict(n=n,E=E,V=V,observed=Q,bad_triples=bad)
   c.update(candidate_question_sets=1,nonempty_answer_branches=len(branches),actual_order_rows_in_query_set=len(S),mode_switch_exact=hit,scalar_exact=sym,switch_succeeds_scalar_fails=hit and not sym)
  c['posets']+=1
 Path('small-switch-audit.json').write_text(json.dumps(dict(counts=dict(c),one_example=ex),indent=1)+'\n');print(c)
if __name__=='__main__':main()
