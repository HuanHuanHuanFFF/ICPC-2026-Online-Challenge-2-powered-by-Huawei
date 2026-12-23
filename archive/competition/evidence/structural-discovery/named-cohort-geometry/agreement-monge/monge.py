"""Exact marker rent and zero-exterior-violation rent on original physical slots."""
from itertools import combinations
from math import inf
from bisect import bisect_left,bisect_right
def poset(A,B):
 n=len(A);rk={v:j for j,v in enumerate(B)};return {(u,v)for i,u in enumerate(A)for v in A[i+1:]if rk[u]<rk[v]}
def debt(pi,P,mark=None,outside=None):
 ix={v:j for j,v in enumerate(pi)}
 return sum(ix[u]>ix[v]for u,v in P if (mark is None or u in mark or v in mark)and (outside is None or (u in outside and v in outside)))
def hungarian(a):
 """Square finite integer Hungarian; exact dual validated on all entries."""
 n=len(a)
 if not n:return [],0,([],[])
 INF=10**50;u=[0]*(n+1);v=[0]*(n+1);p=[0]*(n+1);way=[0]*(n+1)
 for i in range(1,n+1):
  p[0]=i;j0=0;mn=[INF]*(n+1);used=[False]*(n+1)
  while True:
   used[j0]=True;i0=p[j0];delta=INF;j1=-1
   for j in range(1,n+1):
    if used[j]:continue
    cur=a[i0-1][j-1]-u[i0]-v[j]
    if cur<mn[j]:mn[j]=cur;way[j]=j0
    if mn[j]<delta:delta=mn[j];j1=j
   assert j1>=1
   for j in range(n+1):
    if used[j]:u[p[j]]+=delta;v[j]-=delta
    else:mn[j]-=delta
   j0=j1
   if p[j0]==0:break
  while True:
   j1=way[j0];p[j0]=p[j1];j0=j1
   if j0==0:break
 assigned=[None]*n
 for j in range(1,n+1):assigned[p[j]-1]=j-1
 cost=sum(a[i][j]for i,j in enumerate(assigned));assert sum(u[1:])+sum(v[1:])==cost
 assert all(u[i+1]+v[j+1]<=a[i][j]for i in range(n)for j in range(n));return assigned,cost,(u[1:],v[1:])
def native(pi,w,D,pins):
 n=len(w);t={v:i for i,v in enumerate(pi)}
 return set(t)==set(range(n)) and all(w[u][0]<=t[u]<=w[u][1]for u in t)and all(t[u]<t[v]for u,v in D)and all(t[u]==j for u,j in pins.items())
def charge(x,t,P,pins):
 return sum(((u,x)in P) if j>t else ((x,u)in P) for u,j in pins.items())
def fixed(A,B,D,w,pins,mode):
 n=len(A);P=poset(A,B);assert D<=P;M=set(pins);ext=[i for i in A if i not in M];m=len(ext);ts=sorted(set(range(n))-set(pins.values()))
 if len(ts)!=m or any(not(0<=j<n and w[u][0]<=j<=w[u][1])for u,j in pins.items()):return None
 if any(pins[a]>=pins[b]for a,b in D if a in M and b in M):return None
 raw={u:[w[u][0],w[u][1]]for u in ext}
 for a,b in D:
  if a in M and b not in M:raw[b][0]=max(raw[b][0],pins[a]+1)
  elif b in M and a not in M:raw[a][1]=min(raw[a][1],pins[b]-1)
 l={u:bisect_left(ts,raw[u][0])for u in ext};r={u:bisect_right(ts,raw[u][1])-1 for u in ext};H={(a,b)for a,b in (D if mode=='native_marker_min'else P) if a not in M and b not in M};assert mode in ('native_marker_min','no_exterior_flips')
 for b in ext:
  for a in ext:
   if(a,b)in H:l[b]=max(l[b],l[a]+1)
 for a in reversed(ext):
  for b in ext:
   if(a,b)in H:r[a]=min(r[a],r[b]-1)
 if any(l[u]>r[u]for u in ext):return None
 scale=(m+1)**3;bad=(1+n)**8
 C=[[scale*charge(u,t,P,pins)+i*(m-1-s)if l[u]<=s<=r[u]else bad for s,t in enumerate(ts)]for i,u in enumerate(ext)]
 mt,z,_=hungarian(C)
 if any(C[i][s]==bad for i,s in enumerate(mt)):return None
 word=[None]*n
 for u,t in pins.items():word[t]=u
 for i,u in enumerate(ext):word[ts[mt[i]]]=u
 times={u:j for j,u in enumerate(word)};assert native(word,w,D,pins)and all(times[a]<times[b]for a,b in H)
 val=debt(word,P,M);internal=sum(pins[a]>pins[b]for a,b in P if a in M and b in M)
 assert (val-internal)==z//scale
 return dict(price=val,word=tuple(word),actual_full_debt=debt(word,P),isotone_after_raw=all(l[a]<=l[b]and r[a]<=r[b]for a,b in P if a not in M and b not in M),propagated={u:(l[u],r[u])for u in ext})
def single(A,B,W):
 n=len(A);P=poset(A,B);M=set(W);t={u:i for i,u in enumerate(W)};d=[(sum((u,x)in P for u in W),sum((x,u)in P for u in W),x)for x in A if x not in M];order=sorted(d,key=lambda z:(z[0]-z[1],A.index(z[2])));base=sum(a in M and b in M and t[a]>t[b]for a,b in P)+sum(y for x,y,u in d);curve=[base];ans=[]
 for z in order:curve.append(curve[-1]+z[0]-z[1])
 for s in range(len(order)+1):
  left={v for x,y,v in order[:s]};word=tuple(x for x in A if x in left)+tuple(W)+tuple(x for x in A if x not in left|M);assert debt(word,P)==curve[s];ans.append(word)
 return curve,ans
