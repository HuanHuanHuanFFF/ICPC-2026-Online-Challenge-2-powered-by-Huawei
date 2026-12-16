"""Exact residual-SCC factorization of zero-excess ideals; toy integer oracle."""
from random import Random
from collections import deque
from itertools import combinations
R=Random(91754241);nchecks=zeros=nontrivial=maxSplit=0
for test in range(1400):
 n=R.randrange(3,10);P=[R.randrange(1,30)for _ in range(n)];edges=[];Z=[0]*n
 for a,b in combinations(range(n),2):
  if R.random()<.18:
   edges.append((a,b))
   v=R.randrange(1,10);Z[a]+=v;Z[b]-=v
 # Every planted DAG prefix has nonnegative excess; test some perturbed signs too.
 if test%2:
  for t in range(3):
   a,b=R.sample(range(n),2);v=R.randrange(1,10);Z[a]+=v;Z[b]-=v
 O=[z+40*p for z,p in zip(Z,P)];assert min(O)>=0
 zs=[sum(P)*o-sum(O)*p for o,p in zip(O,P)];s,t=n,n+1;D=[[0]*(n+2)for _ in range(n+2)]
 cap=sum(-z for z in zs if z<0)
 for i,z in enumerate(zs):
  if z<0:D[s][i]=-z
  else:D[i][t]=z
 for a,b in edges:D[b][a]=cap+1
 pre=[sum(1<<a for a,b in edges if b==i)for i in range(n)];SP=[0]*(1<<n)
 for a in range(1,1<<n):
  v=a&-a;SP[a]=SP[a^v]+zs[v.bit_length()-1]
 ideals=[a for a in range(1<<n)if all(not a>>i&1 or not pre[i]&~a for i in range(n))]
 flow=0
 while True:
  Q=deque([s]);parent={s:-1}
  while Q and t not in parent:
   i=Q.popleft()
   for j,v in enumerate(D[i]):
    if v>0 and j not in parent:parent[j]=i;Q.append(j)
  if t not in parent:break
  v=10**9;i=t
  while i!=s:v=min(v,D[parent[i]][i]);i=parent[i]
  i=t
  while i!=s:j=parent[i];D[j][i]-=v;D[i][j]+=v;i=j
  flow+=v
 best=min(SP[a]for a in ideals);assert best==flow-cap
 if best:continue
 zeros+=1
 reach=[[int(a==b or D[a][b]>0)for b in range(n)]for a in range(n)]
 for k in range(n):
  for a in range(n):
   for b in range(n):reach[a][b]|=reach[a][k]&reach[k][b]
 groups=[];old=set()
 for a in range(n):
  if a in old:continue
  v={b for b in range(n)if reach[a][b]and reach[b][a]};old|=v;groups.append(v)
 maxSplit=max(maxSplit,len(groups));nontrivial+=1<len(groups)<n
 for a in range(1<<n):
  closed=all(not a>>i&1 or not reach[i][j]or a>>j&1 for i in range(n)for j in range(n))
  actual=a in ideals and SP[a]==0
  assert actual==closed
  nchecks+=1
 for G in groups:
  assert sum(zs[i]for i in G)==0
  for a in range(1,1<<len(G)):
   I={x for j,x in enumerate(sorted(G))if a>>j&1}
   if all(not(b in I and x not in I and x in G)for x,b in edges):
    e=sum(zs[x]for x in I)
    # If a projected direct ideal of a group is neutral, no residual crossing;
    # only the empty and full group have that property.
    assert e>=0 and (e>0 or len(I)==len(G))
print('small graphs',test+1,'neutral roots',zeros,'proper nontrivial SCC partitions',nontrivial,'exact zero-ideal memberships',nchecks,'largest split',maxSplit)
