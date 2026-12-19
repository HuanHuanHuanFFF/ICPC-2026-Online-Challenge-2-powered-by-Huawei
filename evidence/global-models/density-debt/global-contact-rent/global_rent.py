"""Minimum *original* invoice of any chosen subset of disjoint named words when
all other geometry is free. Other DAG/date restrictions may only raise the minimum.
Global, no donor-rank/dictionary restriction. Native labels, nonnegative O and p>0.
"""
from fractions import Fraction
from bisect import bisect_right
from itertools import combinations
class Physical:
 def __init__(self,O,p,q=None,L0=1):
  self.O=tuple(O);self.p=tuple(p);self.n=len(O);self.q=tuple(q if q is not None else [1]*len(O));self.L0=L0
  assert len(p)==len(self.q)==self.n and all(z>0 for z in p) and all(z>=0 for z in O)
  self.C0=L0*sum(p)+sum(a*b for a,b in zip(O,self.q))
 def native(self,word):
  x=self.L0;c=0
  for i in word:c+=x*self.p[i]+self.O[i]*self.q[i];x+=self.O[i]
  return c
 def attrs(self,word):return sum(self.O[i] for i in word),sum(self.p[i] for i in word)
 def inner(self,word):
  x=0;c=0
  for i in word:c+=x*self.p[i];x+=self.O[i]
  return c
 def tokens(self,words):
  words=list(map(tuple,words));members=[u for b in words for u in b]
  if any(not w for w in words) or len(members)!=len(set(members)) or any(x<0 or x>=self.n for x in members):raise ValueError("nonempty disjoint named words required")
  used=set(members)
  return words+[(i,) for i in range(self.n) if i not in used]
 def sorted(self,tokens):
  def key(w):
   o,p=self.attrs(w);return Fraction(o,p),tuple(w)
  return sorted(tokens,key=key)
 def optimum(self,words):
  groups=self.sorted(self.tokens(words));word=tuple(v for g in groups for v in g)
  assert len(set(word))==self.n
  return self.native(word),word
def paircost(a,b):return min(a[0]*b[1],b[0]*a[1])
class DisjointRent:
 def __init__(self,D,words):
  self.D=D;self.words=tuple(map(tuple,words));self.k=len(words);D.tokens(self.words);self.a=[D.attrs(w) for w in self.words]
  attrs=list(zip(D.O,D.p));self.base=D.C0+sum(paircost(attrs[i],attrs[j]) for i,j in combinations(range(D.n),2))
  self.lin=[];self.J={}
  for i,w in enumerate(self.words):
   W=set(w);a=self.a[i]
   z=D.inner(w)-sum(paircost(attrs[u],attrs[v]) for u,v in combinations(w,2))
   for t,b in enumerate(attrs):
    if t not in W:z+=paircost(a,b)-sum(paircost(attrs[u],b) for u in w)
   self.lin.append(z)
   for j,v in enumerate(self.words[:i]):
    b=self.a[j]
    val=paircost(a,b)+sum(paircost(attrs[k],attrs[l]) for k in w for l in v)-sum(paircost(a,attrs[l]) for l in v)-sum(paircost(attrs[k],b) for k in w)
    self.J[j,i]=val
 def value(self,on):
  chosen=sorted(on);return self.base+sum(self.lin[i] for i in chosen)+sum(self.J[i,j] for i,j in combinations(chosen,2))
 def gram(self,i,j):
  D=self.D
  def jumps(b):
   d={};o,p=D.attrs(b);r=Fraction(o,p);d[r]=d.get(r,0)-p
   for v in b:
    r=Fraction(D.O[v],D.p[v]);d[r]=d.get(r,0)+D.p[v]
   return d
  a,b=jumps(self.words[i]),jumps(self.words[j]);x=y=0;J=Fraction(0);pre=None
  for t in sorted(a.keys()|b.keys()):
   if pre is not None:J+=(t-pre)*x*y
   x+=a.get(t,0);y+=b.get(t,0);pre=t
  assert x==y==0;return J

class Atlas:
 """For a fixed current word partition, all directed contacts + reversed precedences.
 O(k log k) preprocessing + O(log k) per query instead of n! orders.
 """
 def __init__(self,D,words=()):
  self.D=D;self.tokens=list(map(tuple,D.sorted(D.tokens(words))));self.k=len(self.tokens)
  self.a=[D.attrs(w) for w in self.tokens];self.r=[Fraction(o,p) for o,p in self.a];self.O=[0];self.P=[0];q=0
  for i,(o,p) in enumerate(self.a):
   self.O.append(self.O[-1]+o);self.P.append(self.P[-1]+p);q+=D.inner(self.tokens[i])+self.O[-2]*p
  self.base=D.C0+q
 def joint(self,i,j):
  if i==j:raise ValueError("need two distinct tokens")
  l,h=sorted((i,j));ol,pl=self.a[l];oh,ph=self.a[h]
  mid=bisect_right(self.r,Fraction(ol+oh,pl+ph),l+1,h)
  gap=pl*(self.O[mid]-self.O[l+1])-ol*(self.P[mid]-self.P[l+1])+oh*(self.P[h]-self.P[mid])-ph*(self.O[h]-self.O[mid])
  turn=oh*pl-ol*ph
  # Ordinary direction is i<j only by globally sorted reference rank (ties harmless).
  return self.base+gap+int(i>j)*turn
 def before(self,i,j):return self.base if i<j else self.joint(i,j)
def fee_set_cover(D,words,orders):
 """Independent enumeration of truly feasible raw permutations, allowing incidental extra words."""
 out=[None]*(1<<len(words));wits=[None]*len(out)
 for q in orders:
  p={u:i for i,u in enumerate(q)};mask=0;fee=D.native(q)
  for i,w in enumerate(words):
   if all(p[v]==p[w[0]]+k for k,v in enumerate(w)):mask|=1<<i
  s=mask
  while True:
   if out[s] is None or fee<out[s]:out[s]=fee;wits[s]=q
   if not s:break
   s=(s-1)&mask
 return out,wits
