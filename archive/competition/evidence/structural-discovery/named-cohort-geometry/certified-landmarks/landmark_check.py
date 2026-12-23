from landmarks import *
from itertools import permutations
from random import Random
from math import factorial
from collections import Counter
import json

def chain_brute(P,kind):
 n=P.n;S=set(v for v in P.top if kind=='all' or(v>=n if kind=='clock' else v<n or v in (n,2*n)));cnt=0;best=None
 def go(x,width,tot,k):
  nonlocal cnt,best
  if x==2*n:
   cnt+=1;key=width,tot,k
   if best is None or key<best:best=key
   return
  for y in bits(P.up[x]&~(1<<x)):
   if y in S:
    w=P.live(x,y).bit_count();go(y,max(w,width),tot+(1<<w),k+1)
 go(n,0,0,0)
 return best,cnt

def run():
 rng=Random(661237);stats=Counter();tight=None;hole=None;semwin=None;clock_reset_trap=None
 for case in range(150):
  n=3+case%5;r=list(range(n));rng.shuffle(r);p0={u:i for i,u in enumerate(r)}
  w=[(rng.randrange(p0[u]+1),rng.randrange(p0[u],n)) for u in range(n)]
  E=[(u,v) for u in range(n) for v in range(n) if p0[u]<p0[v] and rng.random()<.18];O=[rng.randrange(10) for i in w];p=[rng.randrange(1,10) for i in w];q=[rng.randrange(1,10) for i in w];L0=1
  S=[[rng.randrange(100001) for i in w] for j in w];R=[[rng.randrange(1001) for i in w] for j in w]
  raw={}
  args=(w,E,O,p,q,L0,S,R)
  for pi in permutations(range(n)):
   z=physical(pi,*args)
   if z is not None:raw[pi]=z
  stats['graphs']+=1;stats['raw_permutations']+=factorial(n);stats['legal_native_words']+=len(raw)
  P=event_model(w,E);Q=event_model(w,E,True);Q2=semantic_brute(n,raw);assert Q.up==Q2.up
  stats['exact_semantic_relations_checked']+=Q.N*Q.N
  for x in range(Q.N):assert P.up[x]&~Q.up[x]==0
  aP=P.chain();aQ=Q.chain()
  if aQ['width']<aP['width'] and tight is None:tight=dict(n=n,w=w,E=E,geometric_words=len(raw),native_explicit_closure_width=aP['width'],exact_semantic_width=aQ['width'],actual_words=[list(x) for x in raw][:12])
  # Universal ordering can have overlapping *exact*, not merely unpropagated, unary date ranges.
  if semwin is None:
   for a in range(n):
    for b in range(n):
     if a==b or not(Q.up[a]>>b&1) or P.up[a]>>b&1:continue
     A=sorted(set(pi.index(a) for pi in raw));B=sorted(set(pi.index(b) for pi in raw))
     if A[-1]>=B[0]:semwin=dict(n=n,w=w,E=E,word_count=len(raw),forced_before=[a,b],exact_attainable_dates_a=A,exact_attainable_dates_b=B);break
    if semwin:break
  for kind in ['all','clock','real']:
   a=Q.chain(kind)
   if n<=6:
    u,c=chain_brute(Q,kind);assert tuple(a[k] for k in ('width','subset_upper_sum','gaps'))==u;stats['brute_candidate_skeletons']+=c
   for M,B in [(P,P.chain(kind)),(Q,a)]:
    A=Frontier(*args,M,B['chain']);assert A.count()==len(raw);stats['exact_frontier_counts']+=1
    for wt in [(1,0,0),(9,-3,37),(-3,-5,2)]:
     # Signed scalar coefficients freely valid with no unsafe pruning in this state graph.
     wtd={pi:sum(x*y for x,y in zip(z,wt)) for pi,z in raw.items()};ys={};z=A.price(wt)
     for pi,c in wtd.items():
      for e in zip(pi,pi[1:]):
       if e not in ys or c<ys[e]:ys[e]=c
     assert z['value']==min(wtd.values())==wtd[z['word']] and ys==z['arc'];stats['arc_conditioned_values']+=len(ys)
  if hole is None:
   for v in range(n):
    s={p.index(v) for p in raw}
    for t in set(range(min(s),max(s)+1))-s:
     if Q.live(n+t,n+t+1)>>v&1:
      hole=dict(n=n,w=w,E=E,u=v,t=t,attainable=sorted(s),note='label live across physical gap but cannot occupy its sole actual seat');break
    if hole:break
 # A shortest transparent hole example; mandatory completion time C_t is not a fake job and does not reset ANY dense arc.
 W=[(0,2),(1,1),(0,2)];E=[];n=3;Z=event_model(W,E,True);O=[1]*n;p0=q=[1]*n;S=[[0]*n for _ in range(n)];S[0][1]=151;S[1][2]=79;R=[[0]*n for _ in range(n)]
 A=Frontier(W,E,O,p0,q,1,S,R,Z,[3,4,5,6]);t=A.price((0,-1,0));assert t['value']==-230 and t['word']==(0,1,2)
 return dict(counts=dict(stats),loose_bound_witness=tight,semantic_force_despite_overlapping_exact_dates=semwin,hole_witness=hole,minimal_calendar_seam=dict(n=3,dates=W,required_true_gain=230,wrong_reset_at_every_clock=0,unattainable_middle_for_free_labels=[0,2]))
if __name__=='__main__':print(json.dumps(run(),indent=2))
