from word_flow import *
from itertools import permutations,combinations
from random import Random
from math import factorial
import json
def check():
 rng=Random(256503);c=Counter();date_gap=None
 for t in range(185):
  n=3+t%5;order=list(range(n));rng.shuffle(order);po={v:i for i,v in enumerate(order)};D=[(u,v) for i,u in enumerate(order) for v in order[i+1:]if rng.random()<.24];O=[rng.randrange(40)for i in order];p=[rng.randint(1,12)for i in order];q=[rng.randint(1,7)for i in order];L=3
  U=WordFlow.native(O,p,q,L,D);soft=[(u,v,rng.randrange(1,18))for i,u in enumerate(order)for v in order[i+1:]if rng.random()<.48];M=WordFlow(n,D,soft)
  w=[(rng.randrange(po[u]+1),rng.randrange(po[u],n)) for u in range(n)];allz=[pi for pi in permutations(range(n))if all(pi.index(a)<pi.index(b)for a,b in D)];P0=tuple(order[rng.randrange(n):]);W=rng.sample(range(n),rng.randint(1,min(3,n)))
  for s in [W,P0[:min(len(P0),3)]]:
   z=[pi for pi in allz if any(tuple(pi[i:i+len(s)])==tuple(s) for i in range(n-len(s)+1))]
   ma=M.solve(s);base=U.solve(s,False);r=U.solve(s,True,w);c['native_word_candidates']+=1
   if not z:assert ma is None and r is None;continue
   assert ma['lower']==ma['witness_cost']==min(M.value(pi) for pi in z);c['arbitrary_nonnegative_unanimity_exact']+=1
   def pay(pi):
    cc=L;tot=0
    for v in pi:tot+=p[v]*cc+O[v]*q[v];cc+=O[v]
    return tot
   cs={pi:pay(pi)for pi in z};assert all(v==U.value(pi)for pi,v in cs.items())
   f=min(cs.values());assert base['lower']<=r['lower']<=f<=r['witness_cost'] and r['witness_cost']==cs[r['geometry_word']]
   if max(r['exterior_scc_size_hist'],default=0)<=3:assert r['lower']==f;c['all_SCC_at_most_three_exact_native_fee']+=1
   c['triangle_reduction_strictly_raises_bound']+=r['lower']>base['lower'];c['exact_native_threshold_when_certified']+=r['lower']==r['witness_cost'];c['native_signed_cyclic_lower_check']+=1
   date=[(v,pi)for pi,v in cs.items() if all(l<=pi.index(u)<=rr for u,(l,rr) in enumerate(w))]
   if date:
    c['true_dated_conditional_bounds']+=1;assert r['lower']<=min(date)[0]
    if r['proves_true_original_min_with_dates']:assert r['lower']==min(date)[0]
    if min(date)[0]>r['lower'] and date_gap is None:date_gap=dict(n=n,O=O,p=p,q=q,L0=L,D=D,dates=w,word=s,open_lower=r['lower'],true_dated_min=min(date)[0],open_witness=r['geometry_word'],dated_witness=min(date)[1])
  c['self_built_native_models']+=1;c['raw_permutations']+=factorial(n)
 return dict(counts=dict(c),date_blind_strict_witness=date_gap)
def four():
 from probe_prefix import states
 n=4;E=[(0,1),(2,3)];O=[10,0,10,0];p=[1]*4;v=states(n,E,O,p);a,b=1,4;F=[v[x]for x in (a,b,a|b,a&b)];assert F==[40,40,50,40];return dict(n=n,D=E,O=O,p=p,stage='true pair-cost before constant L0/q',ideals=[a,b,a|b,a&b],fees=F,submodular_violation=F[2]+F[3]-F[0]-F[1],interpretation='two originally high→low chains; paying one price unit for jointly split chains')
if __name__=='__main__':print(json.dumps(dict(**check(),smallest_general_binary_submodularity_failure=four()),indent=2))
