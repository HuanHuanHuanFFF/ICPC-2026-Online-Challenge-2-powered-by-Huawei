"""Post hoc diagnostic of the same frozen width-10 language; no new sources/roots.
Exact upper via full incumbent's genuine log tangent; tests whether gains require neighboring
mask changes, not merely the addition of independent single turns. Separately audit all hard arcs.
"""
from owned_gap_oracle import *
def maxfee(L):
 dp={0:0}
 for layer in L.raw:
  nxt={}
  for (a,b),xs in layer.items():
   if a not in dp:continue
   n=dp[a]+max(t.c for t in xs)
   if b not in nxt or n>nxt[b]:nxt[b]=n
  dp=nxt
 return dp[0]
def check(record):
 fn=record['file'];n,L0,B,O,p,q,Q,S,R,E,w,check=parse(ROOT/'field-owned'/'raw'/fn);assert check==record['input_sha']
 seed=source_seed(w,E,O,p);L=Language(w,E,O,p,q,L0,S,R,make_tiles(seed,10));pi=tuple(record['winner']);tr=L.original(pi);assert tr==tuple(record['best_actual_C_Gm_Rm'])
 mm=L.decompose(pi)[0];orig=L.decompose(seed)[0];init=[0]+list(orig)+[0];H=Q+tr[1];mu=record['min_fee_dual_price_at_final'];ac=500000*H+mu;bg=-500000*B;rr=B*H
 f=L.price(1,0,0,arc=True);e=L.price(ac,bg,rr,arc=True);hard={a for a,c in f['arc'].items() if c<=B};wp=set(zip(pi,pi[1:]));Epi=ac*tr[0]+bg*tr[1]+rr*tr[2];trace_cut=Epi+mu*(B-tr[0]);can={a for a in hard if e['arc'][a]<=trace_cut}
 assert wp<=can<=hard
 res=dict(file=fn,B=B,min_C=f['value'],max_C=maxfee(L),all_words_within_B=maxfee(L)<=B,hard_feasible_arc_set_exactly_winner_edges=hard==wp,tangent_upper_plus_hard_arc_set_exactly_winner_edges=can==wp,exact_unique_conditional_feasible_order=hard==wp,exact_unique_conditional_score_maximizer=can==wp,all_geometry_arc_count=len(f['arc']),hard_edges=len(hard),arcs_not_strictly_ruled_out_against_incumbent=len(can),winner_edges=len(wp))
 changed=[i for i,(a,b) in enumerate(zip(orig,mm)) if a!=b];runs=[]
 for i in changed:
  if not runs or i!=runs[-1][-1]+1:runs.append([])
  runs[-1].append(i)
 res['changes_in_neighboring_mask_runs']=runs
 suites=[('freeze_all_transfers',lambda h,a,b: a==init[h] and b==init[h+1]),('never_change_two_neighboring_transfers',lambda h,a,b: not(a!=init[h] and b!=init[h+1]))];ans=[]
 for name,restrict in suites:
  r=L.price(ac,bg,rr,restrict);base=L.price(1,0,0,restrict);rad=Fraction(trace_cut-r['value'],500000*B*H)
  limit=score(tr,Q,B,n)*exp(float(rad));cand=[(L.original(seed),seed),(base['tr'],base['word']),(r['tr'],r['word'])];cand=[x for x in cand if x[0][0]<=B]
  best,ph=cand[0]
  for u,pu in cand[1:]:
   if cmp_score(u,best,Q,B)>0:best,ph=u,pu
  certified=False;saw=set()
  for _ in range(4):
   hh=Q+best[1]
   if hh in saw:break
   saw.add(hh);x=L.price(500000*hh,-500000*B,B*hh,restrict);bb=best;ev=500000*hh*bb[0]-500000*B*bb[1]+B*hh*bb[2]
   if x['value']==ev:certified=True;break
   if x['tr'][0]<=B and cmp_score(x['tr'],best,Q,B)>0:best,ph=x['tr'],x['word']
   else:break
  ans.append(dict(domain=name,tangent_upper_at_full_winner_approx=limit,primal_actual_score=score(best,Q,B,n),actual_C_Gm_Rm=best,own_tangent_exact=certified,upper_is_strictly_worse_than_full=(rad<0),rigorous_log_upper_minus_full_numerator=rad.numerator,rigorous_log_upper_minus_full_denominator=rad.denominator,full_winner_score_minus_witness=score(tr,Q,B,n)-score(best,Q,B,n)))
 res['nested_domains']=ans;return res
if __name__=='__main__':print(json.dumps([check(r) for r in json.loads((Path(__file__).parent/'native-owned-gap.json').read_text())],indent=2))
