from itertools import product
from pathlib import Path
from math import exp,log
import hashlib

def construct(k,save):
 n=9*k
 L=1
 O=[1]*n;P=[1]*n
 W=[(i,i) for i in range(n)]
 S={}
 # Put cheap switches before expensive switches: a one-label prefix keeps none of them.
 quality=[(50,5),(20,100),(75,62)]
 geometry=[(2,1,1,3),(1,3,2,1),(1,1,2,2)]
 bands=[]
 for h in range(3*k):
  i=3*h
  W[i]=W[i+1]=(i,i+1)
  t=h//k
  O[i],P[i],O[i+1],P[i+1]=geometry[t]
  S[i,i+1],S[i+1,i]=quality[t]
  bands.append((i,i+1))
 A=list(range(n))
 def order(bits):
  z=A[:]
  for b,(i,j) in zip(bits,bands):
   if b:z[i],z[j]=z[j],z[i]
  return z
 def measure(z):
  pre=L;c=0;g=100
  pos={x:i for i,x in enumerate(z)}
  assert len(pos)==n and all(W[x][0]<=i<=W[x][1] for x,i in pos.items())
  for x in z:
   c+=pre*P[x]+O[x];pre+=O[x]
  g+=sum(S.get((x,y),0) for x,y in zip(z,z[1:]))
  return c,g
 B,ga=measure(A)
 def value(c,g):return 100*g/(100+100*(n-1))*exp(-c/B)
 z=order([1]*(2*k)+[0]*k)
 bb=order([1]*(3*k))
 ca,ga=measure(A);cb,gb=measure(bb);cz,gz=measure(z)
 assert ca==cb==cz==B and gz>max(ga,gb)
 for h in range(3*k):
  x=measure(order([i==h for i in range(3*k)])); assert x[0]>B or value(*x)<value(ca,ga)
 # Compare independent linear full-scoring scorer with closed form throughout each count fiber.
 for lo,hi,spare in product(range(k+1),repeat=3):
  c=B+5*(hi-lo)
  if c>B:continue
  g=ga+80*hi-45*lo-13*spare
  assert (hi==lo==k and spare==0) or value(c,g)<value(cz,gz)
 if k<=3:
  best=max((value(c,g),bits) for bits in product(range(2),repeat=3*k) for c,g in [measure(order(bits))] if c<=B)
  assert best==(value(cz,gz),tuple([1]*(2*k)+[0]*k))
 print(f'n={n} raw_circles={3*k} max_live=1 B={B} A(g={ga},score={value(ca,ga):.12g}) B_parent(g={gb},score={value(cb,gb):.12g}) oracle(g={gz},score={value(cz,gz):.12g})')
 if save:
  f=Path(f'frontier-{n}.in')
  with f.open('w') as fh:
   print(n,L,B,file=fh)
   for i in A:print(100 if i==0 else 0,O[i],P[i],1,file=fh)
   for i in A:print(*(S.get((i,j),0) for j in A),file=fh)
   for i in A:print(*([0]*n),file=fh)
   print(0,file=fh)
   for l,r in W:print(l+1,r+1,file=fh)
  for nm,x in [('A',A),('B',bb),('oracle',z)]:
   Path(f'frontier-{n}.{nm}').write_text(' '.join(str(i+1) for i in x)+'\n')

if __name__=='__main__':
 for k in [1,2,3,40,55]:construct(k,k in [1,40,55])
