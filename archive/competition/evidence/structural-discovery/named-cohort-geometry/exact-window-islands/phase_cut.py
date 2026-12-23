"""Exact native fee of independent packets movable between two *consecutive* separator phases.
No hard interphase occupancy is inferred by a linear price; use a quota oracle or check actual clocks.
"""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'global-contact-rent'))
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'signed-cycles'))
from island_spectra import Physical,Spectrum
from boolean_fee import Qubo,negative_cut,complement
from cycle_formula import TwoSat
from fractions import Fraction
from itertools import combinations
class Phases:
 def __init__(self,D,dividers,mobile,fixed=()):
  self.D=D;self.W=tuple(map(tuple,dividers));self.g=len(self.W);self.mobile=tuple(mobile);self.fixed=tuple(fixed);self.k=len(self.mobile);self.home=[a for a,m in mobile]
  if any(h<0 or h>=self.g for h,m in mobile) or any(h<0 or h>self.g for h,m in fixed):raise ValueError("phase range")
  packets=[]
  for k,(h,s) in enumerate(mobile):
   if s.local is None:raise ValueError("unknown local optimum: only relative prices then known")
   packets.append((k,2*h,s.local,D.attrs(s.labels),s.profile))
  for h,s in fixed:packets.append((None,2*h,s.local,D.attrs(s.labels),s.profile))
  for h,w in enumerate(self.W):packets.append((None,2*h+1,D.inner(w),D.attrs(w),(D.attrs(w),)))
  F=Qubo(self.k,D.C0+sum(a[2] for a in packets))
  for (i,a,_,(o,p),P),(j,b,_,(u,v),Q) in combinations(packets,2):
   same=None
   def c(x,y):
    nonlocal same
    A=a+2*x;B=b+2*y
    if A<B:return o*v
    if A>B:return u*p
    if same is None:same=sum(min(t*h,s*z) for t,z in P for s,h in Q)
    return same
   v00=c(0,0);F.c+=v00
   if i is not None:F.var(i,c(1,0)-v00)
   if j is not None:F.var(j,c(0,1)-v00)
   if i is not None and j is not None:F.pair(i,j,c(1,1)-c(1,0)-c(0,1)+v00)
  self.fee=F
  for (i,j),w in F.J.items():
   z=abs(self.home[i]-self.home[j]);assert not w or (z==0 and w<0) or (z==1 and w>0)
 def physical(self,x):
  groups=[[] for _ in range(self.g+1)]
  def push(h,S,num):
   for j,((o,p),w) in enumerate(zip(S.profile,S.rawblocks)):groups[h].append((Fraction(o,p),num,j,w))
  for i,(h,S) in enumerate(self.mobile):push(h+x[i],S,i)
  for i,(h,S) in enumerate(self.fixed):push(h,S,self.k+i)
  out=[];cl=[]
  for h,gr in enumerate(groups):
   for r,i,j,w in sorted(gr):out.extend(w)
   if h<self.g:cl.append(len(out));out.extend(self.W[h])
  assert len(out)==self.D.n==len(set(out)) and self.D.native(out)==self.fee.val(x)
  return tuple(out),tuple(cl)
 def cut(self,F,arcs=(),pins=()):
  # Non-strict phase order; same-tier underlying precedences must separately be
  # defensibly compatible with density sorting (trivial for independent packets).
  G=TwoSat(self.k);imp=[];fixed=list(pins)
  for i,j in arcs:
   a,b=self.home[i],self.home[j]
   if a>b+1:return None
   if a==b+1:fixed.extend(((i,0),(j,1)))
   elif a==b and i!=j:imp.append((i,j));G.arrow(2*i+1,2*j+1)
  for v,x in fixed:G.add(2*v+x)
  if G.analysis() is None:return None
  E=Qubo(self.k).add(F);M=1+E.oscillator()
  for i,j in imp:E.var(i,M);E.pair(i,j,-M)
  for i,b in fixed:
   if b:E.c+=M;E.var(i,-M)
   else:E.var(i,M)
  flip={i:(h&1) for i,h in enumerate(self.home)};P=complement(E,flip)
  assert all(c<=0 for c in P.J.values())
  val,y=negative_cut(P,list(range(self.k)));x=[y[i]^flip[i] for i in range(self.k)]
  assert G.accept(x) and val==F.val(x)
  return val,x
def price(C,g0,dg,r0,dr,B,H,mu=0):
 F=Qubo(C.n).add(C,500000*H+mu);F.c+=B*H*r0-500000*B*g0
 for i,(a,b) in enumerate(zip(dg,dr)):F.var(i,B*H*b-500000*B*a)
 return F
