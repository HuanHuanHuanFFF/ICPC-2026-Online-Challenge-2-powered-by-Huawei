from pivot_transfer import *
from itertools import permutations,product
from random import Random
from collections import Counter,defaultdict
from math import factorial,exp
from hashlib import sha256
from type_cactus import cmp_score
import json
def tiny():
 rng=Random(90776211);s=Counter()
 for t in range(65):
  n=(4,5,6,7,8)[t%5] if t<10 else (4,5,6,7)[t%4];q=list(range(1,n));rng.shuffle(q);k=rng.randrange(1,min(5,n-1)+1);M=q[:k];b=q[k:];j=rng.randrange(len(b)+1);L=b[:j];R=b[j:]
  O=[rng.randrange(15) for _ in range(n)];p=[rng.randrange(1,7) for _ in range(n)]
  if t%3==0:
   for i,u in enumerate(M):O[u]=i+1;p[u]=k-i
  if t%3==1:
   for u in M:p[u]=4
  D=Physical(O,p,L0=5);A=[(u,v) for u,v in combinations(L,2) if rng.randrange(2)];B=[(u,v) for u,v in combinations(R,2) if rng.randrange(2)]
  H=Pivot(D,[Spectrum(D,L,A)],[Spectrum(D,R,B)],M,(0,));DAG=A+B+[(u,0) for u in L]+[(0,u) for u in R];minima={}
  for pi in permutations(range(n)):
   pos={u:i for i,u in enumerate(pi)};s['raw_permutations']+=1
   if not all(pos[u]<pos[v] for u,v in DAG):continue
   I=tuple(i for i,v in enumerate(H.x) if pos[v]<pos[0]);c=D.native(pi)
   if I not in minima or c<minima[I]:minima[I]=c
  assert len(minima)==1<<k;bycount=[]
  for m in range(k+1):
   a=[]
   for I in combinations(range(k),m):
    c,pi=H.physical(set(I));assert c==H.fee(set(I))==minima[I] and c<=H.affine_upper(set(I));a.append(c);s['actual_position_assignment_minima']+=1
   bycount.append(min(a))
  if all(i<=j for i,j in zip(H.d,H.d[1:])):
   assert all(H.fee(set(range(m)))==bycount[m] for m in range(k+1)) and all(a+c>=2*b for a,b,c in zip(bycount,bycount[1:],bycount[2:]))
   s['proven_sorted_and_convex_profiles']+=1
  for i,j in combinations(range(k),2):
   assert H.fee({i,j})+H.fee(set())-H.fee({i})-H.fee({j})==-H.w[i,j];s['checked_native_negative_pair_debits']+=1
  s['models']+=1
 return dict(s)
def control():
 K=(42,42,41,41);kk=sum(K);n=3*kk+2;z=3*kk;tail=z+1;cap=83;L=kk+cap;W=((1,7),(5,5),(9,4),(13,2))
 sl=(30000,60000,93000,100000);sr=(95000,90000,55000,40000);rl=(350,200,300,400);rr=(100,200,150,100);Qm=500000
 O=[];p=[];types=[];ids=[]
 for t,(q,(o,pr)) in enumerate(zip(K,W)):
  for j in range(q):
   i=len(types);types.append(t);ids.append((3*i,3*i+1,3*i+2));O.extend([o]*3);p.extend([pr]*3)
 O.extend([12,2]);p.extend([5,1]);D=Physical(O,p,L0=50)
 H=Pivot(D,[Spectrum(D,[a]) for a,x,b in ids],[Spectrum(D,[b]) for a,x,b in ids],[x for a,x,b in ids],(z,),(tail,))
 groups=[[i for i,u in enumerate(H.x) if types[u//3]==t] for t in range(4)]
 dx=[H.d[g[0]] for g in groups];assert all(all(H.d[v]==h for v in g) for h,g in zip(dx,groups))
 J={(t,u):W[u][0]*W[t][1]-W[t][0]*W[u][1] for t,u in combinations(range(4),2)}
 def f(x):return H.base+sum(a*b for a,b in zip(dx,x))+sum(v*(K[t]-x[t])*x[u] for (t,u),v in J.items())
 h=[dx[u]+sum(K[t]*J[t,u] for t in range(u)) for u in range(4)];uq=lambda x:H.base+sum(a*b for a,b in zip(h,x))
 items=[]
 for s0,s1,s2 in product(*(range(q+1) for q in K[:3])):
  s3=cap-s0-s1-s2
  if 0<=s3<=K[3]:
   x=(s0,s1,s2,s3);items.append((x,f(x)))
 cmin=min(c for x,c in items);cmax=max(c for x,c in items);B=cmin+(cmax-cmin)*2//5
 def gr(x):return (sum(a*i+b*(k-i) for a,b,k,i in zip(sl,sr,K,x)),sum(a*i+b*(k-i) for a,b,k,i in zip(rl,rr,K,x)))
 Hupper=Qm+sum(k*max(s,t) for k,s,t in zip(K,sl,sr));assert min(sl+sr)*500000>max(rl+rr)*Hupper
 best=[None,None];xs=[None,None];ties=[0,0];ad=[0,0]
 for x,c in items:
  G,R=gr(x)
  for mode,fee in enumerate((c,uq(x))):
   if fee>B:continue
   ad[mode]+=1;tr=fee,G,R;cc=1 if best[mode] is None else cmp_score(tr,best[mode],Qm,B)
   if cc>0:best[mode]=tr;xs[mode]=x;ties[mode]=1
   elif cc==0:ties[mode]+=1
 def raw(x):
  q=0;left=[];right=[];ee=[];allarc=[];wanted={}
  for i,k in enumerate(K):
   for j in range(k):
    a,m,b=ids[q];q+=1;ee.extend([(a,z),(z,b),(a,m),(m,b)])
    left.append((a,m) if j<x[i] else (a,));right.append((b,) if j<x[i] else (m,b))
    allarc.extend([((a,m),sl[i],rl[i]),((m,b),sr[i],rr[i])]);wanted[(a,m)]=j<x[i];wanted[(m,b)]=j>=x[i]
  ee.append((z,tail))
  pi=tuple(v for u in D.sorted(left) for v in u)+(z,)+tuple(v for u in D.sorted(right) for v in u)+(tail,);po={v:t for t,v in enumerate(pi)}
  assert len(po)==n and po[z]==L and po[tail]==499 and all(po[u]<po[v] for u,v in ee)
  arcs=set(zip(pi,pi[1:]));assert all((e in arcs)==b for e,b in wanted.items());G=sum(s for e,s,r in allarc if e in arcs);R=sum(r for e,s,r in allarc if e in arcs);C=D.native(pi);assert (C,G,R)==(f(x),)+gr(x)
  return dict(actual_C=C,actual_Gm=G,actual_Rm=R,original_score=100*(Qm+G)/(Qm+100000*(n-1))*exp(-C/B-R/500000),order_digest=sha256(','.join(map(str,pi)).encode()).hexdigest(),word=pi)
 pure=min(items,key=lambda v:v[1])[0];assert all(i<=j for i,j in zip(dx,dx[1:]));res=[None if x is None else raw(x) for x in xs];p=raw(pure);p.pop('word')
 if res[1] is not None:res[1].pop('word')
 return dict(n=n,one_connected_native_DAG=True,raw_DAG_edges=4*kk+1,human_readable_DAG='for every island A<z<B and A<X<B; plus z<last',only_nondefault_windows=[[z,L,L],[tail,499,499]],number_mobile=kk,exact_left_cardinality=cap,group_counts=K,attributes_O_p=W,pivot_O_p=(12,5),final_O_p=(2,1),Qm=Qm,B=B,Qm_input_exists='one per job: 1000 milli',L0=50,q=1,left_Sm=sl,right_Sm=sr,left_Rm=rl,right_Rm=rr,only_positive_entries_are_listed_side_arcs=True,all_right_relaxed_pivot_reference=H.base,physical_capacity_min_C=cmin,physical_capacity_max_min_C=cmax,group_corrected_unaries=dx,single_turn_node_quotes=h,negative_pair_couplings={str(k):-v for k,v in J.items()},exact_capacity_count_vectors=len(items),eligible_true_vs_individual_quotes=ad,true_count_and_linear_quote_choices=xs,count_ties=ties,all_orig_true_witnesses=res,raw_min_fee_count=pure,raw_min_fee_witness=p,scope='global true windowed schedule: matching-ratio companions prove each attainable side arc possible simultaneously at its actual minimum fee; all comparisons on all count vectors exact rational log bounds, synthetic only')
if __name__=='__main__':print(json.dumps(dict(micro=tiny(),two_mobile_capacity_skip=three_job(),native_connected_500=control()),indent=2))
