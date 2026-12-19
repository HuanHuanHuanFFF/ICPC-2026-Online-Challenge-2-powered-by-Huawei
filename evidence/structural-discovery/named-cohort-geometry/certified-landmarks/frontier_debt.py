"""All single-transition/native observables and normalized debt near the actual minimum."""
from landmarks import *
from math import gcd
from collections import Counter

class Debt:
 def __init__(self,A):
  self.A=A;n=A.n;N=A.num_states;F=[None]*N;T=[None]*N;F[A.start]=0;T[A.finish]=0
  for s in A.order:
   for j,old,new,c,g,r in A.rows[s]:
    z=F[s]+c
    if F[j] is None or z<F[j]:F[j]=z
  for s in reversed(A.order[:-1]):
   for j,old,new,c,g,r in A.rows[s]:
    if T[j] is not None:
     z=c+T[j]
     if T[s] is None or z<T[s]:T[s]=z
  self.F,self.T=F,T;self.floor=T[A.start];assert self.floor==F[A.finish]
  unit=0;second=None;self.edges=[[] for _ in A.rows]
  for s in A.order:
   if F[s] is None or T[s] is None:continue
   for j,old,new,c,g,r in A.rows[s]:
    if T[j] is None:continue
    debt=c+T[j]-T[s];assert debt>=0;unit=gcd(unit,debt);pen=F[s]+c+T[j]
    self.edges[s].append((j,old,new,debt,g,r,pen))
    if F[s]+T[s]==self.floor and debt>0 and (second is None or debt<second):second=debt
  self.unit=unit;self.second=second
 def observable(self):
  n=self.A.n;arc={};order={};seat={};states={}
  def put(m,k,x):
   if k not in m or x<m[k]:m[k]=x
  for s in self.A.order:
   h,M,last=self.A.key[s]
   if self.T[s] is None:continue
   put(states,(M,last),self.F[s]+self.T[s])
   for j,old,new,d,g,r,pen in self.edges[s]:
    if new<0:continue
    if old>=0:put(arc,(old,new),pen)
    put(seat,(new,M.bit_count()),pen)
    for u in bits(M):put(order,(u,new),pen)
  return dict(arc=arc,order=order,seat=seat,states=states)
 def at(self,B,obs=None):
  if B<self.floor:return None
  n=self.A.n;obs=obs if obs is not None else self.observable();or0=obs['order'];seats=obs['seat']
  r=[[(s,c) for (v,s),c in seats.items() if v==u and c<=B] for u in range(n)]
  F=[(n+t,n+t+1) for t in range(n)]
  for u in range(n):
   a=min(t for t,c in r[u]);b=max(t for t,c in r[u]);F.extend([(n+a,u),(u,n+b+1)])
   for v in range(n):
    if u!=v and or0.get((v,u),B+1)>B:F.append((u,v))
  return Events(n,F)
 def labels(self,slack,cap=1500000):
  A=self.A;delta=self.unit or 1;H=slack//delta;res=[{} for _ in A.rows];res[A.start][(0,0)]=(0,None);total=0;work=0;possible=[{} for _ in A.rows]
  for s in A.order:
   old=res[s];h=A.key[s][0];pk=old
   # Finite true native (d,G,R) labels. For fixed exact d keep largest G seen at increasing R.
   m={};best={}
   for (d,r),(g,back) in sorted(old.items()):
    if g<=best.get(d,-1):continue
    m[d,r]=(g,back);best[d]=g
   res[s]=m;total+=len(m)
   if total>cap:raise FrontierLimit('native Pareto label cap')
   for j,prev,u,dd,gg,rr,pen in self.edges[s]:
    if pen-self.floor>slack:continue
    dq=dd//delta;assert dq*delta==dd
    for (d,r),(g,bp) in m.items():
     if d+dq<=H:
      nr=r+rr;k=d+dq,nr;val=g+gg;work+=1
      if k not in res[j] or val>res[j][k][0]:res[j][k]=(val,(s,d,r,u))
  end=res[A.finish];lines=[(self.floor+d*delta,g,r,d) for (d,r),(g,bp) in end.items()]
  def retrieve(d,r):
   s=A.finish;q=[]
   while s!=A.start:
    p,d,r,v=res[s][d,r][1]
    if v>=0:q.append(v)
    s=p
   return tuple(reversed(q))
  return lines,retrieve,dict(gcd_all_native_cost_differences=self.unit,minimum_strictly_positive_complete_fee_gap=self.second,total_nondominated_exact_debt_risk_labels=total,admissible_extend_operations=work,final_labels=len(end),debt_buckets=len(set(x[3] for x in lines)))
