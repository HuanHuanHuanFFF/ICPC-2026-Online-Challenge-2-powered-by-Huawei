#!/usr/bin/env python3
"""Independent native erasure/lag ledger witness oracle. Small literal perms only; no contest submission."""
from itertools import permutations
from fractions import Fraction
from pathlib import Path
import json, math, argparse
W=Path(__file__).resolve().parent
def loss(pos,L):return sum(pos[i+d]-pos[i]!=d for d in L for i in range(len(pos)-d))
def tiny(limit=8):
 adjcharts=words=onecodes=allfull=0;twoaliases=0
 for n in range(3,limit+1):
  ps=list(permutations(range(n)))
  for h in range(1,n):
   q,r=divmod(n,h);target=math.factorial(r)*math.factorial(h-r)
   cnt=sum(loss(p,[h])==0 for p in ps);assert cnt==target;onecodes+=1
  for h in range(1,(n-1)//2+1):
   for k in range(2,n-2*h+2):
    ds=range(h,h+k);ys=[(p,loss(p,ds))for p in ps[1:]];assert min(x[1]for x in ys)==k
    adjcharts+=1;words+=len(ys)
    if k==2:
     expect={(n-1,)+tuple(range(n-1)),tuple(range(1,n))+(0,)};observed={p for p,d in ys if d==2}
     assert expect==observed;twoaliases+=len(observed)
  allfull+=len(ps)
 return {'n_max':limit,'physical_permutations_distinct_across_sizes':allfull,'nonidentity_words_times_consecutive_chart':words,'single_lag_charts':onecodes,'k_consecutive_charts':adjcharts,'genuine_two_loss_aliases':twoaliases}
def alias500():
 n=500;h=166;root=tuple(range(n));shift=(n-1,)+tuple(range(n-1));H=[h,h+1]
 loss0=loss(shift,H);assert loss0==2
 O=[50000]+[0]*(n-1);p=[1]+[10000]*(n-1)
 def fullfee(dst):
  old=1;fee=0
  for i in sorted(range(n),key=dst.__getitem__):fee+=old*p[i]+O[i];old+=O[i]
  return fee
 cap=fullfee(root);win=fullfee(shift);assert cap-win==249500000000
 return dict(n=n,lag=[h,h+1],shared=2*n-2*h-1-loss0,total=2*n-2*h-1,root_C=cap,shift_C=win,budget=cap,saving=cap-win,native_score_gain=100*(math.exp(-win/cap)-math.exp(-1)),settings='L0=1; q=1; Qi=100 and adjacent S=100, R=0; all windows free, no DAG. Each score is 100*exp(-C/B).')
def equalmean():
 O=[1,0,1,0]
 def compute(word):
  n=4;return n+sum(O)+sum(O[i]*(n-1-j)for j,i in enumerate(word))
 same=[compute(x)for x in ([0,1,2,3],[1,0,3,2])]
 flip=[compute(x)for x in ([0,1,3,2],[1,0,2,3])]
 assert set(same)=={8,10} and flip==[9,9]
 return dict(h=2,n=4,root_level_bags=[[0,1],[2,3]],all_payments=dict(aligned=same,crossed=flip),mean=9,affordable_at_8=[sum(v<=8 for v in a)for a in (same,flip)],affordable_at_9=[sum(v<=9 for v in a)for a in (same,flip)])
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--save',action='store_true');p.add_argument('--n8',action='store_true');a=p.parse_args();o=dict(post_reset=True,small_literal=tiny(8 if a.n8 else 7),small_equal_mean=equalmean(),large_exact_constructed=alias500());t=json.dumps(o,indent=2)+'\n';print(t,end='')
 if a.save:(W/'lag-erasure-rechecked.json').write_text(t)
