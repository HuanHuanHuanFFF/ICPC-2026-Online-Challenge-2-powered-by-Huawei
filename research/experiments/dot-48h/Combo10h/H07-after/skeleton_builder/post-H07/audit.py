from itertools import permutations
from random import Random
rng=Random(887104)
trial=valid=0
for inst in range(1200):
 n=rng.randint(8,18);R=list(range(n));rng.shuffle(R);p={x:t for t,x in enumerate(R)}
 D={(R[i],R[j]) for i in range(n) for j in range(i+1,n) if rng.random()<.14}
 reach=set(D)
 for z in R:
  reach|={(x,y) for x,y in [(x,y) for x,a in reach if a==z for b,y in reach if b==z]}
 L={x:max(0,p[x]-rng.randrange(n)) for x in R};H={x:min(n-1,p[x]+rng.randrange(n)) for x in R}
 S={(x,y):rng.randrange(1000) for x in R for y in R}
 A=[];J=R[:];rng.shuffle(J)
 for x in J:
  if all(abs(p[x]-p[y])>1 and (x,y) not in reach and (y,x) not in reach for y in A):A.append(x)
  if len(A)==5:break
 T=[p[x] for x in A]
 def seam(t,j):
  return (S[R[t-1],j] if t else 0)+(S[j,R[t+1]] if t<n-1 else 0)
 score=lambda r:sum(S[x,y] for x,y in zip(r,r[1:]))
 for s in permutations(A):
  trial+=1
  test=R[:]
  for t,j in zip(T,s):test[t]=j
  p2={x:i for i,x in enumerate(test)}
  bounds=all(max([L[x]]+[p[y]+1 for y,z in D if z==x])<=t<=min([H[x]]+[p[z]-1 for y,z in D if y==x]) for t,x in zip(T,s))
  real=all(L[x]<=p2[x]<=H[x] for x in R) and all(p2[x]<p2[y] for x,y in D)
  assert bounds==real
  valid+=real
  assert sum(seam(t,j)-seam(t,R[t]) for t,j in zip(T,s))==score(test)-score(R)
print('audited',trial,'assignments; true legal',valid,'; time/DAG criterion and adjacency scores agree')
