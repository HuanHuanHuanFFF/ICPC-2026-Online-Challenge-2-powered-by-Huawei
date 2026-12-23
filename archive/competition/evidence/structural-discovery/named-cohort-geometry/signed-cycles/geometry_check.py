from cycle_formula import CycleGeometry
from itertools import permutations,product,combinations_with_replacement,combinations
from collections import Counter,defaultdict
from random import Random
import json
def compose(E,W,X):
 z=[];j=0
 for i in range(len(E)+1):
  while j<len(W) and X[j]==i:z.extend(W[j]);j+=1
  if i<len(E):z.append(E[i])
 return tuple(z)
def trial(rng,n,g=None):
 lab=list(range(n));rng.shuffle(lab);g=rng.randrange(0,min(3,n-1)+1) if g is None else g;W=[[v] for v in lab[:g]];q=g
 if g and n-g>=2 and rng.randrange(4)==0:W[-1].append(lab[g]);q+=1
 E=lab[q:];other=E[:];rng.shuffle(other);A=compose(E,W,sorted(rng.randrange(len(E)+1) for _ in W));B=compose(other,W,sorted(rng.randrange(len(E)+1) for _ in W))
 pa={u:i for i,u in enumerate(A)};pb={u:i for i,u in enumerate(B)};w=[(min(pa[u],pb[u]) if rng.random()<.55 else 0,max(pa[u],pb[u]) if rng.random()<.55 else n-1) for u in range(n)]
 ed=[(u,v) for u in lab for v in lab if pa[u]<pa[v] and pb[u]<pb[v] and rng.random()<.27];return A,B,W,w,ed
def direct(pi,A,B,W,w,ed):
 mark={v for b in W for v in b};EA=[v for v in A if v not in mark];EB=[v for v in B if v not in mark];ex=[v for v in pi if v not in mark]
 if not all(z in (a,b) for z,a,b in zip(ex,EA,EB)):return None
 pos={v:i for i,v in enumerate(pi)};clock=tuple(pos[b[0]] for b in W)
 if any(tuple(pi[t:t+len(b)])!=tuple(b) for b,t in zip(W,clock)) or any(a+len(b)>k for a,b,k in zip(clock,W,clock[1:])):return None
 if any(not l<=pos[u]<=r for u,(l,r) in enumerate(w)) or any(pos[u]>=pos[v] for u,v in ed):return None
 return clock
def micro():
 rng=Random(192606);st=Counter()
 for j in range(130):
  n=(5,6,7,8)[j%4] if j<28 else (5,6,7)[j%3];A,B,W,w,ed=trial(rng,n);F=CycleGeometry(w,ed,W,A,B);arr=[];shape=defaultdict(set)
  for pi in permutations(range(n)):
   orig=direct(pi,A,B,W,w,ed);st['raw_full_permutations']+=1
   if orig is None:continue
   val=F.decode(pi);assert val is not None and F.witness(val)==(pi,orig);arr.append((orig,tuple(val)));shape[orig].add(tuple(val[1:F.k+1]))
  count=0
  for X in combinations_with_replacement(range(F.c+1),F.g):
   clock=tuple(x+F.T[j] for j,x in enumerate(X));pins=F.all_pins(clock);exists=F.sat.analysis(pins)
   assert (exists is not None)==(clock in shape)
   if exists is not None:assert F.witness(exists)[1]==clock
   for bits in product((False,True),repeat=F.k):
    model=[True]+list(bits)+[x<=i for i in range(F.c) for x in X];yes=F.sat.accept(model)
    assert yes==(bits in shape.get(clock,set()));count+=yes;st['explicit_geometry_model_decisions']+=1
   if clock in shape:
    for a,b in combinations(shape[clock],2):
     assert tuple(x and y for x,y in zip(a,b)) in shape[clock] and tuple(x or y for x,y in zip(a,b)) in shape[clock];st['fixed_clock_cycle_meet_join_pairs']+=1
  assert count==len(arr);st['genuine_native_domain_words']+=len(arr);st['models']+=1
  for _ in range(12):
   rows=rng.choices(arr,k=3);mv=[sum(t[1][i] for t in rows)>=2 for i in range(F.sat.n)];med=tuple(sorted(x[0][j] for x in rows)[1] for j in range(F.g))
   c=F.witness(mv);assert c is not None and c[1]==med;st['true_joint_majorities']+=1
  for _ in range(22):
   groups=[]
   for l in range(rng.randrange(1,7)):
    if F.g and rng.random()<.65:
     b=rng.randrange(F.g);groups.append(F.clock_pins(b,rng.randrange(n)))
    elif F.k:groups.append((2*rng.randrange(1,F.k+1)+rng.randrange(2),))
    else:groups.append((rng.randrange(2),))
   ok=lambda mod,ps:all(mod[v//2]==bool(v&1) for q in ps for v in q)
   truth=any(ok(v,groups) for _,v in arr);core=F.pin_core(groups)
   assert truth==(core is None)
   if core is not None:assert len(core) in (1,2) and not any(ok(v,[groups[i] for i in core]) for _,v in arr);st['verified_at_most_two_pin_conflicts']+=1
   st['mixed_pin_collections']+=1
 return dict(st)
def three_donor():
 P=((3,0,2,4,5,1),(3,5,2,0,1,4),(0,2,5,1,4,3));W=((0,),(1,));n=6
 w=[(0,5)]*6;w[2]=(1,2);w[5]=(0,4);ex=[tuple(v for v in pi if v>1) for pi in P];allowed=list(map(set,zip(*ex)));clocks=[tuple(pi.index(j) for j in (0,1)) for pi in P];median=tuple(sorted(t)[1] for t in zip(*clocks));ranks=[]
 for e in permutations(range(2,6)):
  if all(v in a for v,a in zip(e,allowed)):
   pi=compose(e,W,(median[0],median[1]-1));assert not all(l<=pi.index(v)<=r for v,(l,r) in enumerate(w));ranks.append(e)
 assert all(all(l<=pi.index(v)<=r for v,(l,r) in enumerate(w)) for pi in P)
 return {'n':6,'DAG_empty':True,'nondefault_windows':{'2':[1,2],'5':[0,4]},'witnesses':P,'clocks':clocks,'impossible_median':median,'all_rank_union_exteriors':ranks}
def smaller():
 stat=Counter()
 for n in range(3,6):
  for g in range(2,n-1):
   fam=[]
   for pi in permutations(range(n)):
    pos=tuple(pi.index(v) for v in range(n));c=pos[:g]
    if tuple(sorted(c))==c:fam.append((pi,pos,c,tuple(v for v in pi if v>=g)))
   for P in combinations(fam,3):
    md=tuple(sorted(x)[1] for x in zip(*(t[2] for t in P)))
    if any(q[2]==md for q in P):continue
    row=list(zip(*(p[1] for p in P)));allowed=list(map(set,zip(*(p[3] for p in P))))
    def yes(z):
     pi,q,c,e=z
     return c==md and all(v in a for v,a in zip(e,allowed)) and all(min(t)<=x<=max(t) for t,x in zip(row,q)) and all(not all(a<b for a,b in zip(row[u],row[v])) or q[u]<q[v] for u in range(n) for v in range(n))
    assert any(yes(z) for z in fam);stat[f'n{n}_g{g}_potentially_new_median']+=1
 return dict(stat)
if __name__=='__main__':print(json.dumps({'micro':micro(),'three_donor_failure':three_donor(),'smallest_size_exhaustive':smaller()},indent=2))
