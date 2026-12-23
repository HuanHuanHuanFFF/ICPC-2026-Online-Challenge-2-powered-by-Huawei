"""Two previously authorized frozen user-owned inputs; no historical candidate, no strong solver."""
from gap_language import *
from owned_field import parse
from math import exp,log
from hashlib import sha256
from fractions import Fraction
import json
ROOT=Path(__file__).resolve().parents[2]
def score(tr,Q,B,n):
 c,g,r=tr;return 100*(Q+g)/(Q+100000*(n-1))*exp(-c/B-r/500000)
def one_turn(L,parent,B,Q):
 d=L.decompose(parent);assert d is not None;mask,items=d;ms=[0]+list(mask)+[0];p0=L.original(parent);best=None;pick=None;count=0
 for h in range(L.H):
  if not L.M[h]:continue
  A,B0,C=ms[h:h+3]
  for b in range(1<<len(L.M[h])):
   for u in L.raw[h].get((A,b),()):
    for v in L.raw[h+1].get((b,C),()):
     tr=tuple(a+x+y-m-n for a,x,y,m,n in zip(p0,u.tr,v.tr,items[h].tr,items[h+1].tr));count+=1
     if tr[0]>B:continue
     if best is None or cmp_score(tr,best,Q,B)>0:best=tr;pick=(h,b,u,v)
 if pick is None:return dict(local_pair_menus=count,legal_one_cohort=False)
 h,b,u,v=pick;q=list(items);q[h]=u;q[h+1]=v;pi=tuple(t for z in q for t in z.word);assert L.original(pi)==best
 return dict(local_pair_menus=count,legal_one_cohort=True,best_one_cohort_triple=best,best_one_cohort_score=score(best,Q,B,L.n),cohort=h,chosen_mask=b)
def study(L,root,B,Q):
 roottr=L.original(root);assert roottr is not None and L.decompose(root) is not None;F=L.price(1,0,0,arc=True);assert F
 minC=F['tr'][0];apr=F['arc'];pure_pruned=L.price(1,0,0,arc=True,raw_arc=False)['arc'];parent_arcs=set(zip(root,root[1:]));n=L.n;domn,dommask=L.counts();sat={e for e,c in apr.items() if c<=B};satpr={e for e,c in pure_pruned.items() if c<=B}
 base=dict(physical_labels=n,cohorts=L.H,moving_tasks=sum(len(x) for x in L.M),raw_geometry_count=str(domn),cohort_mask_geometry_count=str(dommask),root_C_Gm_Rm=roottr,root_raw_on_budget=roottr[0]<=B,root_score_if_within_budget=score(roottr,Q,B,n) if roottr[0]<=B else None,true_minimum_native_domain_C=minC,true_minimum_witness_Gm_Rm=F['tr'][1:],original_B=B,build=dict(L.count),
     distinct_geometric_adjacent_links_in_domain=len(apr),distinct_hard_feasible_adjacent_links_in_domain=len(sat),new_hard_feasible_vs_supplied_simple_seed=len(sat-parent_arcs),incorrect_Pareto_arc_query_geometry_loss=len(set(apr)-set(pure_pruned)),incorrect_Pareto_hard_feasible_arc_loss=len(sat-satpr),incorrect_Pareto_hard_fee_overestimate=sum(pure_pruned.get(e,10**60)>v for e,v in apr.items()),one_cohort=one_turn(L,root,B,Q))
 if minC>B:base['conclusion']='No original hard-budget completion in this specified finite language.';return base
 best=F['tr'];word=F['word'];proof=False;zero=[];trace=[];hires=None;upper=float('inf');tight=None;hseen=set();bracketed=False
 def add(tr,pi):
  nonlocal best,word
  if tr[0]<=B and cmp_score(tr,best,Q,B)>0:best=tr;word=pi
 add(roottr,root)
 def evalprice(anchor,H,mu):
  nonlocal upper,tight,proof
  ac=500000*H+mu;bg=-500000*B;rr=B*H
  res=L.price(ac,bg,rr);assert res;tr=res['tr'];val=res['value'];wt=lambda t:ac*t[0]+bg*t[1]+rr*t[2]
  numerator=wt(anchor)-val+mu*(B-anchor[0]);assert numerator>=0
  rad=Fraction(numerator,500000*B*H);up=score(anchor,Q,B,n)*exp(float(rad))
  if up<upper:upper=up;tight=(anchor,H,mu,numerator,rad.denominator)
  if numerator==0:proof=True
  if not mu:zero.append(dict(H=H,returned=tr,over_budget=tr[0]-B))
  trace.append((H,mu,tr[0],tr[1],tr[2]));add(tr,res['word'])
  return res
 for j in range(6):
  anchor=best;H=Q+anchor[1]
  if H<=0 or H in hseen:break
  hseen.add(H);z=evalprice(anchor,H,0)
  if z['tr'][0]>B and not bracketed:
   bracketed=True;lo=0;hi=500000*H;left=64
   while left:
    r=evalprice(anchor,H,hi);left-=1
    if r['tr'][0]<=B:break
    lo=hi;hi*=2
   if r['tr'][0]<=B:
    while hi-lo>1 and left:
     mid=(hi+lo)//2;r=evalprice(anchor,H,mid);left-=1
     if r['tr'][0]<=B:hi=mid
     else:lo=mid
  if best==anchor:break
 # A final exact all-edge tangent price (raw central event transitions NOT Pareto-pruned).
 # Use own true slope, and the already-tried best nonnegative extra fee when it was stronger.
 H=Q+best[1];mu=tight[2] if tight and tight[1]==H else 0
 ac=500000*H+mu;bg=-500000*B;rr=B*H;z=L.price(ac,bg,rr,arc=True);deficit=ac*best[0]+bg*best[1]+rr*best[2]+mu*(B-best[0])
 no_better={e for e in sat if z['arc'][e]>=deficit}
 strictly_below={e for e in sat if z['arc'][e]>deficit}
 rad=Fraction(deficit-z['value'],500000*B*H);assert rad>=0
 if rad==0:proof=True
 upper=min(upper,score(best,Q,B,n)*exp(float(rad)))
 actual=L.decompose(word);src=L.decompose(root);pEdges=set(zip(word,word[1:]));dmask=sum(a!=b for a,b in zip(actual[0],src[0]));new=len(pEdges-parent_arcs)
 base.update(dict(best_actual_C_Gm_Rm=best,best_actual_original_score=score(best,Q,B,n),certified_conditional_global_optimum=proof,conditional_score_upper_approx=upper,remaining_original_score_gap_approx=max(0,upper-score(best,Q,B,n)),dual_gap_numerator_at_final_anchor=rad.numerator,dual_gap_denominator_at_final_anchor=rad.denominator,
  exact_linear_price_calls=len(trace),unbudgeted_owned_tangent_steps=zero,min_fee_dual_price_at_final=mu,strictly_ruled_out_hard_feasible_arcs_for_matching_incumbent=len(strictly_below),hard_feasible_arcs_cannot_strictly_beat_it_by_this_upper_bound=len(no_better),new_hard_feasible_arcs_passing_strict_tangent_cut=len((sat-parent_arcs)-strictly_below),different_cohort_bits_vs_seed=sum((a^b).bit_count() for a,b in zip(actual[0],src[0])),different_cohort_masks_vs_seed=dmask,different_directed_adjacencies_vs_seed=new,winner_sha256=sha256(','.join(map(str,word)).encode()).hexdigest(),winner=word))
 return base
def case(fn,sha):
 n,L,B,O,p,q,Q,S,R,E,w,check=parse(ROOT/'field-owned'/'raw'/fn);assert check==sha
 parent=source_seed(w,E,O,p);A=Language(w,E,O,p,q,L,S,R,make_tiles(parent,10));res=study(A,parent,B,Q)
 return dict(file=fn,input_sha=sha,scope='conditional simple root; not a strong or matched-time score comparison',parent_sha256=sha256(','.join(map(str,parent)).encode()).hexdigest(),**res)
if __name__=='__main__':print(json.dumps([case('wide-dag-0.in','15eb59658cbe94b5712b7108a821d295f999c01fe44a618959bdddb7a7b8493e'),case('narrow-zip-0.in','8c726dfff5ae6cfa1cba13f468503cf2530ddc9304fcc3886d6f16edd512b6b5')],indent=2))
