from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'rank-exchange-tariff'))
from rank_tariff import RankTariff,arrowsFromV
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'calendar-obstruction-trades'))
from robust_geometry import edf
def propagated(n,E,W):
 out=[[]for i in range(n)];ins=[0]*n;L=[x for x,y in W];R=[y for x,y in W]
 for i,j in E:out[i].append(j);ins[j]+=1
 Q=[i for i in range(n)if ins[i]==0]
 for i in Q:
  for j in out[i]:
   L[j]=max(L[j],L[i]+1);ins[j]-=1
   if not ins[j]:Q.append(j)
 if len(Q)!=n:return None
 for i in Q[::-1]:
  for j in out[i]:R[i]=min(R[i],R[j]-1)
 if any(l>r for l,r in zip(L,R)):return None
 return list(zip(L,R)),Q

def recognize(V,E,W,global_all=False):
 n=len(V);q=propagated(n,E,W)
 if q is None or edf(n,E,W)is None:return 'empty',{}
 rang,TOrd=q;R=RankTariff(n,E,arrowsFromV(V))
 if R.g:return 'not-poset-additive',dict(gcd=R.g)
 ds=[]
 for t,d in enumerate(R.z):
  parent=list(range(n))
  def f(i):
   while i!=parent[i]:parent[i]=parent[parent[i]];i=parent[i]
   return i
  for (a,b),(lo,hi)in R.E.items():
   if lo<=t<=hi:
    p,q=f(a),f(b)
    if p!=q:parent[p]=q
  comp=[f(i)for i in range(n)];active=[]
  for a,b in E:
   if global_all or rang[b][0]<=t<rang[a][1]:
    active.append((comp[b],comp[a],d[b]-d[a],a,b))
  cp=set(comp);dist=[0]*n;prev={}
  for step in range(len(cp)):
   changed=None
   for u,v,w,a,b in active:
    if dist[v]>dist[u]+w:dist[v]=dist[u]+w;changed=v;prev[v]=(u,v,w,a,b)
   if changed is None:break
  else:
   v=changed
   for _ in cp:v=prev[v][0]
   start=v;cir=[]
   while not cir or v!=start:e=prev[v];cir.append(e);v=e[0]
   cir.reverse();assert sum(e[2]for e in cir)<0
   return 'negative-price-cycle',dict(rank=t,cycle=cir)
  dnew=[d[i]+dist[comp[i]]for i in range(n)]
  assert all(dnew[a]-dnew[b]==arrowsFromV_i(V,a,b)for(a,b),(lo,hi)in R.E.items()if lo<=t<=hi)
  assert all(dnew[a]<=dnew[b]for _,__,___,a,b in active);ds.append(dnew)
 tab=[[0]*n for _ in V]
 for t in range(n-2,-1,-1):
  for i in range(n):tab[i][t]=tab[i][t+1]+ds[t][i]
 return 'exact-monge',dict(table=tab,rank_differences=ds,propagated=rang)
def arrowsFromV_i(V,i,j):return V[i][0]*V[j][1]-V[j][0]*V[i][1]
def uncross(word,E):
 p=list(word);steps=[];ix={u:i for i,u in enumerate(p)}
 # Use ANY originally ordered but inverted pair (not merely adjacent). Consistent
 # topological-rank inversion number strictly decreases at every exchange.
 while True:
  e=next(((a,b)for a,b in E if ix[a]>ix[b]),None)
  if e is None:break
  a,b=e;i,j=ix[a],ix[b];p[i],p[j]=b,a;ix[a],ix[b]=j,i;steps.append((a,b))
 return p,steps
