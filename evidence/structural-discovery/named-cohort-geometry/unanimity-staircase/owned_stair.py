from staircase import *
from hashlib import sha256
from math import exp
from fractions import Fraction
import json
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT));sys.path.insert(0,str(ROOT/'after-0925'/'adjacent-gap-frontier'))
from owned_field import parse
from gap_language import Language,make_tiles,source_seed
from type_cactus import cmp_score
def sc(v,Q,B,n):return 100*(Q+v[1])/(Q+100000*(n-1))*exp(-v[0]/B-v[2]/500000)
def case(rec):
 n,L,B,O,p,q,Q,S,R,E,w,sha=parse(ROOT/'field-owned'/'raw'/rec['file']);assert sha==rec['input_sha'];a=source_seed(w,E,O,p);b=tuple(rec['winner']);assert sha256(','.join(map(str,a)).encode()).hexdigest()==rec['parent_sha256']
 H=Stair(a,b);u,st,steps,rows=H.predicted();K=H.K;rr,ss,maxI,maxS=extremal(n,K);assert st<=maxS and u<=maxI
 assert all(H.pred[v]>>x&1 for x,v in E)
 gH=H.x;gV=H.y;v0=dict(file=rec['file'],native_sha256=sha,n=n,Kendall=K,parent_footrule=sum(abs(gH[v]-gV[v])for v in a),agreement_room_size_hist=dict(Counter(map(len,H.blocks))),ideal_upper_no_raw_dates=u,prefix_last_upper_no_raw_dates=st,physical_transition_upper_no_raw_dates=steps,geometric_possible_arcs_no_raw_dates=len(rows),K_only_max_possible_ideals=str(maxI),K_only_max_possible_prefix_last=str(maxS))
 if st>130000 or steps>500000:v0['gate']='predeclared full gate skip';return v0
 args=w,E,O,p,q,L,S,R;A0=physical(a,*args);B0=physical(b,*args);parents={e for x in (a,b) for e in zip(x,x[1:])};old=Language(w,E,O,p,q,L,S,R,make_tiles(a,10));tile=old.price(1,0,0,arc=True)['arc'];oldhard={e for e,c in tile.items()if c<=B};out=[]
 for name,ww in [('tightest_parent_seat_rectangle',[(max(l,min(gH[z],gV[z])),min(r,max(gH[z],gV[z])))for z,(l,r) in enumerate(w)]),('raw_native_dates_only',w)]:
  F=NativeHull(H,ww,O,p,q,L,S,R);assert F.num_states-1<=st and F.num_physical_transitions<=steps
  floor=F.price((1,0,0));ceil=-F.price((-1,0,0),False)['value'];hard={e for e,z in floor['arc'].items() if z<=B}
  best,word=(A0,a) if cmp_score(A0,B0,Q,B)>0 else (B0,b);seen=set();logs=[];tight=None;upper=None
  for _ in range(6):
   t=Q+best[1]
   if t<=0 or t in seen:break
   seen.add(t);wt=(500000*t,-500000*B,B*t);rr0=F.price(wt,True);pi=rr0['word'];tr=physical(pi,*args);assert tr is not None and sum(x*y for x,y in zip(wt,tr))==rr0['value'];anchor=tuple(best);ev=sum(x*y for x,y in zip(wt,anchor));rad=Fraction(ev-rr0['value'],500000*B*t);assert rad>=0
   up=sc(anchor,Q,B,n)*exp(float(rad));logs.append(dict(anchor=anchor,returned=tr,rational_log_gap=[rad.numerator,rad.denominator]));upper=up if upper is None else min(upper,up)
   equiv={e for e in hard if rr0['arc'][e]<=ev}
   if not rad:tight=dict(tangent_zero=True,tangent_valid_arcs_after_hard=len(equiv),unique_if_arcset_is_winner=equiv==set(zip(word,word[1:])))
   if tr[0]<=B and cmp_score(tr,best,Q,B)>0:best,word=tr,pi
   else:break
  pos={v:k for k,v in enumerate(word)}
  assert all(pos[u]<pos[v] for v in a for u in bits(H.pred[v]))
  assert best[0]<=B and set(zip(word,word[1:]))<=hard and physical(word,ww,E,O,p,q,L,S,R)==best
  out.append(dict(domain=name,native_full_schedule_count=str(F.count()),true_prefix_last_nodes=F.num_states-1,true_physical_transitions=F.num_physical_transitions,calendar_gate_counts=F.stats,objective_scope='exact original within prescribed consensus only',true_C_min=floor['value'],true_C_max=ceil,B=B,all_geometry_within_B=ceil<=B,geometric_physical_arcs=len(floor['arc']),hard_physical_arcs=len(hard),hard_arcs_absent_both_parents=len(hard-parents),hard_arcs_absent_old_fixed_tiles=len(hard-oldhard),true_parent_scores=[sc(A0,Q,B,n),sc(B0,Q,B,n)],true_winner_tr=best,score=sc(best,Q,B,n),score_upper_approx=upper,certificate=tight,price_iterations=logs,old_fixed_tile_contains_this_winner=old.decompose(word)is not None,num_winner_new_arcs_beyond_both_parents=len(set(zip(word,word[1:]))-parents),num_winner_new_arcs_beyond_old_fixed_tile_hard_domain=len(set(zip(word,word[1:]))-oldhard),winner_id=sha256(','.join(map(str,word)).encode()).hexdigest(),winner=word))
 v0['domains']=out;return v0
if __name__=='__main__':print(json.dumps([case(r)for r in json.loads((ROOT/'after-0925/adjacent-gap-frontier/native-owned-gap.json').read_text())],indent=2))
