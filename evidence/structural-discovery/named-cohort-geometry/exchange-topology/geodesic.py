"""Monotone true geometry transpositions for any two labelled native schedules."""
from itertools import combinations,permutations
from heapq import heappop,heappush
from collections import Counter,deque
from random import Random
import json

def geom(pi,w,E):
 return len(set(pi))==len(w)==len(pi) and all(l<=pi.index(v)<=r for v,(l,r) in enumerate(w)) and all(pi.index(u)<pi.index(v)for u,v in E)
def fee(pi,O,p,q,L):
 c=0
 for u in pi:c+=L*p[u]+O[u]*q[u];L+=O[u]
 return c
def inversions(pi,to):
 R={v:k for k,v in enumerate(to)}
 return sum(R[u]>R[v] for i,u in enumerate(pi) for v in pi[i+1:])
def posdist(pi,to):
 R={v:k for k,v in enumerate(to)}
 return sum(abs(i-R[u]) for i,u in enumerate(pi))
def exchange(pi,to):
 a=list(pi);r={v:k for k,v in enumerate(to)}
 while tuple(a)!=tuple(to):
  f=[r[u]for u in a];j=next(t for t,u in enumerate(f) if u<t);i=next(t for t in range(j-1,f[j]-1,-1) if f[t]>=j)
  assert set(f[i+1:j])==set(range(i+1,j));a[i],a[j]=a[j],a[i]
  yield tuple(a),i,j

def costs(a,word,O,p):
 R={v:i for i,v in enumerate(word)}
 ds=[O[v]*p[u]-O[u]*p[v] for i,u in enumerate(a) for v in a[i+1:] if R[u]>R[v]]
 return sum(max(0,x) for x in ds),sum(min(0,x) for x in ds)
def distances(A,s):
 D={s:0};Q=[(0,s)]
 while Q:
  d,x=heappop(Q)
  if d!=D[x]:continue
  for y,w in A[x]:
   if d+w<D.get(y,10**12):D[y]=d+w;heappush(Q,(d+w,y))
 return D
def run():
 rng=Random(465881);ct=Counter();anchor_absent=None;actual_peak=None
 for z in range(160):
  n=3+z%5;seq=list(range(n));rng.shuffle(seq);t={v:i for i,v in enumerate(seq)}
  w=[(rng.randrange(t[v]+1),rng.randrange(t[v],n)) for v in range(n)];E=[(u,v)for u in range(n) for v in range(n)if t[u]<t[v] and rng.random()<.13]
  O=[rng.randrange(30) for u in w];p=[rng.randrange(1,10) for u in w];q=[1]*n;W={pi for pi in permutations(range(n))if geom(pi,w,E)};A={pi:[] for pi in W};C={pi:fee(pi,O,p,q,1) for pi in W};ct['models']+=1;ct['true_geometric_words']+=len(W)
  for x in W:
   for i,j in combinations(range(n),2):
    a=list(x);a[i],a[j]=a[j],a[i];y=tuple(a)
    if y in W:A[x].append((y,j-i))
  starts=sorted(W);rng.shuffle(starts)
  for pi in starts[:28]:
   d=distances(A,pi);assert len(d)==len(W);ct['independent_weighted_graph_searches']+=1
   for tar in W:
    L=posdist(pi,tar);K=inversions(pi,tar);assert 2*d[tar]==L;ct['weighted_isometry_pairs']+=1
    prev=pi;sw=0;power=0;peak=C[pi];allow,lower=costs(pi,tar,O,p)
    for y,i,j in exchange(pi,tar):
     assert y in W and posdist(prev,tar)-posdist(y,tar)==2*(j-i)
     assert inversions(prev,tar)-inversions(y,tar)==2*(j-i)-1
     prev=y;peak=max(peak,C[y]);sw+=1;power+=j-i;ct['verified_native_swaps']+=1
    assert 2*power==L and sw==L-K and peak<=C[pi]+allow and C[tar]==C[pi]+allow+lower
    if allow==0:assert peak==C[pi];ct['monotone_fee_pair_controls']+=1
  # Pairwise Smith anchor existence equivalence using revealed geometry only for this tiny audit.
  allD={(u,v)for x in W for i,u in enumerate(x) for v in x[i+1:]};extra={(u,v)for (u,v) in allD if (v,u)in allD and O[u]*p[v]<O[v]*p[u]}
  targets=[x for x in W if all(x.index(u)<x.index(v) for u,v in extra)]
  for tar in targets:
   ct['universal_smith_anchors']+=1
   for x in W:assert costs(x,tar,O,p)[0]==0
 return dict(stats=dict(ct))
def cases():
 # Broad dates; irrespective of span, only adjacent transpositions are legal across two chains.
 n=500;A=tuple(range(250));B=tuple(range(250,500));p=A+B;q=B+A;F=posdist(p,q)//2;K=inversions(p,q)
 # One true native chain of 499 tasks plus a single original task; each word fixes its gap.
 H,M,L=50000,25000,0;O=[H]*249+[M]+[L]*249+[M];ps=[10000]*n;qs=[1]*n;chain=tuple(range(499));price=[fee(chain[:t]+(499,)+chain[t:],O,ps,qs,1)for t in range(500)];cap=price[0];assert min(price)==cap==price[-1] and sum(c<=cap for c in price)==2
 return dict(two_independent_chains_500=dict(n=n,first_chain=250,second_chain=250,geometry_diameter_exact=F,pair_inversions=K,raw_arrows=498),
  one_native_task_crossing_499_chain=dict(n=n,dense_nontrivial_windows=False,raw_arrows=498,all_original_schedules=500,B=cap,endpoints_same_native_fee=True,all_498_physically_intermediate_words_over_B=True,minimal_peak_extra_fee=max(price)-cap,critical_insertion_gaps_at_peak=[i for i,c in enumerate(price)if c==max(price)],changed_physical_ranks_between_only_two_affordable_words=n))
if __name__=='__main__':print(json.dumps(dict(**run(),**cases()),indent=2))
