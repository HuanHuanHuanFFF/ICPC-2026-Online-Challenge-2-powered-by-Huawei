"""Native balanced high→low chains on the two sides of a genuine pivotal job.
All capacities/monies/coefficients integer. Separable convex arc cost lin*f+quad*C(f,2).
"""
from random import Random
from fractions import Fraction
from heapq import heappush,heappop
from math import comb,exp
from collections import Counter
class Flow:
 def __init__(self,N,E,src,sink,top):
  self.N=N;self.E=E;self.src=src;self.sink=sink;self.A=[[] for _ in range(N)];self.f=[0]*len(E);self.pot=[0]*N
  for i,(u,v,cap,lin,quad)in enumerate(E):self.A[u].append((v,i,1));self.A[v].append((u,i,-1))
  for u in top:
   for v,i,sgn in self.A[u]:
    if sgn==1:self.pot[v]=min(self.pot[v],self.pot[u]+E[i][3])
 def marginal(self,i,s):
  u,v,k,l,q=self.E[i];a=self.f[i]
  if s==1:return l+q*a if a<k else None
  return -l-q*(a-1) if a else None
 def distances(self,start):
  d=[None]*self.N;par=[None]*self.N;d[start]=0;h=[(0,start)];phi=self.pot
  while h:
   ds,u=heappop(h)
   if d[u]!=ds:continue
   for v,i,sgn in self.A[u]:
    m=self.marginal(i,sgn)
    if m is None:continue
    z=m+phi[u]-phi[v];assert z>=0
    nd=ds+z
    if d[v]is None or nd<d[v]:d[v]=nd;par[v]=(u,i,sgn);heappush(h,(nd,v))
  return d,par
 def send(self,count):
  for _ in range(count):
   d,par=self.distances(self.src);tt=d[self.sink];assert tt is not None
   self.pot=[x+(tt if y is None else min(tt,y)) for x,y in zip(self.pot,d)];v=self.sink
   while v!=self.src:u,i,sgn=par[v];self.f[i]+=sgn;v=u
  return self.value()
 def value(self):return sum(l*f+q*f*(f-1)//2 for f,(u,v,k,l,q) in zip(self.f,self.E))
 def validate(self,units):
  bal=[0]*self.N
  for i,(f,(u,v,k,l,q))in enumerate(zip(self.f,self.E)):
   assert 0<=f<=k and q>=0;bal[u]-=f;bal[v]+=f
   if f<k:assert l+q*f+self.pot[u]-self.pot[v]>=0
   if f:assert -l-q*(f-1)+self.pot[v]-self.pot[u]>=0
  assert bal[self.src]==-units and bal[self.sink]==units and all(x==0 for u,x in enumerate(bal)if u not in(self.src,self.sink))
 def toggles(self,items):
  cost=self.value();out={};cache={}
  for j,idx in enumerate(items):
   u,v,cap,l,q=self.E[idx];sgn=-1 if self.f[idx] else 1
   if sgn==-1:u,v=v,u
   if v not in cache:cache[v]=self.distances(v)
   d,par=cache[v];m=self.marginal(idx,sgn)
   if d[u] is None:out[j]=None;continue
   extra=m+self.pot[u]-self.pot[v]+d[u];assert extra>=0
   route=[(idx,sgn)];z=u
   while z!=v:
    yz,i,s=par[z];route.append((i,s));z=yz
   assert len(set(i for i,s in route))==len(route)
   side={a for a,k in enumerate(items)if self.f[k]};ist={val:t for t,val in enumerate(items)}
   for k,s in route:
    if k in ist:
     if s==1:side.add(ist[k])
     else:side.remove(ist[k])
   out[j]=extra,tuple(sorted(side))
  return out
class ChainProblem:
 def __init__(self,pa,pb,e,rho,pm,om,gain,discount,count,tail=(23,67),L0=137):
  self.k=k=len(pa);self.n=2*k+2;self.s=count;self.pa=tuple(pa);self.pb=tuple(pb);self.e=tuple(e);self.rho=rho;self.pm=pm;self.om=om;self.gain=tuple(gain);self.discount=tuple(discount);self.L0=L0;self.w0=2*k;self.end=2*k+1
  self.O=tuple(t for i in range(k)for t in (rho*pa[i]+e[i],rho*pb[i]-e[i]))+(om,tail[0]);self.p=tuple(t for i in range(k)for t in (pa[i],pb[i]))+(pm,tail[1]);self.q=tuple(1+(i*11)%37 for i in range(self.n));self.Q=1000*5*self.n
  assert min(self.O)>=0 and all(t>0 for t in [*pa,*pb,*e,pm]) and 0<=count<=k
  self.unary=tuple(t*pm+(om-rho*pm)*p for t,p in zip(e,pb));self.base=self.fee(tuple(range(self.n)))
  self.gbase=1000*(self.n-1)+sum(gain);self.rbase=650*(self.n-1)-sum(discount)
 def fee(self,pi):
  L=self.L0;C=0
  for v in pi:C+=L*self.p[v]+self.O[v]*self.q[v];L+=self.O[v]
  return C
 def direct(self,pi,check=True):
  n=self.n;k=self.k
  if check:
   assert len(pi)==n and set(pi)==set(range(n)) and pi[-1]==n-1 and pi[2*k-self.s]==2*k;src={u:i for i,u in enumerate(pi)}
   assert all(src[2*i]<src[2*i+1] and src[2*i]<src[2*k] for i in range(k))
  live={u//2 for u,v in zip(pi,pi[1:])if u<n-2 and u%2==0 and v==u+1};return self.fee(pi),1000*(n-1)+sum(self.gain[i]for i in live),650*(n-1)-sum(self.discount[i]for i in live)
 def canonical(self,s):
  s=set(s);k=self.k;done=tuple(v for i in range(k)if i not in s for v in (2*i,2*i+1));A=tuple(2*i for i in sorted(s,key=lambda i:(Fraction(self.e[i],self.pa[i]),i)));B=tuple(2*i+1 for i in sorted(s,key=lambda i:(-Fraction(self.e[i],self.pb[i]),i)));return done+A+(2*k,)+B+(2*k+1,)
 def triple(self,subset):
  T=tuple(subset);assert len(T)==self.s and len(set(T))==len(T);a,b,e=self.pa,self.pb,self.e
  extra=sum(self.unary[i] for i in T)
  for j,i in enumerate(T):
   for m in T[:j]:extra+=min(e[i]*a[m],e[m]*a[i])+min(e[i]*b[m],e[m]*b[i])
  return self.base+extra,self.gbase-sum(self.gain[i]for i in T),self.rbase+sum(self.discount[i]for i in T)
 def priced(self,ac,mg,ar,details=False):
  assert ac>=0 and mg<=0 and ar>=0 and len(set(self.e))==1;e=self.e[0];a=sorted(set(self.pa));b=sorted(set(self.pb));src=0;sink=1+len(a);N=sink+len(b)+1
  A={x:i+1 for i,x in enumerate(a)};B={y:sink+i+1 for i,y in enumerate(b)};E=[];items=[]
  for i,x in enumerate(a):E.append((i,i+1,self.s,0,ac*e*(x-(a[i-1]if i else 0))))
  for i,x in enumerate(b):E.append((sink+i+1,sink+i,self.s,0,ac*e*(x-(b[i-1]if i else 0))))
  for i in range(self.k):
   items.append(len(E));E.append((A[self.pa[i]],B[self.pb[i]],1,ac*self.unary[i]-mg*self.gain[i]+ar*self.discount[i],0))
  top=list(range(sink))+list(range(N-1,sink-1,-1));F=Flow(N,E,src,sink,top);v=F.send(self.s);F.validate(self.s);T=tuple(j for j,k in enumerate(items)if F.f[k]);tr=self.triple(T);base=ac*self.base+mg*self.gbase+ar*self.rbase;assert self.direct(self.canonical(T))==tr and ac*tr[0]+mg*tr[1]+ar*tr[2]==v+base
  return dict(value=v+base,selected=T,tr=tr,base=base,net=F,items=items) if details else dict(value=v+base,selected=T,tr=tr)
def data():
 k=249;rng=Random(787113);A=list(range(1,k+1));B=A[:];rng.shuffle(A);rng.shuffle(B);A=[23+3*x for x in A];B=[23+3*x for x in B];g=[1000*rng.randint(1,99)for i in range(k)];rr=[rng.randrange(501)for i in range(k)]
 return ChainProblem(A,B,[37]*k,3,100,120,g,rr,83)
