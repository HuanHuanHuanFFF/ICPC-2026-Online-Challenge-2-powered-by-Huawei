"""Optimal precedence-chain clock observations and static named-order residuals.
No scoring, official/third-party data or external dependencies."""
from collections import Counter
from itertools import combinations
def det(v,w):return v[0]*w[1]-v[1]*w[0]
def closure(n,E):
 out=[[]for _ in range(n)];deg=[0]*n
 for u,v in E:out[u].append(v);deg[v]+=1
 top=[u for u in range(n)if not deg[u]]
 anc=[0]*n;desc=[0]*n
 for u in top:
  for v in out[u]:
   anc[v]|=anc[u]|(1<<u);deg[v]-=1
   if not deg[v]:top.append(v)
 if len(top)!=n:raise ValueError('not a DAG')
 for u in reversed(top):
  for v in out[u]:desc[u]|=desc[v]|(1<<v)
 return top,anc,desc
def pairfee(V,pi):
 c=o=0
 for u in pi:c+=o*V[u][1];o+=V[u][0]
 return c
class Basis:
 """Tie-breaks optimal quoted weight by minimizing number of marked clocks.
 Comparison weights w>=0; default one per pair. Additional marked-clock costs
 can be charged in DP criterion by passing nonnegative clockcost.
 """
 def __init__(self,V,E,weights=None,clockcost=None):
  n=self.n=len(V);self.V=V;top,anc,desc=closure(n,E);self.top,self.anc,self.desc=top,anc,desc
  W=self.W={};N=[[]for u in V];base=0;self.dif={}
  for u,v in combinations(range(n),2):
   if ((anc[u]|desc[u])>>v)&1:continue
   a=(anc[u]|anc[v]).bit_count();b=n-2-(desc[u]|desc[v]).bit_count();assert a<=b
   c=det(V[u],V[v]);w=1 if weights is None else weights[u,v];assert w>=0
   W[u,v]=w;self.dif[u,v]=c;N[u].append((a,b,v,c,w));N[v].append((a,b,u,-c,w))
   if c:base+=w
  self.groups=[];self.gain=[]
  for u,items in enumerate(N):
   gs=[];group=[];r=-1
   for e in sorted(items):
    a,b,_,_,_=e
    if a>r:
     if group:gs.append(group)
     group=[];r=b
    else:r=max(r,b)
    group.append(e)
   if group:gs.append(group)
   gg=[];g=0
   for group in gs:
    f=Counter()
    for a,b,v,c,w in group:f[c]+=w
    # Include zero even if not present; stable cheapest-hygiene tie vs 0.
    f[0]+=0;z=min(f,key=lambda h:(-f[h],h!=0,abs(h),h));g+=f[z]-f[0];gg.append((group,z))
   self.groups.append(gg);self.gain.append(g)
  charge=clockcost or [0]*n
  if any(c<0 for c in charge):raise ValueError('clockcost negative')
  best=[(0,0)]*n;prev=[-1]*n;globalbest=(0,0);last=-1
  for u in top:
   most=(0,0);pred=-1;bits=anc[u]
   while bits:
    low=bits&-bits;v=low.bit_length()-1;bits-=low
    if best[v]>most:most=best[v];pred=v
   best[u]=(most[0]+self.gain[u]-charge[u],most[1]-1);prev[u]=pred
   if best[u]>globalbest:globalbest=best[u];last=u
  chain=[]
  while last>=0:chain.append(last);last=prev[last]
  self.base=base;self.best=globalbest;self.chain=chain[::-1];self.clocking=sum(charge[u]for u in self.chain)
  self.U,self.H,self.offset=self.fit(self.chain);self.paid=sum(self.W[e]for e in self.H);assert self.paid+self.clocking==self.base-self.best[0]
 def fit(self,L):
  n=self.n;d={u:[0]*(n-1)for u in L};h={e:z for e,z in self.dif.items()if z}
  assert all(self.anc[v]>>u&1 for u,v in zip(L,L[1:]))
  for u in L:
   for group,z in self.groups[u]:
    a=min(e[0]for e in group);b=max(e[1]for e in group);d[u][a:b+1]=[z]*(b-a+1)
    for _,_,v,c,w in group:
     e=tuple(sorted([u,v]));res=(c-z)*(1 if u<v else -1)
     if res:h[e]=res
     else:h.pop(e,None)
  U={}
  for u,ds in d.items():
   row=[0]*n
   for t in range(n-2,-1,-1):row[t]=row[t+1]+ds[t]
   U[u]=row
  at={u:i for i,u in enumerate(self.top)};k=pairfee(self.V,self.top)-sum(row[at[u]]for u,row in U.items())-sum(c for(u,v),c in h.items()if at[u]<at[v]);return U,h,k
 def value(self,pi):
  at={u:i for i,u in enumerate(pi)}
  return self.offset+sum(row[at[u]]for u,row in self.U.items())+sum(c for (u,v),c in self.H.items()if at[u]<at[v])
