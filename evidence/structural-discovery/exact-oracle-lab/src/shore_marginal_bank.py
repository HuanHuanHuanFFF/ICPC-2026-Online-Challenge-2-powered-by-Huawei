"""Many finite, already listed fixed-word stable-shore schedules: true original accounting."""
from itertools import combinations,combinations_with_replacement
from fractions import Fraction as Fr
from functools import reduce
from math import gcd,lcm
import collections
from shore_rank_price import det

def prefix(s,m):
 k=0;r=[0];u=set(s)
 for i in range(m):k+=i in u;r.append(k)
 return tuple(r)
def selected(z):return tuple(i for i,(x,y)in enumerate(zip(z,z[1:]))if y==x+1)
def bankq(rows,m):
 z=[prefix(s,m)for s in rows];cols=[sorted(a)for a in zip(*z)];w=tuple(selected(t)for t in zip(*cols))
 assert all(len(s)==len(rows[0])for s in w)
 return w
def rankhist(ss):return tuple(tuple(sorted(q))for q in zip(*ss))
def jobhist(physical):
 n=len(physical[0]);out=[[]for _ in range(n)]
 for w in physical:
  for j,u in enumerate(w):out[u].append(j)
 return tuple(tuple(sorted(x))for x in out)
def relative_cov(k,old,new):
 n=len(old);assert n==len(new)and rankhist(old)==rankhist(new)
 z=[prefix(x,k.m)for x in old];y=[prefix(x,k.m)for x in new]
 return sum(t*(sum(b[i+1]*b[j+1]for b in y)-sum(b[i+1]*b[j+1]for b in z))for i,j,t in k.curl)
def pairkey(s,t):
 return tuple((min(x,y),max(x,y))for x,y in zip(s,t))
def packedkeys(ss,kmax):
 # For a fixed named population size <=Kmax, counts at every selected-rank/name
 # must match. Use base>Kmax digits; additions cannot carry.
 m=max((max(x,default=0)for x in ss),default=0)+1;step=(kmax+1).bit_length()
 return [sum(1<<(step*(r*m+i))for r,i in enumerate(x))for x in ss]
def trades(ss,cc,t):
 if len(ss)<=1:return dict(span=0,total=0,types=0,witness=None)
 keys=packedkeys(ss,t);r={};big=0;win=None;total=0
 for v in combinations_with_replacement(range(len(ss)),t):
  key=sum(keys[i]for i in v);s=sum(cc[i]for i in v);total+=1
  if key not in r:r[key]=(s,s,v,v);continue
  a,b,lo,hi=r[key]
  if s<a:a=s;lo=v
  if s>b:b=s;hi=v
  r[key]=(a,b,lo,hi)
  if b-a>big:big=b-a;win=(lo,hi)
 if win is not None:assert rankhist([ss[i]for i in win[0]])==rankhist([ss[i]for i in win[1]])
 return dict(span=big,total=total,types=len(r),witness=win)
def singlecuts(ss,cc):
 cost=dict(zip(ss,cc));ix={s:i for i,s in enumerate(ss)};big=0;win=None
 for a,b in combinations(ss,2):
  for r in range(1,len(a)):
   if max(a[r-1],b[r-1])>=min(a[r],b[r]):continue
   c=a[:r]+b[r:];d=b[:r]+a[r:]
   if c not in cost or d not in cost:continue
   t=abs(cost[a]+cost[b]-cost[c]-cost[d])
   if t>big:big=t;win=(ix[a],ix[b],ix[c],ix[d])
 return dict(span=big,witness=win)
def Fit(ss,cc):
 import numpy as np
 from scipy.optimize import linprog
 if not ss:return None
 f=sorted({(r,i)for s in ss for r,i in enumerate(s)}|{(-1,-1)});ix={x:i for i,x in enumerate(f)}
 n=len(ss);k=len(f);A=[[int((r,i)==(-1,-1)or(s[r]==i))for r,i in f]for s in ss]
 ref=cc[0];y=[x-ref for x in cc]
 M=np.array(A,dtype=float);con=np.concatenate((M,-M),axis=0);con=np.column_stack((con,-np.ones(2*n)))
 lp=linprog([0]*k+[1],A_ub=con,b_ub=np.array(y+[-u for u in y],dtype=float),bounds=[(None,None)]*k+[(0,None)],method='highs')
 assert lp.success,lp.message
 # Rational upper bound: no reliance on numerical constraint tolerance. Rational
 # lower requires exactly zero signed mass for every original named rank.
 features=[[j for j,a in enumerate(row)if a]for row in A]
 for lim in [1000,10000,100000,1000000]:
  p=[Fr(float(z)).limit_denominator(lim)for z in lp.x[:-1]];D=lcm(*(x.denominator for x in p));pr=[int(v*D)for v in p]
  upper=Fr(max(abs(sum(pr[j]for j in row)-u*D)for row,u in zip(features,y)),D)
  dual=[Fr(float(a-b)).limit_denominator(lim)for a,b in zip(lp.ineqlin.marginals[:n],lp.ineqlin.marginals[n:])];E=lcm(*(x.denominator for x in dual));du=[int(z*E)for z in dual]
  good=all(sum(du[i]for i in range(n) if A[i][j])==0 for j in range(k));norm=sum(map(abs,du))
  if not good:continue
  lower=Fr(abs(sum(z*v for z,v in zip(du,y))),norm)if norm else Fr(0,1)
  assert lower<=upper
  if lower==upper:break
 else:
  lower=Fr(0);du=None;norm=0
 cap=norm//2 if norm else 0
 if cap:cap//=reduce(gcd,[abs(z)for z in du if z])
 w0=[(i,z)for i,z in enumerate(du or [])if z]
 return dict(lower=str(lower),upper=str(upper),exact=upper==lower,support=len(w0),empirical_size_one_dual=cap,primal_feature_num=pr,primal_den=D,ref=ref,dual_integer=w0)
