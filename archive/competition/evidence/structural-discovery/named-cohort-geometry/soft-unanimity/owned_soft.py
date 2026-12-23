from soft import *
from staircase import NativeHull
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT));sys.path.insert(0,str(ROOT/'after-0925/adjacent-gap-frontier'))
from owned_field import parse
from gap_language import source_seed
from type_cactus import cmp_score
from fractions import Fraction
from math import exp
from time import process_time
from hashlib import sha256
import json
def sc(q,B,n,t):return 100*(q+t[1])/(q+100000*(n-1))*exp(-t[0]/B-t[2]/500000)
def one(rec,old):
 n,L,B,O,p,q,Q,G,R,E,w,sha=parse(ROOT/'field-owned/raw'/rec['file']);assert sha==rec['input_sha']==old['native_sha256'];p0=source_seed(w,E,O,p);p1=tuple(rec['winner']);H=Stair(p0,p1);Z0=NativeHull(H,w,O,p,q,L,G,R);ar0={e for e,c in Z0.price((1,0,0))['arc'].items()if c<=B}
 msk0,_=H.stats(H.full);mask1,cover=single_extra(H);a=old['domains'][1];w0=tuple(a['winner']);base=tuple(a['true_winner_tr']);s0=a['score'];assert physical(w0,w,E,O,p,q,L,G,R)==base
 ret=dict(file=rec['file'],sha=sha,n=n,B=B,inherited_zero_debt_score=s0,unordered_pair_disagreements_in_parents=H.K,old_abstract_ideal_masks=msk0,extra_abstract_cut_one_masks=mask1,covers=len(cover),trials=[]);pa={(u,v)for z in (p0,p1)for u,v in zip(z,z[1:])}
 for budget in (1,2):
  ts=process_time();c=dict(k=budget);ret['trials'].append(c)
  try:F=SoftHull(H,w,E,O,p,q,L,G,R,budget)
  except FrontierLimit as ex:c['skip']=str(ex);continue
  c['python_frontier_cpu_seconds']=process_time()-ts;hist=F.histogram();low=F.price((1,0,0));hi=-F.price((-1,0,0),False)['value'];ar={e for e,v in low['arc'].items()if v<=B};hard_single=(len(ar)==n-1 and ar==set(zip(w0,w0[1:])))
  assert hist.get(0,0)==int(a['native_full_schedule_count'])and ar0<=ar and not violations(w0,H)
  best,word=base,w0;tang=[];upper=None;exact=False;unique=False;reason=None;seen=set()
  if hard_single:exact=True;unique=True;reason='all hard-feasible contacts form inherited single Hamilton word';upper=sc(Q,B,n,best)
  else:
   for j in range(6):
    Hq=Q+best[1]
    if Hq<=0 or Hq in seen:break
    seen.add(Hq);wt=(500000*Hq,-500000*B,B*Hq);z=F.price(wt);tr=physical(z['word'],w,E,O,p,q,L,G,R);assert sum(x*y for x,y in zip(wt,tr))==z['value']
    anchor=best;ev=sum(x*y for x,y in zip(wt,best));gap=Fraction(ev-z['value'],500000*B*Hq);assert gap>=0;bound=sc(Q,B,n,best)*exp(float(gap));upper=bound if upper is None else min(upper,bound)
    tang.append(dict(anchor=best,raw_tr=tr,gap_num=gap.numerator,gap_den=gap.denominator))
    if not gap:
     exact=True;result=set(zip(word,word[1:]));unique={e for e in ar if z['arc'][e]==ev}==result;reason='raw score tangent exact with all native hard contacts';break
    if tr[0]<=B and cmp_score(tr,best,Q,B)>0:best=tr;word=z['word']
    else:break
  br=violations(word,H);deleted=deletion_boundaries(H,word);assert len(br)<=budget and len(deleted)<=len(br);pos={u:i for i,u in enumerate(word)}
  tail={}
  if len(br)==1:
   u,v=br[0];a1,b1,l,r=nearest(H,word,(u,v),w);rr0=[]
   for t in range(l,r+1):
    rep=repair(word,a1,b1,t);z=physical(rep,w,E,O,p,q,L,G,R);assert z and not violations(rep,H);rr0.append((t,z))
   feas=[(t,z)for t,z in rr0 if z[0]<=B];tail=dict(geometric_kendall_distance_to_zero_hull=b1-a1,abstract_nearest_count=b1-a1,calendar_nearest_t_bounds=[l,r],true_budget_nearest_count=len(feas),all_minimum_retractions_force_contact=[u,v],best_nearest_score=max([sc(Q,B,n,z)for t,z in feas],default=None))
  c.update(original_schedule_count_by_exact_spend={str(k):str(z)for k,z in hist.items()},nodes=F.num_states,physical_steps=F.native_edges,mask_count=F.num_masks,peak_rows=F.peak_layer,raw_Cmin=low['value'],raw_Cmax=hi,all_within_B=hi<=B,geometry_directed_contacts=len(low['arc']),hard_contacts=len(ar),hard_contacts_new_vs_zero=len(ar-ar0),hard_contacts_missing_both_parents=len(ar-pa),raw_witness=best,score=sc(Q,B,n,best),upper=upper,global_within_soft_domain=exact,unique_whole_word=unique,certificate_method=reason,tangent_logs=tang,winner=word,old_comparisons_broken_0based=br,num_winner_arcs_absent_old_zero=len(set(zip(word,word[1:]))-ar0),num_winner_arcs_absent_both_parents=len(set(zip(word,word[1:]))-pa),old_prefix_cuts_erased=deleted,physical_span_of_each_broken_comparison=[pos[u]-pos[v]for u,v in br],nearest_single=tail)
  print(rec['file'],budget,c['nodes'],c['original_schedule_count_by_exact_spend'],c['score'],c['global_within_soft_domain'],c['hard_contacts_new_vs_zero'],br,flush=True)
 return ret
if __name__=='__main__':
 a=json.loads((ROOT/'after-0925/adjacent-gap-frontier/native-owned-gap.json').read_text());b=json.loads((ROOT/'after-0925/unanimity-staircase/native-owned-stairs.json').read_text());ret=[one(x,y)for x,y in zip(a,b)];Path('owned-soft.json').write_text(json.dumps(ret,indent=1)+'\n')
