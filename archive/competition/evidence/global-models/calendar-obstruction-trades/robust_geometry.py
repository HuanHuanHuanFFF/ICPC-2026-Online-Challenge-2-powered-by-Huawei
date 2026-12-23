"""Common-exterior role compilation for the actual labeled DAG and interval dates.
Per-role absolute bounds optional. The plain EDF runner handles ordered roles;
for other required contiguous role words feed the compiled instance to the
separate ordered-words oracle (or pin their physical roles).
"""
from heapq import heappush,heappop
from itertools import combinations,permutations
def edf(n,E,W):
 out=[[]for _ in range(n)];ind=[0]*n;lo=[a for a,b in W];hi=[b for a,b in W]
 for a,b in set(E):out[a].append(b);ind[b]+=1
 q=[i for i,x in enumerate(ind)if not x];ts=[]
 for v in q:
  ts.append(v)
  for w in out[v]:
   lo[w]=max(lo[w],lo[v]+1);ind[w]-=1
   if not ind[w]:q.append(w)
 if len(ts)!=n:return None
 for v in ts[::-1]:
  for w in out[v]:hi[v]=min(hi[v],hi[w]-1)
 if any(a>b for a,b in zip(lo,hi)):return None
 ls=sorted(range(n),key=lambda i:lo[i]);k=0;H=[];pi=[]
 for t in range(n):
  while k<n and lo[ls[k]]<=t:heappush(H,(hi[ls[k]],ls[k]));k+=1
  if not H or H[0][0]<t:return None
  pi.append(heappop(H)[1])
 return tuple(pi)
def compile_roles(n,E,W,patterns,pins=None,extra_role_edges=()):
 base=tuple(patterns[0]);marked=set(base);k=len(base);assert all(len(p)==k and set(p)==marked for p in patterns)
 orders=[{v:i for i,v in enumerate(s)}for s in patterns];el={v:min(q[v]for q in orders)for v in base};la={v:max(q[v]for q in orders)for v in base}
 V=list(W);G=set(zip(base,base[1:]));pins=pins or {}
 for i,a in enumerate(base):
  l,r=pins.get(i,(0,n-1));V[a]=(max(l,max(W[p[i]][0]for p in patterns)),min(r,min(W[p[i]][1]for p in patterns)))
  if V[a][0]>V[a][1]:return None
 for i,j in E:
  if i in marked and j in marked:
   if any(o[i]>=o[j]for o in orders):return None
  elif i in marked:G.add((base[la[i]],j))
  elif j in marked:G.add((i,base[el[j]]))
  else:G.add((i,j))
 for a,b in extra_role_edges:G.add((base[a],base[b]))
 return G,V
def robust(n,E,W,P,pins=None):
 R=compile_roles(n,E,W,P,pins)
 if R is None:return None
 pi=edf(n,*R)
 if pi is None:return None
 m=set(P[0]);ans=[]
 for p in P:
  q=iter(p);ans.append(tuple(next(q)if u in m else u for u in pi))
 return ans
def windows_legal(pi,E,W):
 ix={x:i for i,x in enumerate(pi)};return len(ix)==len(W) and all(W[x][0]<=i<=W[x][1]for i,x in enumerate(pi))and all(ix[u]<ix[v]for u,v in E)
