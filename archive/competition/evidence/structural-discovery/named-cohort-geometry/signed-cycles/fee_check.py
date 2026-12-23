from itertools import combinations_with_replacement,product
from collections import Counter
from random import Random
from time import process_time
import json
from boolean_fee import Qubo,native_cost,fixed_neighbor,optimise,tangent_certificate
from cycle_formula import CycleGeometry
from geometry_check import trial
from type_cactus import cmp_score
from two_parent import original
def states(G):
 for x in combinations_with_replacement(range(G.c+1),G.g):
  for b in product((False,True),repeat=G.k):
   v=[True]+list(b)+[y<=i for i in range(G.c) for y in x]
   if G.sat.accept(v):yield v
def micro():
 rng=Random(3941119);st=Counter()
 for j in range(104):
  n=(4,5,6,7,8)[j%5];A,B,W,w,e=trial(rng,n);G=CycleGeometry(w,e,W,A,B)
  O=[rng.randrange(8) for _ in A];p=[rng.randrange(1,8) for _ in A];q=[rng.randrange(1,5) for _ in A];L0=3;Q=1350
  ss=[[100*rng.randrange(7) for _ in A] for v in A];rr=[[80*rng.randrange(9) for _ in A] for v in A];S=lambda a,b:ss[a][b];R=lambda a,b:rr[a][b]
  C=native_cost(G,O,p,q,L0);arr=[]
  for x in states(G):
   pi,cl=G.witness(x);tr=original(pi,w,e,O,p,q,L0,S,R);assert C.val(x)==tr[0]
   arr.append((x,cl,tr));st['raw_original_cost_identities']+=1
  lo=min(z[2][0] for z in arr)
  for force in (False,True):
   a=optimise(C,G,force_double=force,seeds=(G.decode(A),G.decode(B)));assert a['lower']<=lo<=a['value']
   if a['status'].startswith('exact'):assert a['lower']==lo;st['proven_native_minfee']+=1
   if a['status']=='bounded-lift':st['inconclusive_native_minfee']+=1
   for x,_,tr in arr:
    y=x[:]
    for v,b in a['known'].items():y[v]=bool(b)
    assert G.sat.accept(y) and C.val(y)<=tr[0];st['persistent_clamps_original_geometry_and_fee']+=1
  sample=list(dict.fromkeys(q[1] for q in arr));rng.shuffle(sample)
  for cl in sample[:2]:
   subset=[(x,z) for x,c,z in arr if c==cl];g=fixed_neighbor(G,cl,S);r=fixed_neighbor(G,cl,R)
   for x,z in subset:assert (C.val(x),g.val(x),r.val(x))==z;st['native_C_G_R_quadratic_identities']+=1
   cap=max(z[0] for _,z in subset);best=None;me=None
   for x,z in subset:
    if best is None or cmp_score(z,best,Q,cap)>0:best=z;me=x
   ans=tangent_certificate(G,cl,O,p,q,L0,S,R,Q,cap,me);st['true_winner_tangent_checks']+=1;st['sufficient_true_score_certificates']+=ans['certified']
   if len(subset)>1:
    x,z=rng.choice(subset);s=tangent_certificate(G,cl,O,p,q,L0,S,R,Q,cap,x)
    if s['certified']:assert cmp_score(z,best,Q,cap)==0
  st['models']+=1
 return dict(st)
def frustrated():
 n=8;A=tuple(range(n));B=(2,5,0,6,7,1,3,4);O=[3,6,4,0,3,4,2,5];p=[2,2,3,5,1,4,2,3];q=[1]*n;w=[(0,7)]*n;e=[(1,3)]
 G=CycleGeometry(w,e,[],A,B);F=native_cost(G,O,p,q,1);z=optimise(F,G,seeds=(G.decode(A),G.decode(B)));xs=list(states(G));v,x=min((F.val(x),x) for x in xs)
 assert z['twice_lower']==637 and z['lower']==319<v==321 and z['known']=={1:1}
 witness=(1,3,5,6,2,0,7,4);out=original(witness,w,e,O,p,q,1,lambda a,b:0,lambda a,b:0)[0];assert out==272
 return dict(n=n,A=A,B=B,all_windows_open=True,single_edge=e,O=O,p=p,geometric_choices=len(xs),half_integral_lower='637/2',safe_integer_lower=319,exact_native_event_min=v,event_minimizer=G.witness(x)[0],one_safe_clamp=z['known'],frustration_cycle=z['frustrated_cycle'],outside_true_cost=out,outside_original_witness=witness,
   interpretation='Budget 320: original global input feasible, selected rank-union domain infeasible; the single relaxation alone cannot reject it. Donors here are geometrically valid, not claimed feasible at B=320.')
def full():
 n=500;k=249;ea=tuple(range(2,2+k));eb=tuple(range(2+k,n));A=(0,)+ea+eb+(1,);B=(0,)+eb+ea+(1,);W=((0,),(1,));w=[(0,n-1)]*n;w[0]=(0,0);w[1]=(n-1,n-1)
 for i,(a,b) in enumerate(zip(ea,eb)):w[a]=w[b]=(i+1,i+1+k)
 # The last 169 cycles have no exterior-to-exterior DAG edge, so at least 2^169 original choices survive.
 e=[(eb[i],eb[i+d]) for i in range(80) for d in (1,3,5,11) if i+d<80]
 O=[1,2]+[360+(7*i)%30 for i in range(k)]+[360+(7*i)%30+i+1 for i in range(k)]
 p=[3,4]+[2+i%4 for i in range(k)]+[3+i%4 for i in range(k)];q=[1+(i%3) for i in range(n)]
 def labels(u):
  if 2<=u<2+k:return u-2,0
  if u>=2+k:return u-2-k,1
  return -1000,0
 def S(u,v):
  a,s=labels(u);b,t=labels(v)
  if 0<=a<k-1 and b==a+1:return 80000 if s==t else 76000
  return 78000
 def R(u,v):
  a,s=labels(u);b,t=labels(v)
  if 0<=a<k-1 and b==a+1:return 75 if s==t else 125
  return 100
 G=CycleGeometry(w,e,W,A,B);C=native_cost(G,O,p,q,1);starts=(0,499);pins=G.all_threshold_values(starts);Q=10000000
 gr=fixed_neighbor(G,starts,S);ri=fixed_neighbor(G,starts,R)
 # Full graph signs tested separately from native SCC edge costs.
 for i in range(k):
  for j in range(i+1,k):assert C.J[i+1,j+1]==i-j
 parents=[original(z,w,e,O,p,q,1,S,R) for z in (A,B)];cap=max(z[0] for z in parents)
 t=process_time();first=optimise(C,G,pins);tt=process_time()-t;assert first['status']=='exact-cut'
 me=first['model'];cand=(C.val(me),gr.val(me),ri.val(me));pi=G.witness(me)[0];assert original(pi,w,e,O,p,q,1,S,R)==cand
 t=process_time();res=tangent_certificate(G,starts,O,p,q,1,S,R,Q,cap,me);scoresec=process_time()-t
 # Independent proof-based enumeration: all-coordinate marginal signs increase, so a cost minimizer is a prefix.
 # At a nonconstant prefix there is exactly one adjacent X/Y change; no nonconstant word attains fewer.
 pref_cost=[];best=None;win=None
 for h in range(k+1):
  ext=eb[:h]+ea[h:]+ea[:h]+eb[h:];word=(0,)+ext+(1,);v=original(word,w,e,O,p,q,1,S,R);pref_cost.append(v[0])
  if v[0]<=cap and (best is None or cmp_score(v,best,Q,cap)>0):best=v;win=h
 assert min(pref_cost)==first['value'] and cand==best and res['certified']
 return dict(n=n,cycles=k,all_pairwise_interlace=True,nonzero_native_cycle_interactions=k*(k-1)//2,original_DAG_edges=len(e),guaranteed_native_geometric_words_at_least='2^169',original_B=cap,Qm=Q,
     raw_parent_triples=parents,certified_full_native_winner=cand,attaining_early_prefix_switch_count=win,mincut_fee=first['value'],all_reserved_clock_positions=starts,
     exact_tangent_cut_energy=res['energy'],exact_tangent_cut_lower=res['lower'],true_log_score_certificate=res['certified'],cut_cpu_seconds=round(tt,4),tangent_full_compile_and_cut_seconds=round(scoresec,4),
     independently_considered_prefix_words=k+1,native_word=pi,scope='fully interleaved synthetic; sorted marginal ratios give a separate simple prefix certificate on this family, no ordinary advantage claim')
if __name__=='__main__':print(json.dumps({'small':micro(),'strict_relaxation_gap':frustrated(),'clique_n500':full()},indent=2))
