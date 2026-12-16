"""Self-contained exact certificates; standard library only, no optimizer needed."""
from itertools import combinations,permutations

def validate(O,P,swaps,expected):
 a=tuple(range(len(O)));W=[(i,i)for i in a]
 for i,j in swaps:W[i]=W[j]=(i,j)
 def fee(q):return sum(O[i]*P[j]for i,j in combinations(q,2))
 def steps(q):
  for i,j in combinations(a,2):
   x,y=q[i],q[j]
   if W[x][0]<=j<=W[x][1] and W[y][0]<=i<=W[y][1]:
    p=list(q);p[i],p[j]=p[j],p[i];yield tuple(p)
 q=list(a)
 for i,j in swaps:q[i],q[j]=q[j],q[i]
 reach={a};layer={a}
 for _ in range(len(swaps)-1):
  layer={q for p in layer for q in steps(p)}
  reach|=layer
 reach.remove(a)
 delta=min(fee(p)-fee(a)for p in reach)
 x=fee(q)-fee(a)
 assert (len(reach),delta,x)==expected
 return expected

print(validate([9,0,0,84,3920,173],[2,1,10,17,1,11],[(0,3),(2,5)],(3,840,-840)))
print(validate([0,1443,14,0,13,279,0,0,0,0],[10,3,13,7,18,19,9,8,10,14],[(0,5),(2,7),(4,9)],(21,336,-336)))
