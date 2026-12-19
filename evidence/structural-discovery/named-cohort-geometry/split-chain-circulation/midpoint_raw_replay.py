import io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
 import independent_raw as X
from fractions import Fraction as F
from pathlib import Path
from bisect import bisect_right
from math import comb
import json,sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from type_cactus import cmp_score
Z=json.loads(Path('midpoint-exact.json').read_text());U=X.Z['mid_upper_example'];P=U['primal_dual'];T=set(P['selected']);k=X.k;M=Z['same_arithmetic_midpoint'];a=U['tangent_anchor'];b=X.Z['mid_best']['tr'];h=X.Q+a[1];hB=X.Q+b[1];ac,mg,ar=P['prices'];assert h<=hB
# For this instance log(h/hB) <= -(z+z^3/3+...+z^23/23)*2.
z=F(hB-h,h+hB);logup=-2*sum(z**i/i for i in range(1,24,2));budget=F(sum(x*y for x,y in zip(P['prices'],a)))+U['mu']*(M-a[0])+500000*M*h*(logup-F(a[0]-b[0],M)-F(a[2]-b[2],500000));theta=budget.__floor__()-P['value'];assert theta==Z['item_rent_floor_cut']
phi=P['node_potential'];weights=[]
for i,(ai,bi)in enumerate(X.pairs):
 v=phi[1+X.Al.index(X.p[ai])]-phi[2+X.NA+X.Bl.index(X.p[bi])]+ac*(X.h*X.p[X.marker]+(X.O[X.marker]-X.rho*X.p[X.marker])*X.p[bi])-mg*X.g[i]+ar*X.d[i]
 weights.append(-v if i in T else v)
assert weights==Z['residual_item_rents']
def items(indices):
 out=[[(0,())]]
 for i in indices:
  if weights[i]>theta:continue
  nxt=[[]for _ in range(len(out)+1)]
  for size,row in enumerate(out):
   for cost,S in row:
    nxt[size].append((cost,S))
    if cost+weights[i]<=theta:nxt[size+1].append((cost+weights[i],S+(i,)))
  out=nxt
 return [sorted(z)for z in out]
take=items(i for i in range(k)if i not in T);drop=items(sorted(T));best=None;count=equal=0
for size in range(min(len(take),len(drop))):
 keys=[w for w,S in drop[size]]
 for cost,A in take[size]:
  for _,D in drop[size][:bisect_right(keys,theta-cost)]:
   count+=1;subset=T.difference(D).union(A);whole=[z for i,(u,v)in enumerate(X.pairs)if i not in subset for z in(u,v)]
   Hi=sorted((X.pairs[i][0]for i in subset),key=lambda u:(-X.p[u],u))
   Lo=sorted((X.pairs[i][1]for i in subset),key=lambda u:(X.p[u],u))
   word=whole+Hi+[X.marker]+Lo+[X.tail];_,tr=X.sched(word)
   if tr[0]>M:continue
   v=1 if best is None else cmp_score(tr,best,X.Q,M)
   if v>0:best=tr;equal=0;win=subset
   if v>=0:equal+=1
assert count==Z['stats']['right_volume_masks'] and best==tuple(Z['certified_best'])and win==set(Z['selected'])and equal==Z['num_equal_optimal_split_subsets']
print(json.dumps(dict(independent_method='disjoint positive/negative flip lists by volume, atanh upper upper including 23rd power, every candidate screened from full physical 500-job word (not subset formula), saved old potentials only',full_500_words_independently_repriced=count,winner=best,num_best_split_subsets=equal,midpoint_true_global_score=X.score(best,M),slack=M-best[0],self_and_gain_baseline_ranked=False),indent=2))
