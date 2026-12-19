"""Independent native full-word checks, arc-compilation boundary and long core."""
from itertools import permutations,product,combinations
from random import Random
from collections import Counter
from math import exp
import json
from cycle_formula import CycleGeometry
from geometry_check import trial,direct
from native_events import Events,signed_demand_input,build_word

def tiny():
 rng=Random(91928031);st=Counter()
 for j in range(90):
  n=(4,5,6,7,8)[j%5] if j<10 else (4,5,6,7)[j%4];A,B,W,w,e=trial(rng,n);G=CycleGeometry(w,e,W,A,B);legal=[]
  for pi in permutations(range(n)):
   cl=direct(pi,A,B,W,w,e);st['raw_permutations']+=1
   if cl is None:continue
   v=G.decode(pi);assert v is not None;legal.append((pi,cl,v))
  st['actual_geometry_orders']+=len(legal);st['models']+=1
  for h in range(26):
   pi,co,_=rng.choice(legal);pool=list(zip(pi,pi[1:])) if h%3==0 else [(u,v) for u in range(n) for v in range(n) if u!=v]
   arcs=rng.sample(pool,rng.randrange(1,min(5,len(pool))+1));E=Events(G,arcs);true=[]
   for p,cl,x in legal:
    edges=set(zip(p,p[1:]));yes=all(a in edges for a in arcs)
    assert E.accepts(x)==yes
    if yes:true.append((p,cl,x))
    st['physical_arc_collections_evaluated']+=1
   z=E.solve();assert (z is not None)==bool(true)
   co=rng.choice(legal)[1];pins=G.all_threshold_values(co);v=E.solve(pins)
   assert (v is not None)==any(cl==co for _,cl,_ in true)
   if v is not None:assert E.direct(v) and G.witness(v)[1]==co
   st['free_clock_satisfiability_queries']+=1;st['fixed_clock_satisfiability_queries']+=1
   st['actual_nontaut_ternary_clauses']+=len(E.triples)
 return dict(st)

def sharp():
 # Exterior 1,2,3 or 3,1,2. Marker 0. Native requested link 1->2.
 A=(0,1,2,3);B=(3,0,1,2);w=((0,3),)*4;e=();W=((0,),)
 G=CycleGeometry(w,e,W,A,B);E=Events(G,[(1,2)])
 ps=[A,(1,2,3,0),B];model=[G.decode(p) for p in ps];assert all(E.direct(x) and E.accepts(x) for x in model)
 m=[sum(x[i] for x in model)>=2 for i in range(G.sat.n)];pi,clock=G.witness(m)
 assert (pi==(1,0,2,3) and clock==(1,) and not E.accepts(m) and not E.direct(m))
 # Independent n<=3 complete check of all ordered named blocks/groupings up to relabeling,
 # all two exterior donors, all physical configurations, arbitrary families of requested links.
 # For any triple of configurations fix their *common* native links, then demanding a subset
 # is weaker; windows/DAG can only restrict the base geometry, already majority-closed.
 count=0
 for n in range(1,4):
  for total in range(n+1):
   for sep in product((0,1),repeat=max(0,total-1)):
    W=[]
    for u in range(total):
     if not u or sep[u-1]:W.append([])
     W[-1].append(u)
    outside=tuple(range(total,n));A0=tuple(range(n))
    for EB in permutations(outside):
     B0=tuple(range(total))+EB;F=CycleGeometry(((0,n-1),)*n,(),W,A0,B0);rows=[]
     for p in permutations(range(n)):
      m=F.decode(p)
      if m is not None:rows.append((m,set(zip(p,p[1:]))))
     for (x,ex),(y,ey),(z,ez) in combinations(rows,3):
      mid=[sum(t[i] for t in (x,y,z))>=2 for i in range(F.sat.n)];p=F.witness(mid)[0];assert ex&ey&ez<=set(zip(p,p[1:]));count+=1
 return dict(n=4,all_original_windows_open=True,DAG_empty=True,parents=[A,B],marked_word=[0],native_adjacent_link=[1,2],three_legal_words=ps,physical_clocks=[p.index(0) for p in ps],forbidden_median_word=pi,clock_of_median=clock,ternary_clauses=[list(t) for t in sorted(E.triples)],smaller_triples_exhaustively_checked=count)

def sharp_clock_projection():
 A=(0,2,3,1,4);B=(4,0,1,2,3);W=((0,),(1,));G=CycleGeometry(((0,4),)*5,(),W,A,B);E=Events(G,[(2,3)])
 ps=[A,B,(2,3,0,4,1)];xs=[G.decode(p) for p in ps];cl=[G.witness(x)[1] for x in xs]
 assert all(E.direct(x) for x in xs);med=tuple(sorted(col)[1] for col in zip(*cl));assert cl==[(0,3),(1,2),(2,4)] and med==(1,3)
 witnesses=[]
 for p in permutations(range(5)):
  z=G.decode(p)
  if z is not None and G.witness(z)[1]==med:witnesses.append(p);assert not E.direct(z)
 assert len(witnesses)==2 and E.solve(G.all_threshold_values(med)) is None
 return dict(n=5,all_original_dates_open=True,DAG_empty=True,marked_words=W,parents=[A,B],common_required_arc=[2,3],three_actual_witnesses=ps,three_actual_clocks=cl,forbidden_median_clock=med,all_original_base_domain_words_at_median=witnesses)

def parity_tests():
 rng=Random(1510801);ct=Counter()
 for j in range(70):
  k=(3,4,5,6,7)[j%5];es=[(i,(i+1)%k,rng.randrange(2)) for i in range(k)]
  for i,h in combinations(range(k),2):
   if rng.random()<.19:es.append((i,h,rng.randrange(2)))
  d=signed_demand_input(k,es);G=CycleGeometry(d['w'],(),(),d['A'],d['B']);E=Events(G,d['arcs']);assert not E.triples
  anyvalid=False
  for x in product((0,1),repeat=k):
   p=build_word(d,x);po={u:i for i,u in enumerate(p)};t=[po[v]==po[u]+1 for u,v in d['arcs']];want=[(x[i]^x[h])==s for i,h,s in es];assert t==want
   model=G.decode(p);assert model is not None and E.accepts(model)==all(t);anyvalid|=all(t);ct['physical_parity_words']+=1;ct['labelled_edge_truths']+=len(es)
  assert (E.solve() is not None)==anyvalid;ct['signed_native_graphs']+=1
 k=125;es=[(i,(i+1)%k,1) for i in range(k)];d=signed_demand_input(k,es);G=CycleGeometry(d['w'],(),(),d['A'],d['B']);E=Events(G,d['arcs']);assert not E.triples and E.solve() is None
 # For each deleted demand build a literal physical order satisfying the other 124,
 # and verify also via original 2SAT compiler, not just an abstract parity count.
 for skip in range(k):
  x=[0]*k
  for j in range(1,k):x[(skip+1+j)%k]=1-x[(skip+j)%k]
  word=build_word(d,x);pos={u:i for i,u in enumerate(word)};t=[pos[v]==pos[u]+1 for u,v in d['arcs']];assert [i for i,y in enumerate(t) if not y]==[skip]
  part=Events(G,d['arcs'][:skip]+d['arcs'][skip+1:]);z=part.solve();assert z is not None and part.direct(z)
 for p in (d['A'],d['B']):
  es2=set(zip(p,p[1:]));assert not any(e in es2 for e in d['arcs'])
 fx={v for a in d['arcs'] for v in a};outside=tuple(v for a in d['arcs'] for v in a)+tuple(v for v in d['A'] if v not in fx);edges=set(zip(outside,outside[1:]));assert all(e in edges for e in d['arcs'])
 # O=0,p=q=L0=1 makes raw ledger C=500 for every word. Each selected native edge has S=100.
 Q=500;norm=Q+100*499;score=lambda h:100*(Q+100*h)/norm*exp(-1)
 return dict(small=dict(ct),n500=dict(n=500,cycles=k,DAG_empty=True,all_original_windows_open=True,distinguished_labelled_arcs=k,all_arcs_have_disjoint_jobs=True,each_arc_demands='neighbor cycle XOR = 1',all_together_geometrically_impossible_in_two_donor_domain=True,every_single_deletion_original_witness_and_SAT=True,largest_jointly_satisfiable_count=124,inside_true_shared_parent_C=500,native_B=500,both_parent_target_arcs=0,optimal_rank_domain_score=score(124),parent_score=score(0),outside_legal_exactly_all_125=True,outside_score=score(125),scope='designed rank-domain mechanism; outside there is no intrinsic native infeasibility'))
if __name__=='__main__':print(json.dumps(dict(geometry=tiny(),sharp_moving_arc=sharp(),sharp_clock_projection=sharp_clock_projection(),native_parity=parity_tests()),indent=2))
