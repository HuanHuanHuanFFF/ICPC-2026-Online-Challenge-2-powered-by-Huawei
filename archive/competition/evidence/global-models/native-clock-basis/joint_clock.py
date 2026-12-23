"""Joint (unrestricted nonlinear) observer of a *specified* set of actual seats.
Distinguishes additive static scalar quotes from nonlinear conditional order bits.
All necessity here is on all extensions of the original precedence, before extra W,B."""
from clock_basis import closure,det
from itertools import combinations
from collections import Counter
class Joint:
 def __init__(self,V,E,M):
  n=self.n=len(V);self.E=E;self.V=V;self.M=M=set(M);top,A,D=closure(n,E);self.top=top;self.A=A;self.D=D;self.U=U=set(range(n))-M;self.inc=[set()for i in range(n)];self.w={}
  for a,b in combinations(range(n),2):
   if (A[a]|D[a])>>b&1:continue
   self.inc[a].add(b);self.inc[b].add(a);z=det(V[a],V[b]);self.w[a,b]=z;self.w[b,a]=-z
  self.blocks={}
  for h in M:
   left=self.inc[h]&U;classes=[]
   while left:
    a=min(left);left.remove(a);g=[a]
    for v in g:
     add=left&self.inc[v];g.extend(sorted(add));left-=add
    classes.append(g)
   self.blocks[h]=classes
 def static(self,weights=None,allow=None):
  H={};pair=lambda a,b:(a,b)if a<b else(b,a)
  for a,b in combinations(sorted(self.U),2):
   if b in self.inc[a]and self.w[a,b]:
    if allow is not None and (a,b)not in allow:return None
    H[a,b]=self.w[a,b]
  for h,classes in self.blocks.items():
   for g in classes:
    forced={self.w[h,v]for v in g if allow is not None and pair(h,v)not in allow}
    if len(forced)>1:return None
    count=Counter()
    for v in g:count[self.w[h,v]]+=1 if weights is None else weights[pair(h,v)]
    c=next(iter(forced))if forced else min(count,key=lambda k:(-count[k],k!=0,abs(k),k))
    for v in g:
     if (d:=self.w[h,v]-c):H[pair(h,v)]=d if h<v else -d
  return H
 def nonlinear(self,question):
  q=set(question);pair=lambda a,b:tuple(sorted((a,b)))
  for a,b in combinations(sorted(self.U),2):
   if b in self.inc[a]and self.w[a,b]!=0 and(a,b)not in q:return ('pair',a,b)
  for h in self.M:
   for a,b in combinations(sorted(self.U&self.inc[h]),2):
    if b in self.inc[a]and self.w[h,a]!=self.w[h,b]and all(e not in q for e in [pair(a,b),pair(h,a),pair(h,b)]):
     return ('flank',a,h,b)
  return None
 def witness(self,reason):
  word=reason[1:];S=set(word);before=set()
  for x in S:before|={j for j in self.top if self.A[x]>>j&1}
  assert not S&before
  a=[u for u in self.top if u in before];b=[u for u in self.top if u not in before|S]
  return a+list(word)+b,a+list(reversed(word))+b
 def branch_table(self,Horder,coeff):
  """Build only the order branch actually encoded in the observed physical seats."""
  n=self.n;assert set(Horder)==self.M
  T,A,D=closure(n,self.E+list(zip(Horder,Horder[1:])))
  def price(a,b):return self.V[a][0]*self.V[b][1]-(coeff.get((a,b),0) if a<b else 0)
  def subtotal(X):return sum(price(u,v)for j,v in enumerate(X)for u in X[:j])
  X=[u for u in T if u in self.U];const=subtotal(X)+subtotal(Horder);rows={}
  for j,h in enumerate(Horder):
   const+=sum(price(h,v)for v in X);from0=[u for u in X if A[h]>>u&1];live=[u for u in X if not((A[h]|D[h])>>u&1)]
   w=lambda u:price(u,h)-price(h,u);const+=sum(w(u)for u in from0);c=0;row={}
   for k in range(len(live)+1):
    row[j+len(from0)+k]=c
    if k<len(live):c+=w(live[k])
   rows[h]=row
  return const,rows
