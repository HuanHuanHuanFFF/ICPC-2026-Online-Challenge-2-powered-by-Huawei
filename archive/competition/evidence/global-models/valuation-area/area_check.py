from area_rank import *
from itertools import permutations,combinations
from collections import Counter
from random import Random
from pathlib import Path
from math import sqrt
import json,sys
ROOT=Path(__file__).resolve().parents[2]
def frac(f):return [f.numerator,f.denominator]
def tiny():
 r=Random(614915);stats=Counter()
 for rep in range(105):
  n=8 if rep>=103 else r.randrange(2,7);V=[(r.randrange(19),r.randrange(1,17))for _ in range(n)]
  if rep%4==0:
   A,B=r.randrange(5),r.randrange(5);ix=[r.randrange(5)for _ in range(n)];V=[(A*j+7,B*j+8)for j in ix]
  F=Gauge(V);pi0=tuple(range(n));N=0;stats['instances']+=1;freq=Counter();square=0;orth=Counter();lp=Counter();Cmin=None;Cmax=None;raw=list(permutations(range(n)));alt=[[r.randrange(-14,13)for t in range(n)]for i in range(n)];plus,minus=0,0
  for pi in raw:
   N+=1;c=F.bill(pi);d=Fraction(c)-F.value(pi);assert d==F.err(pi);freq[d]+=1;square+=d*d;z=Fraction(sum(alt[u][t]for t,u in enumerate(pi)));delta=d-z
   for power in (1,2,3):lp['best',power]+=abs(d)**power;lp['cand',power]+=abs(delta)**power
   for t,u in enumerate(pi):orth[u,t]+=d
  assert max(freq)==F.E==-min(freq) and Fraction(square,N)==F.rms2 and not any(orth.values())
  assert all(lp['best',p]<=lp['cand',p]for p in (1,2,3));assert all(x==0 for x in [F.E])==all(det((V[i][0]-V[0][0],V[i][1]-V[0][1]),(V[j][0]-V[0][0],V[j][1]-V[0][1]))==0 for i,j in combinations(range(n),2))
  for x in rotations(F.maxword):
   assert F.err(x)==F.E and F.err(x[::-1])==-F.E
  stats['native_permutations']+=N;stats['zero_area_fixtures']+=F.E==0;stats['tested_even_losses']+=3
 return dict(stats)
def four():
 # All entries are integer counts. Verify every feature independently, including the sign of all pair coefficients.
 E=list(combinations(range(4),2));phi=Counter();pos=Counter();ar=Counter();mass=Counter();A,H,up=four_opt()
 for p,lam in TRADE.items():
  v=tuple(map(int,p));cur={q:i for i,q in enumerate(v)};mass[lam>0]+=abs(lam)
  for i,j in E:phi[i,j]+=lam*(cur[i]<cur[j])
  for i,u in enumerate(v):pos[u,i]+=lam
  for i,j in zip(v,v[1:]):ar[i,j]+=lam
 assert {(i,j):z for (i,j),z in phi.items()if z}=={(0,1):1,(0,2):-1,(1,2):1}
 assert mass[True]==mass[False]==9 and not any(pos.values())and not any(ar.values())and max(map(abs,up))==1
 return dict(positive_mass=9,negative_mass=9,physical_sequences=len(TRADE),pair_signed_contrast={'01':1,'02':-1,'12':1},all_16_seat_marginals_cancel=True,all_12_directed_adjacency_marginals_cancel=True,normalized_skew_best_error=[1,6],upper_normalized_signed_errors_times_6=up)
def macro():
 h=125;V=[(50000,5000),(25000,9999),(0,1),(25000,5000)];o=[v[0]for v in V for _ in range(h)];p=[v[1]for v in V for _ in range(h)];n=len(o);q=[1]*n;L0=1;true={};P=Counter();H=Counter();cons=Counter()
 for w in permutations(range(4)):
  seq=tuple(i*h+j for i in w for j in range(h));c=0;L=L0
  for u in seq:c+=L*p[u]+q[u]*o[u];L+=o[u]
  K=''.join(map(str,w));true[K]=c;lam=TRADE.get(K,0)
  for t,u in enumerate(seq):P[u,t]+=lam
  for z in zip(seq,seq[1:]):H[z]+=lam
 assert max(o)<=50000 and max(p)<=10000 and min(p)>=1;Dy=4999;Dx=25000;z=3*Dx*Dy*h*h
 assert sum(TRADE.get(k,0)*v for k,v in true.items())==z and not any(P.values())and not any(H.values())
 B=max(true.values());e=Fraction(z,18)
 return dict(n=n,genuine_chain_DAG_arrows=4*(h-1),all_dates_full=True,synthetic=True,h=h,macro_orders_replayed=24,macro_vector_types=V,all_24_feasible_at_same_B=B,min_macro_invoice=min(true.values()),sharp_within_24_directed_local_error=frac(e),corresponding_uniform_log_scale=float(e/B),both_distributions_equal_all_native_label_seat_and_directed_edge_marginals=True,positive_ensemble_mean=frac(Fraction(sum(TRADE.get(k,0)*v for k,v in true.items()if TRADE.get(k,0)>0),9)),negative_ensemble_mean=frac(Fraction(-sum(TRADE.get(k,0)*v for k,v in true.items()if TRADE.get(k,0)<0),9)),raw_24_invoices=true,scope='all 24 whole-macro words obey the original arrows and budget. Other interleavings may be feasible. Full problem inherits the lower bound only, not a sharp global upper. No original adjacency score loss asserted.')
def ordinary():
 sys.path.insert(0,str(ROOT));sys.path.insert(0,str(ROOT/'after-0925/adjacent-gap-frontier'))
 from owned_field import parse
 from gap_language import source_seed
 out=[]
 for name in ['wide-dag-0.in','narrow-zip-0.in']:
  n,L,B,O,p,q,Q,G,R,E,w,sha=parse(ROOT/'field-owned/raw'/name);pi=source_seed(w,E,O,p);ans=[]
  for label,items in [('all original labels',pi),('fixed original weak root 0-based even physical seats free',pi[::2])]:
   V=[(O[u],p[u])for u in items];F=Gauge(V);base=tuple(range(len(V)));assert F.decomp(base)==F.bill(base) and F.decomp(F.maxword)==F.bill(F.maxword)
   ans.append(dict(scope=label,m=len(items),raw_points_collinear=(F.E==0),best_uniform_original_fee_error=frac(F.E),best_uniform_error_over_original_B=float(F.E/B),best_RMS_fee_error_sq=frac(F.rms2),best_RMS_error_over_B=sqrt(float(F.rms2))/B,actual_center_tariff_error_in_this_weak_order=frac(F.err(base)),max_possible_all_permutations_not_claimed_legal=True))
  out.append(dict(file=name,n=n,input_sha=sha,B=B,source='no new root or solver, input vector arithmetic only; original dates/DAG/B can remove the extremal words',slices=ans))
 return out
if __name__=='__main__':
 out=dict(tiny=tiny(),four=four(),native500=macro(),ordinary_input_geometry_only=ordinary());Path('area-audit.json').write_text(json.dumps(out,indent=1)+'\n');print(out['tiny']);print(out['four']);print({k:v for k,v in out['native500'].items()if k!='raw_24_invoices'});print(out['ordinary_input_geometry_only'])
