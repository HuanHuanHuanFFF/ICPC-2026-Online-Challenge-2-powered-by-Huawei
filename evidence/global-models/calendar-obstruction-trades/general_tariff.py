"""Exact finite certificate of native task×physical-seat representability
for arbitrary actual DAG and interval windows (geometric domain, pre-budget).
At most O(n^4) ordinary geometry-oracle calls. Straight coefficient elimination
is a small proof reference, not a general n=500 speed claim.
"""
from robust_geometry import *
from fractions import Fraction as F
from math import gcd,lcm
from collections import Counter

def det(a,b):return a[0]*b[1]-a[1]*b[0]
def diff(a,b):return a[0]-b[0],a[1]-b[1]
def cash(pi,V):
 c=o=0
 for i in pi:c+=o*V[i][1];o+=V[i][0]
 return c
def event4(a,b,c,d):return ((a,c,b,d),(b,c,a,d),(a,d,b,c),(b,d,a,c))
def merge(dst,src,c):
 for i,v in src.items():
  u=dst.get(i,0)+c*v
  if u:dst[i]=u
  elif i in dst:del dst[i]
def certificate(V,E,W):
 n=len(V);F0=edf(n,E,W);stat=Counter()
 if F0 is None:return {'status':'empty','stats':dict(stat)}
 for a,b,c,d in combinations(range(n),4):
  for u,v,z,w in ((a,b,c,d),(a,c,b,d),(a,d,b,c)):
   if det(diff(V[u],V[v]),diff(V[z],V[w]))==0:continue
   for x,y,i,j in ((u,v,z,w),(z,w,u,v)):
    P=event4(x,y,i,j);stat['robust_mobile_crossing_queries']+=1;ans=robust(n,E,W,P)
    if ans is not None:
     assert all(windows_legal(p,E,W)for p in ans)
     val=cash(ans[0],V)+cash(ans[3],V)-cash(ans[1],V)-cash(ans[2],V)
     assert val==det(diff(V[x],V[y]),diff(V[i],V[j]))
     return dict(status='four-word-interlaced-context',positive=[ans[0],ans[3]],negative=[ans[1],ans[2]],value=val,stats=dict(stat))
 B={};source={};D=(n-1)**2;idx=0
 for u,v in combinations(range(n),2):
  overlap=range(max(W[u][0],W[v][0]),min(W[u][1],W[v][1])+1)
  for s,t in combinations(overlap,2):
   stat['common_two_placement_queries']+=1;ans=robust(n,E,W,((u,v),(v,u)),{0:(s,s),1:(t,t)})
   if ans is None:continue
   pp,mm=ans;stat['live_endpoint_rectangles']+=1
   rhs=F(cash(pp,V)-cash(mm,V));row={i*(n-1)+j:F(h)for i,j,h in ((u,s,1),(v,t,1),(u,t,-1),(v,s,-1))if i<n-1 and j<n-1}
   raw_id=idx;idx+=1;com={raw_id:F(1)}
   for pivot in sorted(B):
    w=row.get(pivot)
    if w:
     aa,bb,cc=B[pivot];merge(row,aa,-w);rhs-=w*bb;merge(com,cc,-w)
   if row:
    piv=min(row);inv=1/row[piv];B[piv]=({i:x*inv for i,x in row.items()},rhs*inv,{i:x*inv for i,x in com.items()})
    source[raw_id]=(pp,mm)
   elif rhs:
    source[raw_id]=(pp,mm);scale=lcm(*(v.denominator for v in com.values()));raw={k:int(v*scale)for k,v in com.items()};g=0
    for h in raw.values():g=gcd(g,abs(h))
    raw={k:v//g for k,v in raw.items()};z=[(s,*source[k])for k,s in sorted(raw.items())]
    check=Counter();contrast=0
    for s,p,m in z:
     contrast+=s*(cash(p,V)-cash(m,V))
     for j,(a,b)in enumerate(zip(p,m)):check[j,a]+=s;check[j,b]-=s
    assert not any(check.values())and contrast and len(z)<=D+1
    return dict(status='rectangle-linear-circuit',terms=z,value=contrast,stats=dict(stat))
 x=[F(0)]*D
 for j,(rr,bb,_cc) in sorted(B.items(),reverse=True):x[j]=bb-sum(vv*x[k]for k,vv in rr.items()if k!=j)
 T=[[x[i*(n-1)+j]if i<n-1 and j<n-1 else F(0)for j in range(n)]for i in range(n)]
 off=cash(F0,V)-sum(T[x][t]for t,x in enumerate(F0));stat['independent_rectangles']=len(B)
 return dict(status='exact-tariff',T=T,offset=off,stats=dict(stat))
