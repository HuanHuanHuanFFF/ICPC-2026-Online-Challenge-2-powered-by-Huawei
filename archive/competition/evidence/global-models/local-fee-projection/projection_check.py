from projection import *
from pathlib import Path
from itertools import permutations,combinations
from collections import Counter
from random import Random
from math import comb,factorial,lcm
import sys,json
base=Path(__file__).resolve().parent.parent;sys.path.insert(0,str(base/'fee-area-rank'));sys.path.insert(0,str(base/'fee-weave-variance'))
from area_rank import Gauge,det
from weave import Typed
def fraction(x):return [x.numerator,x.denominator]
def full(rng):
 cnt=Counter()
 for case in range(62):
  m=rng.randrange(3,7);e=list(combinations(range(m),2));V=[(rng.randrange(0,18),rng.randrange(1,21))for _ in range(m)]
  if case%7==0:V=[(3*i+2,i+1)for i in range(m)]
  N=Gauge(V);col=[{p for p in e if p[1]-p[0]==1}]
  if case%3==1:
   obs=[p for p in e if rng.randrange(2)];col=[{p}for p in obs];miss=set(e)-set(obs);rad,_=missing_ls(m,miss);assert (rad==0)==(grade(m,miss)is not None)
  elif case%3==2:col=[{p for p in e if rng.randrange(2)}for j in range(rng.randrange(4))]
  err,a=skewmodel(m,col);D=N.rms2*12;theory=D*err/comb(m-1,2);raw=Counter();cov=Counter();x=0;N2=0;dets=[[F(det(i,j),m*m)for j in N.w]for i in N.w];mul=1
  for z in a:mul=lcm(mul,z.denominator)
  mult=2*mul*m*m;vals=[]
  for pi in permutations(range(m)):
   resid=F(N.bill(pi))-N.value(pi)-sum(b*sum((dets[pi[i]][pi[j]]for i,j in mask),F(0))for b,mask in zip(a,col));ra=resid*mult;assert ra.denominator==1;ra=ra.numerator;N2+=1;x+=ra*ra
   for t,v in enumerate(pi):raw[v,t]+=ra
   for k,mask in enumerate(col):
    for i,j in mask:cov[k,pi[i],pi[j]]+=ra
  assert not any(raw.values())and not any(cov.values())and F(x,N2*mult*mult)==theory
  if case%3==0:
   ratio=F((m-2)*(m-3),m*(m+1));assert a==[F(m-1,2*(m+1))]and theory==ratio*N.rms2 and lags(m,[1])[0]==ratio
  if case%3==1:assert rad==err
  cnt['raw_words']+=N2;cnt['orthogonality_seat_components']+=len(raw);cnt['orthogonality_independent_directed_pair_lookup_components']+=len(cov);cnt['cases']+=1
 return dict(cnt)
def typed(rng):
 cnt=Counter()
 for it in range(104):
  n=rng.randrange(4,9);ng=rng.randrange(2,min(4,n)+1);ty=list(range(ng))+[rng.randrange(ng)for _ in range(n-ng)];word=ty[:];rng.shuffle(word);V=[(rng.randrange(17),rng.randrange(1,23))for i in range(n)];T=Typed(V,ty,word);S={};R={};pred=F(0);ar=Counter();se=Counter();a2=0;num=0;wv=T.w
  for g in T.col:
   occ=T.pos[g];m=len(occ);ids=T.ids[g];d=sum(det(wv[i],wv[j])**2 for i,j in combinations(ids,2))
   if m<3:assert d==0;S[g]=0;continue
   j={(i,i+1)for i in range(m-1)if occ[i]+1==occ[i+1]};err,c=skewmodel(m,[j]);S[g]=c[0];pred+=d*err/comb(m-1,2)
  for g,t in combinations(T.col,2):
   ag,bg=T.ids[g],T.ids[t];d=sum(det(wv[i],wv[j])**2 for i in ag for j in bg)
   if min(len(ag),len(bg))<2:R[g,t]=(0,0);assert d==0;continue
   e,c,_=two_types(T.pos[g],T.pos[t]);R[g,t]=c;pred+=e*d/((len(ag)-1)*(len(bg)-1))
  scale=lcm(*(z.denominator for z in T.w[0]));den=1
  for cg in T.col:
   den=lcm(den,len(T.ids[cg]))
  aa=[s for s in S.values()]+[s for v in R.values()for s in v];mult=2*den*den*lcm(*(F(s).denominator for s in aa))
  for pi in T.enum():
   num+=1;adj=0
   for i,j in zip(pi,pi[1:]):
    g,t=ty[i],ty[j]
    if g==t:adj+=S[g]*det(wv[i],wv[j])
    elif g<t:adj+=R[g,t][0]*det(wv[i],wv[j])
    else:adj+=R[t,g][1]*det(wv[j],wv[i])
   v=T.residual(pi)-adj;u=v*mult;assert u.denominator==1;u=u.numerator;a2+=u*u
   for j,x in enumerate(pi):se[x,j]+=u
   for a,b in zip(pi,pi[1:]):ar[a,b]+=u
  assert not any(se.values())and not any(ar.values())and F(a2,num*mult*mult)==pred
  assert pred<=T.vtotal
  cnt['cases']+=1;cnt['raw_typed_words']+=num;cnt['native_directed_arc_feature_covariances_checked']+=len(ar);cnt['genuinely_positive_residual']+=pred>0;cnt['adjacency_recovers_all_remaining_variance']+=pred==0<T.vtotal
 return dict(cnt)
def position_graphs():
 cnt=Counter()
 for n in range(3,6):
  e=list(combinations(range(n),2));best=None
  for Z in range(1<<len(e)):
   miss=[p for j,p in enumerate(e)if Z>>j&1];v,_=missing_ls(n,miss);g=grade(n,miss)
   assert (v==0)==(g is not None)
   if v==0:best=max(best or 0,len(miss))
   cnt['position_graphs']+=1;cnt['gradable']+=v==0
  assert best==n*n//4
 for n in range(3,27):
  for k in range(n):
   miss=[(i,j)for i,j in combinations(range(n),2)if j-i>k];assert (grade(n,miss)is not None)==(n<=2*k+2)
  e=list(combinations(range(n),2));cuts=set(e[::3]);cnt['radius_thresholds']+=n
 return dict(cnt)
def examples():
 n=500;reg={}
 for r in (1,2,4,8,16,32):
  ratio,a=lags(n,range(1,r+1));reg[str(r)]=dict(unexplained_fraction=float(ratio),explained_fraction=float(1-ratio),exact_unexplained=fraction(ratio))
 res0,a=lags(500,[1]);nested=[]
 for m in (2,3,7,11):
  A=list(range(0,2*m,2));B=list(range(1,2*m,2));e,alpha,k=two_types(A,B)
  assert e/k==F((m-2)**2,(m+1)**2)
  if m>=3:assert alpha==[F(m,2*(m+1)),-F(m,2*(m+1))]
  nested.append(dict(m=m,physical_ABAB_residual_fraction=fraction(e/k)))
 return dict(n=n,one_shared_directed_native_neighbor_best_coefficient=fraction(a[0]),best_remaining_with_one_neighbor_fraction=fraction(res0),best_possible_observed_position_pairs_for_exactness=(n-1)**2//4,shared_by_distance_exact_radius=n-2,position_specific_exact_radius=(n-1)//2,fee_is_still_exactly_evaluable_in_linear_time_with_true_prefix=True,stationary_lag_spectrum=reg,typed_checkerboard=nested,four_seats_missing_unbalanced_square_no_missing_triangle=dict(missing=[(0,1),(1,2),(2,3),(0,3)],markercost_norm_sq=fraction(missing_ls(4,[(0,1),(1,2),(2,3),(0,3)])[0])))
if __name__=='__main__':
 r=Random(1179902);v=dict(full=full(r),typed=typed(r),all_small_position_patterns=position_graphs(),universal_geometry=examples());Path('local-l2-audit.json').write_text(json.dumps(v,indent=1)+'\n');print(v['full'],v['typed'],v['all_small_position_patterns']);print([(x,v['universal_geometry']['stationary_lag_spectrum'][x]['explained_fraction'])for x in v['universal_geometry']['stationary_lag_spectrum']])
