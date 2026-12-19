from unary_rent import *
from itertools import permutations
from random import Random
import json
def run():
 rng=Random(224683);ct=Counter()
 for k in range(130):
  n=3+k%5;seed=list(range(n));rng.shuffle(seed);pos={u:i for i,u in enumerate(seed)};W=rng.sample(seed,rng.randint(1,min(n,3)))
  w=[(rng.randint(0,pos[u]),rng.randint(pos[u],n-1))for u in range(n)];D=[(u,v)for i,u in enumerate(seed)for v in seed[i+1:] if rng.random()<.13];O=[rng.randrange(18)for _ in seed];p=[rng.randint(1,7)for _ in seed];q=[1]*n
  prs=[pi for pi in permutations(range(n))if all(l<=pi.index(u)<=r for u,(l,r)in enumerate(w))and all(pi.index(u)<pi.index(v)for u,v in D)and any(tuple(pi[i:i+len(W)])==tuple(W)for i in range(n-len(W)+1))]
  for F in [WordFlow.native(O,p,q,1,D),WordFlow(n,D,[(u,v,rng.randrange(1,6))for i,u in enumerate(seed)for v in seed[i+1:]if rng.random()<.5])]:
   ob=at_first_rent(F,W,w)
   if ob.get('raw_word_dag_impossible'):assert not prs;continue
   vals=[F.value(pi)for pi in prs];target=ob['bare_minimum_unary_fee_or_loss'];assert ob['raw_equality_exists']==(target in vals) and all(x>=target for x in vals)
   if ob['raw_equality_exists']:assert F.value(ob['witness'])==min(vals);ct['true_equality_attained']+=1
   else:
    if vals:assert ob['improved_admissible_raw_lower']<=min(vals);ct['strict_raw_date_or_conflict_gaps']+=1
   ct['original_equality_oracles_checked']+=1
 return dict(ct)
if __name__=='__main__':print(json.dumps(run(),indent=2))
