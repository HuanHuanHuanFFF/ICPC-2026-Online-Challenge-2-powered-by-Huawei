from global_rent import Physical,DisjointRent,Atlas,fee_set_cover
from itertools import combinations,permutations,product
from collections import Counter
from random import Random
from fractions import Fraction
from math import exp,log,factorial
import json

def raw_micro():
 rng=Random(5519689);st=Counter();sign=Counter()
 for t in range(60):
  n=(4,5,6,7,8)[t%5] if t<10 else (4,5,6,7)[t%4]
  D=Physical([rng.randrange(9) for i in range(n)],[rng.randrange(1,8) for i in range(n)],[rng.randrange(1,5) for i in range(n)],rng.randrange(1,12))
  ids=list(range(n));rng.shuffle(ids);words=[]
  while len(ids)>=2:
   ll=3 if len(ids)>=3 and rng.random()<.3 else 2;words.append(tuple(ids[:ll]));ids=ids[ll:]
   if rng.random()<.12:break
  Q=DisjointRent(D,words);P=list(permutations(range(n)));vals,_=fee_set_cover(D,words,P);st['raw_permutations']+=len(P);st['models']+=1
  for m,f in enumerate(vals):
   on=[j for j in range(len(words)) if m>>j&1];s,pi=D.optimum([words[j] for j in on]);assert D.native(pi)==f==Q.value(on)==s
   st['independent_global_subset_minima']+=1
  for i in range(len(words)):
   for j in range(i,len(words)):
    z=Q.gram(i,j)
    if i==j:assert z>=0
    else:assert Q.J[i,j]==z;sign['positive' if z>0 else 'negative' if z<0 else 'zero']+=1
    st['integral_gram_checks']+=1
  # Pre-existing selected words; remaining ranks are changed into real indivisible tokens.
  on=words[:rng.randrange(len(words)+1)];A=Atlas(D,on);T=A.tokens;k=len(T);bestA={};bestP={}
  for order in permutations(range(k)):
   pi=tuple(v for a in order for v in T[a]);cost=D.native(pi);st['raw_contracted_orders']+=1
   for i,r in enumerate(order):
    if i+1<k:
     key=r,order[i+1];bestA[key]=min(cost,bestA.get(key,cost))
    for h in order[i+1:]:
     key=r,h;bestP[key]=min(cost,bestP.get(key,cost))
  for i in range(k):
   for j in range(k):
    if i!=j:
     assert bestA[i,j]==A.joint(i,j) and bestP[i,j]==A.before(i,j);st['true_directed_contact_and_precedence_pairs']+=1
 return dict(st),dict(sign)

def disjoint_pressure(k=250):
 n=2*k;D=Physical([0]*k+[2]*k,[1]*n,L0=200000);W=[(i,k+i) for i in range(k)];Q=DisjointRent(D,W);assert len(set(Q.lin))==1 and Q.lin[0]==0 and set(Q.J.values())=={2}
 val0=Q.base;B=val0+(k-1)*(k-2);x=k-1
 words=lambda s:W[:s]
 # Actual physical optimal schedules, plus exclusion for arbitrary other permutations through the bound.
 for s in (0,1,2,119,248,249,250):
  v,pi=D.optimum(words(s));wanted=val0+s*(s-1);assert v==wanted==Q.value(range(s))
  pos={u:i for i,u in enumerate(pi)};attained=sum(pos[j]==pos[i]+1 for i,j in W)
  if s:assert attained==s
 R=0;q=n
 def score(s):return 100*(q+100*s)/(q+100*(n-1))*exp(-(val0+s*(s-1))/B)
 assert 100/(q+100*k)>(2*(k-1))/B
 pi=tuple([k-1]+[v for b in words(k-1) for v in b]+[2*k-1]);assert D.native(pi)==B and len(set(pi))==n
 return dict(n=n,all_dates_open=True,DAG_empty=True,global_full_permutation_claim=True,L0=D.L0,p_q=1,low_O=0,high_O=2,Q_total=q,R=R,selected_labels_give_gain=100,other_gains=0,disjoint_label_demands=k,individual_minimum_fee_increment=0,every_mixed_fee_increment=2,global_free_fee=val0,native_B=B,all_k_minimum_original_fee=Q.value(range(k)),last_demand_would_overspend=Q.value(range(k))-B,every_249_demand_subset_has_explicit_B_schedule=True,minimal_infeasible_core_size=k,true_optimal_target_edges=x,global_optimal_original_score=score(x),structural_proof='Cmin(s)=Cbase+s(s-1), every s>=1 attainable without incidental extra links; score strictly increasing on s<=249',example_attaining_order=pi)
def boundaries():
 # Unbounded-degree formula for a simple path of overlapping adjacent-pair requests.
 degrees=[]
 for k in range(2,8):
  D=Physical([0]*(k-1)+[k,1],[1]*(k+1));w=[(i,i+1) for i in range(k)];v,_=fee_set_cover(D,w,permutations(range(k+1)))
  for mask,u in enumerate(v):
   run=0
   for edge in reversed(range(k-1)):
    if not mask>>edge&1:break
    run+=1
   expect=k if mask>>(k-1)&1 else 1+run;assert u-D.C0==expect
  coeff=sum(a*(-1)**(k-s.bit_count()) for s,a in enumerate(v));assert coeff==-1
  degrees.append(dict(k=k,subsets=len(v),raw_native_permutations=factorial(k+1),top_mobius=coeff))
 O=[1,0,0,1,0,1];D=Physical(O,[1]*6);W=[(0,1),(2,3),(4,5)];E=(0,2);plain=DisjointRent(D,W);out=[]
 for name,cond in [('one_DAG_edge_0_before_2',lambda p:p.index(0)<p.index(2)),('one_date_label0_not_last',lambda p:p.index(0)<=4)]:
  P=[p for p in permutations(range(6)) if cond(p)];v,_=fee_set_cover(D,W,P);t=[a-D.C0 for a in v];d=sum(a*(-1)**(3-s.bit_count()) for s,a in enumerate(v));assert d!=0 and all(plain.value([i for i in range(3) if s>>i&1])<=a for s,a in enumerate(v))
  out.append(dict(name=name,native_raw_permutations=len(P),minimum_all_before_by_mask=t,third_mixed_difference=d))
 # The two signs actually arise, on minimal four-task forms.
 def J(vals):
  D=Physical(vals,[1]*4);f=DisjointRent(D,[(0,1),(2,3)]);return f.J[0,1],str(f.gram(0,1))
 assert J([0,2,0,2])==(2,'2');assert J([0,2,1,3])==(-1,'-1')
 return dict(overlap_path=degrees,full_scale_formula_at_499='assign 498 leading O=0, then O=499 and 1; p=1. Full 499-way coefficient = -1 by proof, no 2^499 enumeration.',disjoint_native_constraints=out,both_gram_signs={'O_0_2_0_2':2,'O_0_2_1_3':-1})
def atlas_pressure():
 n=500;D=Physical(list(range(n)),[1]*n,L0=1);A=Atlas(D);base=A.base;g=A.joint(0,n-1)-base;rev=A.joint(n-1,0)-base
 a,pi=D.optimum([(0,n-1)]);b,pj=D.optimum([(n-1,0)]);assert base+g==a and base+rev==b and rev==g+499==62749
 B=base+rev-1
 return dict(n=n,full_date_no_DAG=True,O='0,1,...,499',p_q_L0=1,global_unrestricted_Cmin=base,raw_pair_inversion=499,normal_contact_debit=g,reverse_precedence_debit=rev,reverse_contact_debit=rev,native_B=B,exactly_one_over_B_if_high_before_low=b-B,all_normal_contact_original_witness_cost=a,reverse_original_witness_cost=b)
if __name__=='__main__':
 a,b=raw_micro();print(json.dumps(dict(native_micro=a,interaction_signs=b,designed_global_500=disjoint_pressure(),sharp_boundaries=boundaries(),all_pair_budget_atlas=atlas_pressure()),indent=2))
