"""Exact actual directed-neighbor requests on the two-parent rank/clock domain.
Fixed clocks: 2SAT, with exterior-to-exterior requests being only pins or parity.
Moving clocks: exception is an ambiguous EXTERIOR pair whose gap(s) must remain empty.
"""
from collections import Counter
from cycle_formula import TwoSat

def clone(F):
 T=TwoSat(F.n);T.cs=set(F.cs);return T
class Events:
 def __init__(self,G,arcs):
  self.G=G;self.arcs=tuple(arcs);self.F=F=clone(G.sat);self.triples=set();self.selectors=set();self.sites=[]
  mark={u:(b,k) for b,seq in enumerate(G.W) for k,u in enumerate(seq)}
  def tern(lits,selector):
   if 1 in lits or any((x^1) in lits for x in lits):return
   s=sorted(set(lits)-{0})
   if not s:F.add(0)
   elif len(s)==1:F.add(s[0])
   elif len(s)==2:F.add(*s)
   else:self.triples.add(tuple(s));self.selectors.add(selector//2)
  def pin_x(i,b,l):
   F.arrow(l,G.P(i,b+1));F.arrow(l,G.P(i-1,b+1)^1)
  for u,v in self.arcs:
   if u==v:F.add(0);continue
   if u in mark and v in mark:
    a,h=mark[u];b,k=mark[v]
    if a==b:
     if h+1!=k:F.add(0)
    elif a+1!=b or h+1!=len(G.W[a]) or k!=0:F.add(0)
    else:
     for i in range(G.c):F.arrow(G.P(i,a+1),G.P(i,b+1))
   elif u in mark:
    b,k=mark[u]
    if k+1!=len(G.W[b]):F.add(0);continue
    for i,l in G.place[v]:
     pin_x(i,b,l)
     if b+1<G.g:F.arrow(l,G.P(i,b+2)^1)
   elif v in mark:
    b,k=mark[v]
    if k:F.add(0);continue
    for i,l in G.place[u]:
     pin_x(i+1,b,l)
     if b:F.arrow(l,G.P(i,b))
   else:
    sites=[]
    for i,l in G.place[u]:
     for j,r in G.place[v]:
      if l==r^1:continue
      if i+1!=j:F.add(l^1,r^1)
      else:sites.append((i+1,l,r))
    self.sites.append(((u,v),tuple(sites)))
    if not sites:F.add(0);continue
    if len(sites)>2:raise AssertionError("more than two physical ranks for one label")
    for i,l,r in sites:
     for b in range(1,G.g+1):
      if len(sites)==1:F.arrow(G.P(i,b),G.P(i-1,b))
      else:tern((l^1,G.P(i,b)^1,G.P(i-1,b)),l)
 def direct(self,model):
  w=self.G.witness(model)
  if w is None:return False
  pi,cl=w;pos={u:i for i,u in enumerate(pi)}
  return all(pos[v]==pos[u]+1 for u,v in self.arcs)
 def accepts(self,model):
  return self.F.accept(model) and all(any(model[x//2]==bool(x&1) for x in t) for t in self.triples)
 def solve(self,pins=()):
  # If all clocks are pinned, no 3-clause is left. Otherwise branch on ambiguous
  # source-cycle selectors only; each such setting shortens all its hazards to 2-CNF.
  pre={}
  for l in ((1,)+tuple(pins)):
   if (l//2) in pre and pre[l//2]!=(l&1):return None
   pre[l//2]=l&1
  def dfs(assign):
   F=clone(self.F)
   for i,b in assign.items():F.add(2*i+b)
   waiting=[]
   for t in self.triples:
    if any(assign.get(l//2,-1)==(l&1) for l in t):continue
    r=[l for l in t if l//2 not in assign]
    if len(r)==3:waiting.append(r)
    elif len(r)==2:F.add(*r)
    elif r:F.add(r[0])
    else:return None
   model=F.analysis()
   if model is None:return None
   if self.accepts(model):
    assert self.direct(model);return model
   cnt=Counter(l//2 for t in waiting for l in t if l//2 in self.selectors)
   if not cnt:raise AssertionError("unassigned hazard without selector")
   q=max(cnt,key=cnt.get)
   for b in (0,1):
    assign[q]=b;v=dfs(assign)
    if v is not None:return v
   del assign[q]
   return None
  return dfs(pre)
def signed_demand_input(k,edges):
 """For edge (i,j,s), name a distinct physical u->v requiring x_i XOR x_j=s.
 Four actual ranks per edge; no fictitious identity or non-native adjacency data.
 """
 if not edges or any(i==j or not(0<=i<k and 0<=j<k) or s not in (0,1) for i,j,s in edges):raise ValueError()
 n=4*len(edges);I=[[] for _ in range(k)];arcs=[];tau=[None]*n
 for e,(i,j,s) in enumerate(edges):
  a=4*e;u,z=a,a+2;v,t=(a+1,a+3) if s==0 else (a+3,a+1)
  I[i].append((z,u));I[j].append((t,v));arcs.append((u,v));tau[a]=tau[a+2]=i;tau[a+1]=tau[a+3]=j
 A=tuple(range(n));B=list(A)
 for seq in I:
  q=[v for pair in seq for v in pair]
  if q:
   for a,b in zip(q,q[1:]+q[:1]):B[a]=b
 return dict(n=n,k=k,w=((0,n-1),)*n,e=(),W=(),A=A,B=tuple(B),tau=tuple(tau),arcs=tuple(arcs),edges=tuple(edges))
def build_word(D,x):
 return tuple(D['B'][i] if x[v] else D['A'][i] for i,v in enumerate(D['tau']))
