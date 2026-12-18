from itertools import permutations,combinations
from random import Random
from math import gcd
R=Random(6743)
seen=words=levels=forced=multiband=packed=shared=tiers=0
for trial in range(850):
 n=R.randrange(3,9); root=list(range(n));R.shuffle(root);pos={x:i for i,x in enumerate(root)}
 O=[R.randrange(20)*3 for _ in root]; P=[R.randrange(1,8) for _ in root]
 F={(x,y) for x,y in combinations(root,2) if R.randrange(5)==0}
 W=[(R.randrange(pos[x]+1) if R.randrange(2) else 0,R.randrange(pos[x],n) if R.randrange(2) else n-1) for x in range(n)]
 legal=[]
 def fee(q):return sum(O[x]*P[y] for x,y in combinations(q,2))
 for q in permutations(root):
  p={x:i for i,x in enumerate(q)}
  if all(p[x]<p[y] for x,y in F) and all(W[x][0]<=p[x]<=W[x][1] for x in p):legal.append((q,fee(q)))
 B=min(c for _,c in legal)+R.randrange(41)
 feasible=[(q,c) for q,c in legal if c<=B]
 def close(F):
  F=set(F)
  for k in root:
   for x in root:
    for y in root:
     if (x,k) in F and (k,y) in F:F.add((x,y))
  return F
 T=close(F)
 pairs=[(x,y) if O[x]*P[y]<O[y]*P[x] else (y,x) for x,y in combinations(range(n),2)]
 d={(x,y):O[y]*P[x]-O[x]*P[y] for x,y in pairs}
 floor=sum(O[x]*P[y] for x,y in pairs)
 need=sum(d[x,y] for x,y in pairs if (y,x) in T or W[y][1]<W[x][0])
 slack=B-floor-need; assert slack>=0
 U=set(F)|{(x,y) for x,y in pairs if d[x,y]>slack and (y,x) not in T and W[y][1]>=W[x][0]}
 # Independent Kahn; neither feasible answer used to choose tie break.
 work=set(root); Q=[]
 while work:
  y=next(x for x in sorted(work) if not any(z in work and (z,x) in U for z in root))
  Q.append(y);work.remove(y)
 C=close(U); l=[a for a,_ in W];r=[b for _,b in W]
 for x in Q:
  for y in root:
   if (x,y) in U:l[y]=max(l[y],l[x]+1)
 for x in Q[::-1]:
  for y in root:
   if (x,y) in U:r[x]=min(r[x],r[y]-1)
 Q=sorted(Q,key=lambda x:l[x])
 assert all(Q.index(x)<Q.index(y) for x,y in U)
 group={};g=0;end=0
 for i,x in enumerate(Q):
  end=max(end,*([i]+[j for j,y in enumerate(Q) if j>i and (x,y) not in C and r[x]>=l[y]]))
  group[x]=g
  if end==i:g+=1
 multiband+=g>1
 A={}; floor0=floor
 for x,y in pairs:
  if group[x]>group[y] or (group[x]==group[y] and ((y,x) in C or r[y]<l[x])):floor0+=d[x,y]
  elif d[x,y] and group[x]==group[y] and (x,y) not in C and r[x]>=l[y]:A[x,y]=d[x,y]
 orig=A.copy()
 terms=[]; paid=0; rank=sorted(root,key=lambda x:(O[x]/P[x],x))
 for b in range(g):
  z= [x for x in rank if group[x]==b]
  for width in range(2,len(z)):
   for i in range(len(z)-width):
    j=i+width;x=z[i];y=z[j]
    if (y,x) not in C and r[y]>=l[x]:continue
    for k in range(i+1,j):
     t=z[k]
     m=min(A.get((x,t),0),A.get((t,y),0))
     if not m:continue
     A[x,t]-=m;A[t,y]-=m;paid+=m;terms.append((y,t,x,m))
 packed+=bool(terms); shared+=len(set(z[1] for z in terms))<len(terms); tiers+=len(terms)
 floor0+=paid
 unit=gcd(*A.values(),*(z[3] for z in terms)) or 1
 got=set()
 for q,c in feasible:
  p={x:i for i,x in enumerate(q)}
  assert all(p[x]<p[y] for x,y in U)
  assert all(l[x]<=p[x]<=r[x] for x in root)
  assert all(group[x]<=group[y] for x,y in zip(q,q[1:]))
  inc=sum(A.get((x,y),0) for y,x in combinations(q,2))+sum(m for y,t,x,m in terms if p[y]<p[t]<p[x])
  assert c==floor0+inc and inc%unit==0
  z=inc//unit;assert 0<=z<(B-floor0)//unit+1
  got.add(z);words+=1
 seen+=1;levels+=len(got);forced+=len(U-F)
print(seen, 'instances;',words,'feasible words;',levels,'summed represented levels;',forced,'budget arcs;',multiband,'multi-band cases;',packed,'packed;',shared,'stacked same middle;',tiers,'triads')
