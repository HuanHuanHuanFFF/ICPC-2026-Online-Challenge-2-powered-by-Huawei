from order_monge import *
from itertools import permutations,combinations
from collections import Counter
from random import Random
from rank_tariff import truepair
from fractions import Fraction as F
import json
def flagtwo(V,a):
 A=list(range(a));B=list(range(a,len(V)));d=lambda i,j:arrowsFromV_i(V,i,j)
 return all(d(A[i],B[j])<=d(A[i+1],B[j-1])for i in range(len(A)-1)for j in range(1,len(B)))
def main():
 r=Random(283141);ct=Counter();witness=None
 for k in range(128):
  n=r.randrange(3,8);p=r.uniform(.13,.65);E=[e for e in combinations(range(n),2)if r.random()<p];V=[(r.randrange(13),r.randrange(1,16))for i in range(n)]
  if k%3==0:V=[(2+i*2,1+i*3)for i in range(n)]
  W=[(r.randrange(i+1)if r.random()<.5 else 0,r.randrange(i,n)if r.random()<.5 else n-1)for i in range(n)];s,a=recognize(V,E,W);ct[s]+=1
  if s!='exact-monge':continue
  T=a['table'];allp=list(permutations(range(n)));base=[pi for pi in allp if all(pi.index(i)<pi.index(j)for i,j in E)];ref=base[0];val=lambda pi:sum(T[x][i]for i,x in enumerate(pi));off=truepair(ref,V)-val(ref);assert all(truepair(pi,V)==off+val(pi)for pi in base)
  for zz in range(3):
   X=W[:]
   if zz:
    for u in r.sample(range(n),r.randrange(1,min(4,n)+1)):
     lo,hi=X[u];t=r.randint(lo,hi);X[u]=(t,t)
   prop=propagated(n,E,X);match=[];legal=[]
   if prop:
    a,Q=prop
    fit=lambda pi:all(a[u][0]<=i<=a[u][1]for i,u in enumerate(pi))
    match=[pi for pi in allp if fit(pi)];legal=[pi for pi in base if fit(pi)]
   assert bool(match)==bool(legal)
   if legal:
    m=min(val(pi)for pi in match);z=min(truepair(pi,V)for pi in legal);assert m+off==z
    selected=next(pi for pi in match if val(pi)==m);xx,steps=uncross(selected,E);assert tuple(xx)in legal and val(xx)==m
    ct['nonempty_pinned_matching_prices']+=1;ct['actual_uncross_swaps']+=len(steps)
   ct['subwindow_domains']+=1;ct['raw_all_permutation_matchings_examined']+=len(match)
 for rep in range(110):
  n=r.randrange(3,8);a=r.randrange(1,n);V=[(r.randrange(16),r.randrange(1,19))for _ in range(n)];E=[(i,i+1)for i in range(n-1)if i!=a-1];res,detail=recognize(V,E,[(0,n-1)]*n,True);ct['two_chain_anti_diagonal_checks']+=1
  assert (res=='exact-monge')==flagtwo(V,a)
  if not flagtwo(V,a)and(witness is None or n<witness['n']):witness=dict(n=n,a=a,V=V,disagrees=detail)
 z=dict(counts=dict(ct),small_nonmonge_even_though_width_two_currency_separable=witness);Path('monge-small.json').write_text(json.dumps(z,indent=1)+'\n');print(ct,witness)
if __name__=='__main__':main()
