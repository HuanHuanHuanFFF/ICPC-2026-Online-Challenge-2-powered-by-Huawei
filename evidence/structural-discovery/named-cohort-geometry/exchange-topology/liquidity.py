"""Cartesian native rooms with an additive actual hard fee and reversible within-room moves."""
from itertools import permutations,combinations,product
from collections import deque

class Room:
 def __init__(self,cost,adj,word=None):
  self.c=tuple(cost);self.adj=tuple(tuple(sorted(z)) for z in adj);self.word=word;V=len(cost);self.V=V;assert V
  # Kruskal reconstruction tree of the local integer energy sublevels.
  uf=list(range(V));root=list(range(V));self.val=list(cost);self.rep=list(range(V));parent=[-1]*V
  def get(i):
   while uf[i]!=i:uf[i]=uf[uf[i]];i=uf[i]
   return i
  L=sorted((max(cost[i],cost[j]),i,j) for i in range(V)for j in adj[i] if i<j)
  for z,i,j in L:
   a,b=get(i),get(j)
   if a==b:continue
   u,v=root[a],root[b];t=len(parent);parent.extend([-1]);parent[u]=parent[v]=t;self.val.append(z);self.rep.append(min([self.rep[u],self.rep[v]],key=lambda k:(cost[k],k)))
   uf[b]=a;root[a]=t
  self.up=[parent]
  while (1<<len(self.up))<=len(parent):
   L=self.up[-1];self.up.append([L[t] if t>=0 else -1 for t in L])
 def component(self,i,T):
  if self.c[i]>T:return None
  h=i
  for L in self.up[::-1]:
   q=L[h]
   if q>=0 and self.val[q]<=T:h=q
  return h
 def path(self,i,j,T):
  assert self.c[i]<=T and self.c[j]<=T
  Q=[i];par={i:None}
  for x in Q:
   if x==j:break
   for y in self.adj[x]:
    if self.c[y]<=T and y not in par:par[y]=x;Q.append(y)
  if j not in par:return None
  P=[j]
  while P[-1]!=i:P.append(par[P[-1]])
  return tuple(P[::-1])

def native_room(w,E,O,p,q,L0):
 n=len(w);W=[pi for pi in permutations(range(n)) if all(l<=pi.index(v)<=r for v,(l,r)in enumerate(w))and all(pi.index(u)<pi.index(v)for u,v in E)];idx={pi:i for i,pi in enumerate(W)};cost=[];adj=[]
 for x in W:
  L=L0;c=0
  for u in x:c+=p[u]*L+q[u]*O[u];L+=O[u]
  cost.append(c);ne=[]
  for i,j in combinations(range(n),2):
   a=list(x);a[i],a[j]=a[j],a[i]
   if tuple(a) in idx:ne.append(idx[tuple(a)])
  adj.append(ne)
 return Room(cost,adj,W)

def invoice(rooms,x):return sum(t.c[i] for t,i in zip(rooms,x))
def close(rooms,initial,B,witness=False):
 xs=list(initial);m=[g.c[x] for g,x in zip(rooms,xs)];H=sum(m)
 if H>B:return None
 trace=[];save=[]
 def move(i,b,cap):
  if xs[i]!=b:
   if witness:
    p=rooms[i].path(xs[i],b,cap);assert p is not None
    trace.extend((i,v)for v in p[1:])
   xs[i]=b
 changed=True;rounds=0
 while changed:
  changed=False;rounds+=1
  for i,g in enumerate(rooms):
   cap=B-H+m[i];comp=g.component(initial[i],cap);u=g.rep[comp]
   if g.c[u]<m[i]:
    old=m[i];new=g.c[u];move(i,u,cap);m[i]=new;H+=new-old;changed=True;save.append((i,old-new))
 sig=[]
 for i,g in enumerate(rooms):
  cap=B-H+m[i];comp=g.component(initial[i],cap);u=g.rep[comp];assert g.c[u]==m[i];move(i,u,cap);sig.append(comp)
 return dict(anchor=tuple(xs),local_min=tuple(m),cluster_ids=tuple(sig),rounds_including_last=rounds,improvements=save,trace=trace)
def connect(rooms,x,y,B,witness=False):
 a=close(rooms,x,B,witness);b=close(rooms,y,B,witness)
 if a is None or b is None or a['cluster_ids']!=b['cluster_ids']:return False,()
 assert a['anchor']==b['anchor']
 if not witness:return True,()
 z=list(y);rev=[]
 for i,j in b['trace']:rev.append((i,z[i]));z[i]=j
 assert tuple(z)==b['anchor'];z=list(x);path=tuple(a['trace']+list(reversed(rev)))
 for i,j in path:assert j in rooms[i].adj[z[i]];z[i]=j;assert invoice(rooms,z)<=B
 assert tuple(z)==tuple(y)
 return True,path
def barrier(rooms,x,y):
 lo=max(invoice(rooms,x),invoice(rooms,y));hi=sum(max(g.c) for g in rooms)
 if not connect(rooms,x,y,hi)[0]:return None
 while lo<hi:
  mid=(lo+hi)//2
  if connect(rooms,x,y,mid)[0]:hi=mid
  else:lo=mid+1
 return lo
