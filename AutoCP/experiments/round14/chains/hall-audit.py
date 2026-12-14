from functools import lru_cache
from math import prod
from random import Random
rng=Random(141004)
states=transitions=0
for _ in range(350):
 n=rng.randint(2,10); x=list(range(n));rng.shuffle(x)
 deadline=[0]*n
 for i,y in enumerate(x,1):deadline[y]=rng.randint(i,n)
 @lru_cache(None)
 def ways(mask):
  t=n-mask.bit_count()+1
  if not mask:return 1
  return sum(ways(mask^(1<<y)) for y in range(n) if mask>>y&1 and deadline[y]>=t)
 for mask in range(1,1<<n):
  k=ways(mask)
  if not k:continue
  t=n-mask.bit_count()+1
  left=[y for y in range(n)if mask>>y&1]
  slack={z:z-t+1-sum(deadline[y]<=z for y in left) for z in range(t,n+1)}
  assert k==prod(slack[z]+1 for z in range(t,n))
  cap=min(z for z in slack if not slack[z]);states+=1
  for y in left:
   a=ways(mask^(1<<y));d=deadline[y]
   assert (a>0)==(d<=cap)
   if a:assert a*prod(slack[z]+1 for z in range(t,d))==k*prod(slack[z] for z in range(t,d))
   transitions+=1
print('valid_prefix_sets',states,'transitions',transitions)
