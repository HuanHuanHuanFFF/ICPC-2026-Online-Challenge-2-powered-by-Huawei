from phase_cut import *
from itertools import product,permutations
from collections import Counter
from random import Random
from math import factorial
import json
def micro():
 rng=Random(12196127);st=Counter()
 for j in range(80):
  g=1+j%3;k=2+j%3;spare=1 if j%4==0 and g+k<8 else 0;n=g+k+spare;D=Physical([rng.randrange(20) for _ in range(n)],[rng.randrange(1,12) for _ in range(n)],L0=5)
  z=list(range(g));home=[rng.randrange(g) for i in range(k)];members=[[g+i] for i in range(k)];fixed=[];E=[]
  if spare:
   if j%8==0:members[-1].append(n-1);E=[(members[-1][0],n-1)] if j%16==0 else []
   else:fixed.append((rng.randrange(g+1),Spectrum(D,[n-1])))
  mo=[(home[i],Spectrum(D,m,E if i==k-1 else [],check=True)) for i,m in enumerate(members)];F=Phases(D,[(u,) for u in z],mo,fixed)
  # Only arrows between singletons with a Smith-compatible total order, so within-tier
  # Smith ordering remains legitimate (topological tie break by original insertion index).
  ordered=sorted((i for i in range(k) if len(members[i])==1),key=lambda i:(Fraction(D.O[members[i][0]],D.p[members[i][0]]),i))
  arcs=[(i,h) for i,h in combinations(ordered,2) if rng.randrange(5)==0];edges=E+[(members[i][0],members[h][0]) for i,h in arcs]
  known={}
  for pi in permutations(range(n)):
   pos={u:i for i,u in enumerate(pi)}
   if any(pos[u]>=pos[v] for u,v in zip(z,z[1:])) or any(pos[u]>=pos[v] for u,v in edges):continue
   phase=lambda a:sum(pos[v]<pos[a] for v in z)
   if any(any(phase(u)!=h for u in ww.labels) for h,ww in fixed):continue
   t=[phase(a[0]) for a in members]
   if any(t[i] not in (h,h+1) or any(phase(v)!=t[i] for v in members[i]) for i,h in enumerate(home)):continue
   x=tuple(t[i]-h for i,h in enumerate(home));c=D.native(pi);known[x]=min(c,known.get(x,c))
  Fpure=F.cut(F.fee,arcs);assert (Fpure is not None)==bool(known);st['raw_permutations']+=factorial(n);st['models']+=1
  if known:assert Fpure[0]==min(known.values())
  for x in product((0,1),repeat=k):
   legal=all(home[u]+x[u]<=home[v]+x[v] for u,v in arcs);assert legal==(x in known)
   if legal:assert known[x]==F.fee.val(x);st['raw_correct_conditional_minima']+=1
  for r in range(5):
   V=Qubo(k).add(F.fee,1+r)
   for i in range(k):V.var(i,rng.randrange(-25,26))
   pins=[(i,rng.randrange(2)) for i in range(k) if rng.randrange(6)==0];y=F.cut(V,arcs,pins);fits=[x for x in known if all(x[i]==b for i,b in pins)]
   if fits:assert y[0]==min(V.val(x) for x in fits)
   else:assert y is None
   st['signed_weighted_cut_queries']+=1
 return dict(st)
def boundary():
 n=4;D=Physical([0,0,1,3],[1,1,1,1]);z=(0,1);m=(2,3);A={}
 for p in permutations(range(n)):
  if p.index(0)>p.index(1):continue
  t=tuple(sum(p.index(v)<p.index(u) for v in z) for u in m)
  c=D.native(p);A[t]=min(c,A.get(t,c))
 def monge(orders):
  a,b=orders
  return all(A[a[i],b[j]]+A[a[i+1],b[j+1]]<=A[a[i+1],b[j]]+A[a[i],b[j+1]] for i in range(2) for j in range(2))
 pairs=list(product(permutations(range(3)),repeat=2));assert not any(monge(p) for p in pairs)
 # Also a signed-binary frustrated cycle if individually proposed phase choices skip intermediate phases.
 H=[(0,1),(0,2),(1,2),(0,1)];J=[]
 for i,j in combinations(range(4),2):
  a,b=H[i];c,d=H[j];w=(j-i)*(int(a<=d<b)-int(a<=c<b))
  if w:J.append((i,j,w))
 assert all(any(((-1 if x[i]^x[j] else 1)*v)>0 for i,j,v in J) for x in product((0,1),repeat=4))
 return dict(native_three_phase_obstruction=dict(n=n,raw_empty_windows=True,only_native_arrow=[0,1],mobile_labels=m,physical_fee_table=[[A[i,j] for j in range(3)] for i in range(3)],all_nine_assignments_exist=True,distinct_row_column_reorders=len(pairs),successful_Monge_reorders=0,scope='rules out ordered-label submodular/Monge extension retaining an independent linear order for each label; not impossibility of other algorithms'),nonconsecutive_binary_subdomain=dict(home_interval_choices=H,mixed_fee_terms=J,all_16_gauges_fail=True,explicit_scope='conditional two-tier menu, not claimed enforced by raw interval/DAG alone'))
if __name__=='__main__':print(json.dumps(dict(micro=micro(),boundary=boundary()),indent=2))
