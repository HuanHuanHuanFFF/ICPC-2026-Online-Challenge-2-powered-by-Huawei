"""One fixed directed labelled native word. Full weight of sacrificed soft precedence arcs;
true invoice if the soft arcs are the genuine physical ratio-debt pair prices below."""
from pathlib import Path
from itertools import permutations
from fractions import Fraction
from collections import defaultdict,Counter
import sys
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root));sys.path.insert(0,str(root/'after-0925'/'certified-landmarks'))
from ordered_blocks import integer_cut
from landmarks import bits,dag

def topo_subset(A,V,key=None):
 V=set(V);n=len(A);order=[];used=0;M=sum(1<<v for v in V);rev=[0]*n
 for u in V:
  for v in bits(A[u]&M):rev[v]|=1<<u
 h=sorted([v for v in V if not rev[v]],key=key,reverse=True)
 while h:
  u=h.pop();order.append(u);used|=1<<u
  for v in bits(A[u]&M):
   if not(rev[v]&~used):h.append(v)
  h.sort(key=key,reverse=True)
 return tuple(order) if len(order)==len(V) else None
def scc(n,A):
 # DAGs up to n500; transitive rows through bit Warshall, then quotient sort.
 r=[A[i]|1<<i for i in range(n)]
 for k in range(n):
  a=r[k];bi=1<<k
  for i in range(n):
   if r[i]&bi:r[i]|=a
 groups=[];un=(1<<n)-1
 while un:
  i=(un&-un).bit_length()-1;g=tuple(u for u in bits(r[i]&un)if r[u]>>i&1);groups.append(g);un^=sum(1<<u for u in g)
 gi={v:i for i,g in enumerate(groups)for v in g};G=[0]*len(groups)
 for u in range(n):
  for v in bits(A[u]):
   if gi[u]!=gi[v]:G[gi[u]]|=1<<gi[v]
 order=topo_subset(G,range(len(G)));return [groups[i] for i in order]
class WordFlow:
 def __init__(self,n,D,soft,base=0):
  self.n=n;self.raw=tuple(D);t,I,A=dag(n,D);assert len(t)==n;self.D=A;self.R=A[:];self.base=base
  for u in reversed(t):
   for v in bits(A[u]):self.R[u]|=self.R[v]
  P=defaultdict(int)
  for u,v,w in soft:
   assert w>=0
   if not w or u==v:continue
   if self.R[u]>>v&1:continue
   if self.R[v]>>u&1:self.base+=w;continue
   P[u,v]+=w
  self.S=dict(P)
 @classmethod
 def native(cls,O,p,q,L0,D):
  n=len(O);T=sorted(range(n),key=lambda i:(Fraction(O[i],p[i]),i));base=L0*sum(p)+sum(o*b for o,b in zip(O,q));s=[]
  z=0
  for i,u in enumerate(T):
   base+=z*p[u];z+=O[u]
   for v in T[i+1:]:
    w=O[v]*p[u]-O[u]*p[v]
    if w:s.append((u,v,w))
  return cls(n,D,s,base)
 def value(self,word):
  po={v:i for i,v in enumerate(word)};assert len(po)==self.n and all(po[u]<po[v] for u,v in self.raw)
  return self.base+sum(w for (u,v),w in self.S.items() if po[u]>po[v])
 def solve(self,W,tri=True,dates=None,left=(),right=(),with_graph=False):
  n=self.n;z=tuple(W);rank={u:i for i,u in enumerate(z)}
  if not z or len(rank)!=len(z):raise ValueError('nonempty distinct word')
  ext=[v for v in range(n)if v not in rank];key={v:i for i,v in enumerate(ext)};k=len(ext);M=sum(1<<v for v in z)
  if any(v in rank and rank[u]>=rank[v] for u in z for v in bits(self.R[u]&M)):return None
  L=set(left);R=set(right)
  for v in ext:
   if self.R[v]&M:L.add(v)
   if any(self.R[u]>>v&1 for u in z):R.add(v)
  if L&R:return None
  H=self.base;costL={v:0 for v in ext};costR=costL.copy();soft={};hard=[0]*k
  for a in ext:
   for b in bits(self.R[a]):
    if b in key:hard[key[a]]|=1<<key[b]
  for (u,v),w in self.S.items():
   if u in rank:
    if v in rank:H+=w*int(rank[u]>rank[v])
    else:costL[v]+=w
   elif v in rank:costR[u]+=w
   else:soft[key[u],key[v]]=w
  pref=hard[:]
  for (u,v),val in soft.items():pref[u]|=1<<v
  groups=scc(k,pref);saw=Counter(map(len,groups));reds={};reduced=soft.copy();tri_pay=0
  if tri:
   for g in groups:
    if len(g)!=3:continue
    ss=[(u,v) for u in g for v in g if (u,v)in reduced];hs=[(u,v)for u in g for v in g if hard[u]>>v&1]
    if len(ss)==2 and len(hs)==1 and len(set(ss+hs))==3:
     m=min(reduced[e]for e in ss)
     for e in ss:reduced[e]-=m
     reds[g]=m;tri_pay+=m
  H+=tri_pay;total_s=sum(reduced.values())+sum(costL.values())+sum(costR.values());inf=total_s+1;src=k;end=k+1;arcs=[]
  for (u,v),w in reduced.items():
   if w:arcs.append((u,v,w))
  for u in range(k):
   for v in bits(hard[u]):arcs.append((u,v,inf))
  for v in ext:
   # Source side denotes RIGHT (after word). Hard u→v forbids u right and v left.
   u=key[v];arcs.append((src,u,costL[v]+(inf if v in R else 0)));arcs.append((u,end,costR[v]+(inf if v in L else 0)))
  val,side=integer_cut(k+2,arcs,src,end)
  if val>=inf:return None
  low=H+val;side=[bool(i in side) for i in range(k)];parts=[[],[]];bad=0;forced_large=0
  for g in groups:
   for state in (0,1):
    sl=[i for i in g if side[i]==state]
    if len(sl)<=1:loc=tuple(sl)
    else:
     loc=topo_subset(pref,sl)
     if loc is None:
      if len(sl)<=7:
       local=[(a,b,soft[a,b])for a in sl for b in sl if (a,b)in soft]
       def calc(order):
        pos={v:t for t,v in enumerate(order)};return sum(w for a,b,w in local if pos[a]>pos[b])
       loc=min((x for x in permutations(sl) if all(x.index(a)<x.index(b)for a in x for b in bits(hard[a]) if b in x)),key=calc)
      else:
       forced_large+=1;loc=topo_subset(hard,sl);assert loc is not None
      if g not in reds:bad+=1
    parts[state].extend(ext[i]for i in loc)
  word=tuple(parts[0])+z+tuple(parts[1]);fee=self.value(word);assert low<=fee
  if not bad:assert low==fee
  if dates is None:ok=True
  else:
   po={v:i for i,v in enumerate(word)};ok=all(l<=po[u]<=r for u,(l,r) in enumerate(dates))
  res=dict(lower=low,witness_cost=fee,geometry_word=word,word_start=len(parts[0]),side=tuple(side),ext=tuple(ext),exterior_scc_size_hist=dict(saw),triangle_native_debt_extracted=tri_pay,number_reduced_triangles=len(reds),leftover_cyclic_monochrome_groups=bad,large_cyclic_witness_greedy=forced_large,exact_without_dates=(low==fee),witness_respects_raw_dates=ok,proves_true_original_min_with_dates=ok and low==fee)

  if with_graph:res['cut_problem']=(k+2,src,end,H,arcs)
  return res
