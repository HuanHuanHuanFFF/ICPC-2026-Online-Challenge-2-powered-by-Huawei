from itertools import product
from pathlib import Path
import math
def build(n,w):
 O=[1]*n;p=[1]*n;W=[(i,i) for i in range(n)]
 groups=[(0,w-1),(w,2*w-1),(2*w,3*w-1)]
 S=[[0]*n for _ in range(n)]
 for k,(i,j) in enumerate(groups):
  W[i]=W[j]=(i,j)
  O[i],p[i],O[j],p[j]=[(1,3,2,1),(2,1,1,3),(1,1,2,2)][k]
  u=i+1 if j>i+1 else j
  v=i+1 if j>i+1 else i
  S[i][u]=[20,50,75][k];S[j][v]=[100,5,62][k]
 a=list(range(n))
 def C(a):return sum(O[x]*p[y] for i,x in enumerate(a) for y in a[i+1:])+sum(O)+sum(p)
 B=C(a)
 with open(f'blind-{n}.in','w') as f:
  print(n,1,B,file=f)
  for i in a:print(100 if not i else 0,O[i],p[i],1,file=f)
  for x in S:print(*x,file=f)
  for i in a:print(*([0]*n),file=f)
  print(0,file=f)
  for l,r in W:print(l+1,r+1,file=f)
 Path(f'blind-{n}.root').write_text(' '.join(str(i+1) for i in a)+'\n')
 for b in product(range(2),repeat=3):
  z=a[:]
  for k,(u,v) in enumerate(groups):
   if b[k]:z[u],z[v]=z[v],z[u]
  print(n,b,C(z),math.log(100+sum(S[x][y] for x,y in zip(z,z[1:])))-C(z)/B,'legal',C(z)<=B)
for n,w in [(6,2),(126,42),(498,166)]:build(n,w)
