from dual_ledger import *
from itertools import permutations,product
from collections import Counter
from random import Random
from math import lcm,factorial
import json

def windows(n,case,r):
 E=list(range(n))
 if case%6==0:return [tuple(r.sample(E,r.randrange(n+1)))for _ in range(r.randrange(1,5))]
 if case%6==1:return [e for e in combinations(E,2) if r.randrange(2)]
 if case%6==2:return [tuple(E[i:i+2])for i in range(n-1)if r.randrange(3)]
 if case%6==3:return [tuple(E[::2]),tuple(E[1::2])]
 if case%6==4:return [(),(0,)]
 return [tuple(sorted(r.sample(E,n-1)))]
def native(r):
 c=Counter()
 for rep in range(62):
  n=r.randrange(3,7) if rep<58 else 7;wp=windows(n,rep,r);wi=windows(n,rep//2+3,r);V=[(r.randrange(210),r.randrange(1,107))for i in range(n)]
  if rep%11==0:V=[(6*i+2,i+1)for i in range(n)]
  T=Dual(V,wp,wi);fat=Counter();thin=Counter();uni=Counter();ss=0;N=0
  # Arbitrary inverse-identity-window queries record actual positions, not
  # merely orienting a named pair. Conditional sums check the stronger property.
  for pi in permutations(range(n)):
   inv=[0]*n
   for t,x in enumerate(pi):inv[x]=t
   v=pair(V,pi)-T.predict(pi);assert v==T.residual(pi)
   N+=1;ss+=v*v
   for j,S in enumerate(wp):fat['p',j,tuple(pi[t]for t in S)]+=v
   for j,S in enumerate(wi):fat['i',j,tuple(inv[x]for x in S)]+=v
   for ij in T.gi:thin[ij,inv[ij[0]]<inv[ij[1]]]+=v
   for i,x in enumerate(pi):uni[i,x]+=v
  assert F(ss,N)==T.MSE and not any(fat.values())and not any(thin.values())and not any(uni.values())
  if n>=3:
   Pb=Dual(V,[],[]);P=Dual(V,wp,[]);I=Dual(V,[],wi)
   assert T.MSE*Pb.MSE==P.MSE*I.MSE
  c.update(cases=1,physical_orders=N,full_dual_window_observation_fibers=len(fat),named_orientation_fibers=len(thin),nonzero_two_sided_residual_cases=T.MSE>0)
 return dict(c)
def modcheck(r):
 c=Counter()
 for rep in range(83):
  n=r.randrange(3,6);E=list(combinations(range(n),2));V=[(r.randrange(13),r.randrange(1,17))for i in range(n)];obs={e for e in E if r.randrange(3)==0}
  if rep%9==0:V=[(15-2*i,3+i)for i in range(n)]
  if rep%7==0:V=[(2*o,3*p+2)for o,p in V]
  g,z,res,prev=modular(V,obs);s=Counter()
  for pi in permutations(range(n)):
   d=pair(V,pi)-integer_surrogate(V,obs,z,pi)
   assert d==0 if g==0 else d%g==0
   s[d]+=1
  h=0
  for v in s:h=gcd(h,abs(v))
  assert h==g
  # Brute force ALL modular potentials, independent of forest elimination.
  for q in range(2,7):
   ok=any(all((det(V[i],V[j])-p[i]+p[j])%q==0 for i,j in E if(i,j)not in obs)for suffix in product(range(q),repeat=n-1)for p in [(0,)+suffix])
   assert ok==(g%q==0);c['exhaustive_modulus_checks']+=1
  # Check every small simple omitted cycle once up to direction & rotation.
  for k in range(3,n+1):
   for S in combinations(range(n),k):
    for tail in permutations(S[1:]):
     cy=(S[0],)+tail
     if cy[1]>cy[-1] or any(tuple(sorted((i,j)))in obs for i,j in zip(cy,cy[1:]+cy[:1])):continue
     X,Y=primitive(V,obs,cy);val=0;tab=Counter()
     for sets,sgn in ((X,1),(Y,-1)):
      for pi in sets:
       val+=sgn*pair(V,pi);ix={x:t for t,x in enumerate(pi)}
       for t,x in enumerate(pi):tab[t,x]+=sgn
       for i,j in obs:tab['k',i,j,int(ix[i]<ix[j])]+=sgn
     expected=sum(det(V[i],V[j])for i,j in zip(cy,cy[1:]+cy[:1]));assert val==expected and not any(tab.values());c['primitive_integer_trades']+=1
  c.update(cases=1,orders=sum(s.values()),zero_modulus_exact=g==0,nontrivial_inexact_modulus=g>1)
 return dict(c)
def doubletrade(r):
 c=Counter()
 for lp,li in ((3,3),(3,4),(4,3),(4,5),(5,4),(5,5),(3,6),(6,5),(5,6),(6,6),(6,7)):
  n=max(lp,li);S=tuple(r.sample(range(n),lp));I=tuple(r.sample(range(n),li));V=[(r.randrange(10,100),r.randrange(2,51))for i in range(n)]
  def cir(cy):
   e=list(zip(cy,cy[1:]+cy[:1]));return {tuple(sorted((x,y))):1 if x<y else -1 for x,y in e}
  A=cir(S);H=cir(I);d=sum(A.values());w=sum(v*det(V[i],V[j])for (i,j),v in H.items());ix=set(range(n))
  def indep(E):
   return [S for k in range(n+1)for S in combinations(range(n),k)if all(i not in S or j not in S for i,j in E)and all(any((i==t and j in S)or(j==t and i in S)for i,j in E)for t in ix-set(S))]
  ps,ts=indep(A),indep(H);tab=Counter();z=m=0
  for pi in permutations(range(n)):
   v=sum(a*fromedge(H,pi[i],pi[j])for(i,j),a in A.items());z+=v*pair(V,pi);m+=abs(v);q={x:i for i,x in enumerate(pi)}
   for j,U in enumerate(ps):tab['p',j,tuple(pi[i]for i in U)]+=v
   for j,U in enumerate(ts):tab['i',j,tuple(q[i]for i in U)]+=v
  assert not any(tab.values())and z*(n-1)*(n-2)==factorial(n)*d*w and m*n*(n-1)<=factorial(n)*2*lp*li
  c.update(cycle_pairs=1,raw_orders=factorial(n),dual_observation_fibers=len(tab),nonzero_contrast=z!=0)
 return dict(c)
if __name__=='__main__':
 r=Random(670330);a=dict(projection=native(r),integer_cycle_modulus=modcheck(r),constructive_two_sided_witnesses=doubletrade(r));Path('dual-ledger-audit.json').write_text(json.dumps(a,indent=1)+'\n');print(a)
