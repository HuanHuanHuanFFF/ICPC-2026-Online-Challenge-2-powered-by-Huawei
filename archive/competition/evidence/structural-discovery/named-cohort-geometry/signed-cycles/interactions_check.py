from native_interactions import *
from boolean_fee import *
from geometry_check import direct
from two_parent import original
from type_cactus import cmp_score
from itertools import combinations,product
from collections import Counter
from functools import cmp_to_key
from random import Random
import json
def check():
 rng=Random(283110);st=Counter()
 for m in range(96):
    k=1+m%7;fields=[rng.randrange(-17,18) for _ in range(k)];pairs={(i,j):rng.randrange(-8,9) for i,j in combinations(range(k),2) if rng.random()<.48}
    d=encode(fields,pairs);G=CycleGeometry(d['w'],(),[],d['A'],d['B']);C=native_cost(G,d['O'],d['p'],d['q'],1);base=original_fee(d,d['A']);assert C.c==base
    ids={i:G.port[I[0]] for i,I in d['slots'].items()}
    assert all(C.h[ids[i]]==fields[i] for i in range(k)) and all(C.J[tuple(sorted((ids[i],ids[j])))]==pairs.get((i,j),0) for i,j in combinations(range(k),2))
    for x in product((0,1),repeat=k):
        pi=physical(d,x);assert set(pi)==set(d['A']) and original_fee(d,pi)==base+target(d,x);st['physical_permutations_and_fee_values']+=1
    st['prescribed_quadratic_tables']+=1
 return dict(st)
def large():
 k=15;a=100;fields=[-a*(k-1)]*k;pairs={(i,j):2*a for i,j in combinations(range(k),2)};d=encode(fields,pairs,pad=500);G=CycleGeometry(d['w'],(),[],d['A'],d['B']);F=native_cost(G,d['O'],d['p'],d['q'],1)
 base=original_fee(d,d['A']);vals=Counter()
 for x in product((0,1),repeat=k):
    c=original_fee(d,physical(d,x));s=sum(x);assert c==base-a*s*(k-s);vals[c]+=1
 mx=min(vals);z=optimise(F,G,force_double=True,seeds=(G.decode(d['A']),G.decode(d['B'])));theory=base-a*(k*(k-1)//2);assert z['lower']==theory and mx-z['lower']==4900
 ratio=lambda i,j:(d['O'][i]*d['p'][j]>d['O'][j]*d['p'][i])-(d['O'][i]*d['p'][j]<d['O'][j]*d['p'][i]);outside=tuple(sorted(d['A'],key=cmp_to_key(ratio)));outcost=original_fee(d,outside);assert outcost<mx-1
 return dict(n=500,variables=k,requested_pair_terms=len(pairs),active_physical_ranks=d['unpainted_size'],fixed_padding=500-d['unpainted_size'],max_O=max(d['O']),p_values=sorted(set(d['p'])),all_windows_open_DAG_empty=True,
  all_raw_configurations_checked=sum(vals.values()),fee_at_each_donor=base,minimum_original_rank_union_fee=mx,minimum_multiplicity=vals[mx],half_integral_lower=z['lower'],certified_gap_to_true_min=mx-z['lower'],
  raw_unrestricted_witness_cost=outcost,one_exact_budget=mx,ascending_subset_sizes_accepted_at_exact_budget=[7,8],
  interpretation='A pure-fee constructed interval: 15 mutually coupled switch variables, not observed ordinary input.')
def majority_budget():
 # F=x+y-z, B=C(000)+1. Both donors 000 and 111 are affordable; median of three other affordable choices is not.
 d=encode([1,1,-1],{});base=original_fee(d,d['A']);C=base+1;pts=[(1,0,0),(0,1,0),(1,1,1)];m=tuple(sorted(v)[1] for v in zip(*pts));fs=[original_fee(d,physical(d,x)) for x in pts]
 assert all(z<=C for z in fs) and original_fee(d,physical(d,m))>C and original_fee(d,d['B'])<=C
 return dict(n=d['n'],B=C,donors=[original_fee(d,d['A']),original_fee(d,d['B'])],three_budget_bounds=fs,three_vectors=pts,forbidden_majority=m,its_cost=original_fee(d,physical(d,m)))
def budget_tangent():
 A=(0,1,2,3);B=(2,3,0,1);w=[(0,3)]*4;O=[5,2,1,10];p=[4,4,10,3];q=[1]*4;G=CycleGeometry(w,[],[],A,B)
 S=lambda u,v:{(1,2):35000,(3,2):85000}.get((u,v),0);R=lambda u,v:0;Q=5000;cap=153;seed=G.decode(A)
 no=tangent_certificate(G,(),O,p,q,1,S,R,Q,cap,seed);yes=tangent_certificate(G,(),O,p,q,1,S,R,Q,cap,seed,14500000000);assert not no['certified'] and yes['certified']
 rows=[]
 for x in product((0,1),repeat=G.k):
  pi=G.witness([1]+list(x))[0];z=original(pi,w,[],O,p,q,1,S,R);rows.append((pi,z))
 assert any(z[0]>cap and cmp_score(z,yes['candidate'],Q,cap)>0 for pi,z in rows)
 return dict(n=4,all_windows_open_DAG_empty=True,O=O,p=p,q=q,L0=1,Qm=Q,B=cap,A=A,B_parent=B,nonzero_gains_m={'1->2':35000,'3->2':85000},all_words_with_C_Gm_Rm=rows,
 ordinary_tangent_failed=not no['certified'],tangent_with_nonnegative_extra_original_fee_weight=14500000000,certified_at_B=tuple(yes['candidate']),cut_lower= yes['lower'],candidate_integer_energy=yes['energy'])
if __name__=='__main__':print(json.dumps({'arbitrary_energies':check(),'fully_native_500':large(),'budget_breaks_geometry_majority':majority_budget(),'active_budget_tangent':budget_tangent()},indent=2))
