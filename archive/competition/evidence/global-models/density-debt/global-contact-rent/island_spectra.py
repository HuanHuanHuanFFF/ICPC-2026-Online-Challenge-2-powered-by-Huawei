"""Arbitrary native DAG on independent islands; no absolute windows in the exact theorem.
Each selected local directed path contracts to one *physical* token. Use exact integer min-cut ideals
for density spectra, independent native subset-DP optionally for small internal optimizations.
Original total pair cost of arbitrary disconnected islands need not be a sum of independent costs:
we include the cross tariff of their density spectra.
"""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from ordered_blocks import integer_cut
from fractions import Fraction
from itertools import combinations
from global_rent import Physical,paircost
class Invalid(ValueError):pass
def contract(labels,edges,links):
 labels=tuple(labels);S=set(labels);to={};fr={};edges=tuple(edges)
 for a,b in links:
  if a not in S or b not in S or a==b or (a in to and to[a]!=b) or (b in fr and fr[b]!=a):raise Invalid("incompatible requested paths")
  to[a]=b;fr[b]=a
 tokens=[]
 for u in labels:
  if u in fr:continue
  word=[u]
  while word[-1] in to:word.append(to[word[-1]])
  tokens.append(tuple(word))
 if sum(map(len,tokens))!=len(labels):raise Invalid("directed cycle of true adjacencies")
 pos={u:(q,i) for q,t in enumerate(tokens) for i,u in enumerate(t)};E=set()
 for u,v in edges:
  i,a=pos[u];j,b=pos[v]
  if i==j:
   if a>=b:raise Invalid("raw precedence reversed inside a word")
  else:E.add((i,j))
 deg=[0]*len(tokens);out=[[] for _ in tokens]
 for u,v in E:out[u].append(v);deg[v]+=1
 Q=[u for u,d in enumerate(deg) if d==0]
 for u in Q:
  for v in out[u]:
   deg[v]-=1
   if deg[v]==0:Q.append(v)
 if len(Q)!=len(tokens):raise Invalid("contracted precedence cycle")
 return tuple(tokens),tuple(sorted(E))
def local_opt(A,E):
 """Subset DP for the internal all-before cost on a small directed acyclic index set."""
 k=len(A)
 if k>20:raise ValueError("never enumerate a large block")
 pre=[0]*k
 for i,j in E:pre[j]|=1<<i
 N=1<<k;O=[0]*N;dp=[None]*N;last=[-1]*N;dp[0]=0
 for m in range(N):
  if m:lo=m&-m;O[m]=O[m^lo]+A[lo.bit_length()-1][0]
  if dp[m] is None:continue
  for j,(_,p) in enumerate(A):
   if m>>j&1 or pre[j]&~m:continue
   mm=m|(1<<j);v=dp[m]+O[m]*p
   if dp[mm] is None or v<dp[mm]:dp[mm]=v;last[mm]=j
 if dp[-1] is None:raise Invalid("no DAG order")
 m=N-1;path=[]
 while m:
  j=last[m];path.append(j);m^=1<<j
 return dp[-1],tuple(reversed(path))
def max_ideal(A,E,idx,o,p):
 """Greatest optimum of maximize Σ_i(o*P_i-p*O_i), using 1 extra per chosen token for tie resolution."""
 ids={v:j+2 for j,v in enumerate(idx)};k=len(idx);G=[];W={i:(k+1)*(o*A[i][1]-p*A[i][0])+1 for i in idx};inf=1+sum(abs(v) for v in W.values())
 for i,w in W.items():
  if w>0:G.append((0,ids[i],w))
  elif w<0:G.append((ids[i],1,-w))
 for i,j in E:
  if i in ids and j in ids:G.append((ids[j],ids[i],inf))
 _,S=integer_cut(k+2,G);I=tuple(i for i in idx if ids[i] in S);return I
def densities(A,E):
 calls=0
 def rec(idx):
  nonlocal calls
  if len(idx)==1:return [idx]
  O=sum(A[i][0] for i in idx);P=sum(A[i][1] for i in idx);calls+=1
  I=max_ideal(A,E,idx,O,P);J=set(I)
  x=sum(A[i][0]*P-A[i][1]*O for i in I)
  if x==0:
   assert len(I)==len(idx);return [idx]
  assert x<0 and 0<len(I)<len(idx)
  return rec(I)+rec(tuple(i for i in idx if i not in J))
 ans=rec(tuple(range(len(A)))) if A else []
 rho=[Fraction(sum(A[i][0] for i in b),sum(A[i][1] for i in b)) for b in ans]
 assert all(x<y for x,y in zip(rho,rho[1:]))
 return tuple(ans),calls
def independent_density(A,E):
 """Independent removal of greatest minimum-average ideal, for small k only."""
 rem=set(range(len(A)));out=[]
 while rem:
  ids=sorted(rem);best=None;pick=set()
  for m in range(1,1<<len(ids)):
   S={i for j,i in enumerate(ids) if m>>j&1}
   if any(v in S and u in rem and u not in S for u,v in E):continue
   r=Fraction(sum(A[i][0] for i in S),sum(A[i][1] for i in S))
   if best is None or r<best:best=r;pick=S
   elif r==best:pick|=S
  assert pick;out.append(tuple(sorted(pick)));rem-=pick
 return tuple(out)
class Spectrum:
 def __init__(self,D,labels,edges=(),links=(),check=False,internal=True):
  self.D=D;self.labels=tuple(labels);self.tokens,self.edges=contract(labels,edges,links);A=self.attrs=[D.attrs(w) for w in self.tokens]
  self.blocks,self.cut_calls=densities(A,self.edges)
  if check:assert self.blocks==independent_density(A,self.edges)
  self.profile=[];self.local=0;self.rawblocks=[];x=0
  for I in self.blocks:
   annot={i:j for j,i in enumerate(I)};V=[A[i] for i in I];E=[(annot[i],annot[j]) for i,j in self.edges if i in annot and j in annot];o=sum(a for a,b in V);p=sum(b for a,b in V);self.profile.append((o,p))
   if internal:
    cost,z=local_opt(V,E);word=tuple(u for j in z for u in self.tokens[I[j]]);assert D.inner(word)==cost+sum(D.inner(self.tokens[i]) for i in I)
    self.local+=cost+sum(D.inner(self.tokens[i]) for i in I)+x*p;self.rawblocks.append(word);x+=o
  if not internal:self.local=self.rawblocks=None
  if check and internal:
   opt,_=local_opt(A,self.edges);assert self.local==opt+sum(D.inner(t) for t in self.tokens)
 def tariff(self,other):return sum(paircost(a,b) for a in self.profile for b in other.profile)
 def single_tax(self,o,p):return sum(paircost(a,(o,p)) for a in self.profile)
def combine(D,specs):
 cost=D.C0+sum(u.local for u in specs)+sum(a.tariff(b) for a,b in combinations(specs,2));heaps=[]
 for i,u in enumerate(specs):
  for h,((o,p),w) in enumerate(zip(u.profile,u.rawblocks)):heaps.append((Fraction(o,p),i,h,w))
 pi=tuple(v for o,i,h,w in sorted(heaps) for v in w)
 if len(pi)!=D.n or len(set(pi))!=D.n or D.native(pi)!=cost:raise AssertionError("wrong physical join")
 return cost,pi
def alias_gram(a0,a1,b0,b1):
 return a1.tariff(b1)-a1.tariff(b0)-a0.tariff(b1)+a0.tariff(b0)
