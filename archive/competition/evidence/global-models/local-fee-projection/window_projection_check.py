"""Independent conditional-moment certificate: each residual has sum zero in
every fiber of every full labeled local-window observation. No floating least
squares, no truth table for the approximating higher-order functions is fitted.
"""
from projection import *
from itertools import permutations,combinations
from collections import Counter
from pathlib import Path
from math import comb,lcm,prod,factorial
from random import Random
import json,sys
here=Path(__file__).resolve().parent
sys.path[:0]=[str(here.parent/'fee-area-rank'),str(here.parent/'fee-weave-variance')]
from area_rank import Gauge,det
from weave import Typed

def windows(n,k,r):
 U=set(range(n))
 if k%8==0:return [U]
 if k%8==1:return [U-{x}for x in r.sample(range(n),min(n,2))]
 if k%8==2:return [set(range(j,j+3))for j in range(n-2)]
 if k%8==3:return [{i,i+1}for i in range(n-1)]
 if k%8==4:return [set(range(n//2)),set(range(n//2,n))]
 if k%8==5:return [{0},set()]
 if k%8==6:return [x for x in ({0,2},{1,3},set())if x<=U]
 return [set(r.sample(range(n),r.randrange(n+1)))for j in range(r.randrange(1,5))]
def fiber_sums(pi,ww,v,tab):
 for j,S in enumerate(ww):tab[j,tuple(pi[t]for t in S)]+=v
def full(r):
 cnt=Counter()
 for k in range(40):
  n=r.randrange(3,7) if k<36 else 7
  win=[tuple(sorted(S))for S in windows(n,k,r)];e=list(combinations(range(n),2));obs=sorted({x for S in win for x in combinations(S,2)});ms=set(e)-set(obs)
  V=[(r.randrange(19),r.randrange(1,30))for i in range(n)]
  if k%11==0:V=[(2*i+3,i+2)for i in range(n)]
  G=Gauge(V);dist,pot=missing_ls(n,ms);slopes={(i,j):F(1,2)-pot[i]+pot[j] for i,j in obs}
  D=[[det(x,y) for y in G.w] for x in G.w];den=2*n*n*lcm(*(v.denominator for v in slopes.values())) if slopes else 2*n*n
  # Scale all native evaluations to exactly integral units before accumulating.
  coeff={ij:int(a*(den//(n*n))) for ij,a in slopes.items()};a0=Counter();uni=Counter();ss=0;N=0
  for pi in permutations(range(n)):
   v0=(F(G.bill(pi))-G.value(pi))*den;assert v0.denominator==1
   v=v0.numerator-sum(a*D[pi[i]][pi[j]] for (i,j),a in coeff.items())
   fiber_sums(pi,win,v,a0)
   for i,x in enumerate(pi):uni[i,x]+=v
   N+=1;ss+=v*v
  assert not any(a0.values()) and not any(uni.values())
  pred=12*G.rms2*dist/comb(n-1,2)
  assert F(ss,N*den*den)==pred and (not ss)==(grade(n,ms)is not None or G.E==0)
  cnt.update(cases=1,raw_labeled_orders=N,nonlinear_full_observation_fibers=len(a0),window_families_with_positive_unexplained_cost=ss>0)
 return dict(cnt)

def crossmissing(a,b,K,miss):
 # bipartite incidence: Kxy ~ u_x - u_{a+y}.
 P=a+b;L=[[0]*P for i in range(P)];v=[0]*P
 for i,j in miss:
  z=a+j;L[i][i]+=1;L[z][z]+=1;L[i][z]-=1;L[z][i]-=1;v[i]+=K[i][j];v[z]-=K[i][j]
 p=solve(L,v);return sum((K[i][j]-p[i]+p[a+j])**2 for i,j in miss),p

def typed(r):
 cnt=Counter()
 for k in range(82):
  n=r.randrange(4,9);ng=r.randint(2,min(n,4));ty=list(range(ng))+[r.randrange(ng)for j in range(n-ng)];wd=ty[:];r.shuffle(wd)
  V=[(r.randrange(31),r.randrange(1,27))for i in range(n)];T=Typed(V,ty,wd)
  win=[tuple(sorted(S))for S in windows(n,k,r)];obs={x for S in win for x in combinations(S,2)}
  corr={};pred=F();weighted=0
  for t in T.col:
   ix=T.pos[t];a=len(ix)
   if a<3:continue
   seen=[(i,j)for i,j in combinations(range(a),2)if (ix[i],ix[j])in obs];miss=set(combinations(range(a),2))-set(seen)
   z,p=missing_ls(a,miss);d=sum(det(T.w[i],T.w[j])**2 for i,j in combinations(T.ids[t],2));pred+=z*d/comb(a-1,2)
   for i,j in seen:corr[ix[i],ix[j]]=F(1,2)-p[i]+p[j]
  for s,t in combinations(T.col,2):
   I,J=T.pos[s],T.pos[t];a,b=len(I),len(J)
   if min(a,b)<2:continue
   seen={(i,j)for i in range(a)for j in range(b)if tuple(sorted((I[i],J[j])))in obs}
   miss={(i,j)for i in range(a)for j in range(b)}-seen
   K=[[int(x<y)for y in J]for x in I];z,p=crossmissing(a,b,K,miss)
   d=sum(det(T.w[i],T.w[j])**2 for i in T.ids[s]for j in T.ids[t]);pred+=z*d/((a-1)*(b-1))
   for i,j in seen:corr[I[i],J[j]]=K[i][j]-p[i]+p[a+j]
  d0=lcm(*(len(T.ids[t])for t in T.col));den=2*d0*d0*lcm(*(F(x).denominator for x in corr.values())) if corr else 2*d0*d0
  E=[[det(x,y)*d0*d0 for y in T.w]for x in T.w];assert all(x.denominator==1 for row in E for x in row);E=[[x.numerator for x in row]for row in E]
  co={(i,j):int(v*(den//(d0*d0)))for (i,j),v in corr.items()};ss=N=0;tab=Counter();unique=Counter()
  for pi in T.enum():
   raw=T.residual(pi)*den;assert raw.denominator==1
   err=raw.numerator-sum(a*E[pi[i]][pi[j]]for (i,j),a in co.items());N+=1;ss+=err*err
   fiber_sums(pi,win,err,tab)
   for i,x in enumerate(pi):unique[i,x]+=err
  assert not any(tab.values())and not any(unique.values())and F(ss,N*den*den)==pred
  cnt.update(cases=1,raw_labeled_orders=N,nonlinear_full_observation_fibers=len(tab),window_families_with_positive_unexplained_cost=ss>0)
 return dict(cnt)
if __name__=='__main__':
 r=Random(531117);ans=dict(ordinary_uniform_permutations=full(r),prescribed_occurrence_words=typed(r));Path('nonlinear-windows-audit.json').write_text(json.dumps(ans,indent=1)+'\n');print(ans)
