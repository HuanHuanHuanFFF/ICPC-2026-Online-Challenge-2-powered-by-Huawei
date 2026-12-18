from itertools import permutations, combinations
from random import Random

def det(a,b):return a[0]*b[1]-b[0]*a[1]
def cost(A,s):return sum(A[x][0]*A[y][1] for x,y in combinations(s,2))
rng=Random(114059);tests=words=0; exact=0; mixed=0; sharpened=0
for t in range(144):
 k=rng.randint(3,7);root=list(range(k));rng.shuffle(root)
 if t%3==0:
  dx,dy=rng.randint(-2,5),rng.randint(-2,5)
  A=[(70+dx*j,80+dy*j) for j in rng.choices(range(20),k=k)]
 elif t%3==1:
  A=[(70+3*j,80+4*j+rng.randint(-2,2)) for j in rng.choices(range(20),k=k)]
 else:
  A=[(rng.randrange(50001),rng.randint(1,10000)) for _ in root]
 r=rng.randrange(k);u=[det(a,A[r]) for a in A]
 E={(x,y):det(A[x],A[y])-u[x]+u[y] for x,y in combinations(root,2)}
 assert all(e==det((A[x][0]-A[r][0],A[x][1]-A[r][1]),(A[y][0]-A[r][0],A[y][1]-A[r][1])) for (x,y),e in E.items())
 nlo=sum(min(0,-v) for v in E.values());nhi=sum(max(0,-v) for v in E.values())
 full=cost(A,root); base=sum(i*u[x] for i,x in enumerate(root))
 allzero=all(x==0 for x in E.values());nonzero=False
 # At most one group for simplicity. In general choose edge-disjoint triples.
 if k>=4:
  # Anchor edge residuals are zero, so prefer a triangle with frustrated signs.
  for tr in combinations(root,3):
   T={xy:v for xy,v in E.items() if xy[0] in tr and xy[1] in tr}
   def rrr(s):
    p={x:i for i,x in enumerate(s)}
    return -sum(v for (x,y),v in T.items() if p[x]>p[y])
   vals=[rrr(s) for s in permutations(tr)]
   lo=min(vals)-sum(min(0,-v) for v in T.values())
   hi=max(vals)-sum(max(0,-v) for v in T.values())
   if lo or hi:
    nlo+=lo;nhi+=hi;sharpened+=1;break
 for s in permutations(root):
  d=cost(A,s)-full
  c_unary=base-sum(i*u[x] for i,x in enumerate(s))
  p={x:i for i,x in enumerate(s)}
  eps=-sum(v for (x,y),v in E.items() if p[x]>p[y])
  assert d-c_unary==eps and nlo<=eps<=nhi
  nonzero|=bool(eps)
  words+=1
 assert allzero!=nonzero
 exact+=allzero;mixed+=nonzero;tests+=1
print('cases',tests,'orders',words,'exact',exact,'nonlinear',mixed,'triangle sharpened',sharpened)
