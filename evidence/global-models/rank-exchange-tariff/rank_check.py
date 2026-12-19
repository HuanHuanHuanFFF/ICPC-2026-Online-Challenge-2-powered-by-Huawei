from rank_tariff import *
from collections import Counter
from itertools import permutations,combinations
from random import Random
from pathlib import Path
from fractions import Fraction as F
import json
def literal_fit(n,orders,value):
 # Integer elimination on the actual matrix with a separate variable for every
 # identity/physical-position pair (not rank swap variables).
 basis={}
 for p in orders:
  row=[0]*(n*n+1)
  for t,x in enumerate(p):row[n*x+t]=1
  row[-1]=value(p)
  for j in sorted(basis):
   if not row[j]:continue
   b=basis[j];c=row[j];d=b[j];g=gcd(abs(c),abs(d));c//=g;d//=g;row=[d*w-c*z for w,z in zip(row,b)]
   g=0
   for z in row:g=gcd(g,abs(z))
   if g>1:row=[z//g for z in row]
  j=next((i for i,x in enumerate(row)if x),None)
  if j is not None:
   if j==n*n:return False
   basis[j]=row
 return True
def core(r):
 c=Counter()
 for it in range(184):
  n=r.randint(3,7);pr=r.uniform(.08,.80);ed=[p for p in combinations(range(n),2)if r.random()<pr];V=[(r.randrange(22),r.randrange(1,29))for j in range(n)]
  if it%4==0:V=[(15+3*j,4+2*j)for j in range(n)]
  if it%5==0:
   # arbitrary signed order interactions; not relying on determinant-specific tests
   D={e:r.randrange(-15,18)for e in combinations(range(n),2)}
   def f(pi):
    pp={v:j for j,v in enumerate(pi)};return sum(x for(i,j),x in D.items()if pp[i]<pp[j])
  else:
   D=arrowsFromV(V)
   def f(pi):return truepair(pi,V)
  T=RankTariff(n,ed,D);g,tri,w=triangle_gcd(n,ed,D);assert g==T.g
  words=list(alltop(n,ed));cache=set(words);reach=set();h=0;co=f(words[0])-T.val(words[0])
  for pi in words:
   h=gcd(h,abs(f(pi)-T.val(pi)-co))
   for t in range(n-1):
    v=list(pi);v[t],v[t+1]=v[t+1],v[t];v=tuple(v)
    if v in cache:reach.add((t,*sorted((pi[t],pi[t+1]))))
  ref={(t,i,j)for(i,j),(a,b)in T.E.items()for t in range(a,b+1)};assert reach==ref and h==g
  if n<=6 or len(words)<260:
   assert literal_fit(n,words,f)==(g==0);c['independent_full_assignment_matrix_fits']+=1
  c.update(cases=1,raw_orders=len(words),rank_swap_edges=len(reach),active_antichain_triples=tri,zero_residual_nonlinear_cases=g==0 and bool(tri),purely_integral_nontrivial_modulus=g>1)
 return dict(c)
def explicit_window():
 # Raw windows only, 0/1-type pairs (0,1) and (2,3).
 V=[(0,1),(2,1),(0,2),(0,4)];w=[(0,2)]*2+[(1,3)]*2;n=4
 words=[p for p in permutations(range(n))if all(w[x][0]<=i<=w[x][1]for i,x in enumerate(p))];S=set(words);yes=[]
 for pi in words:
  for sites in combinations(range(n),3):
   si=set(sites);u=tuple(pi[i]for i in sites);outs=[i for i in range(n)if i not in si]
   if all(tuple(y if i not in si else pp[sites.index(i)] for i,y in enumerate(pi))in S for pp in permutations(u)):yes.append((pi,sites))
 assert not yes and not literal_fit(n,words,lambda p:truepair(p,V))
 trade=[(0,2,1,3),(1,3,0,2),(1,2,0,3),(0,3,1,2)]
 assert all(x in S for x in trade)
 C=[truepair(x,V)for x in trade];assert C[0]+C[1]-C[2]-C[3]!=0
 return dict(n=n,V=V,windows=w,orders=len(words),free_3_seat_6_permutation_orbits=0,balanced_four_raw_orders=trade,true_order_fees=C,signed_contrast=C[0]+C[1]-C[2]-C[3],joint_task_seat_fit=False)
if __name__=='__main__':
 r=Random(650033);a=dict(original=core(r),windows_not_free_posets=explicit_window());Path('rank-unary-small.json').write_text(json.dumps(a,indent=1)+'\n');print(a)
