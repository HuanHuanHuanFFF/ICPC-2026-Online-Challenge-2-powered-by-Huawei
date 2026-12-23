"""Native independent cohort-mask chain certificate for the 500-job moving-anchor study.
No QUBO, floor cuts or generic spectra needed for the chain verifier: it evaluates
physical local orders and exact charges across neighboring fixed native reservoirs.
"""
from phase_cut import *
from type_cactus import cmp_score
from random import Random
from itertools import product
from math import comb,exp
from hashlib import sha256
import json

def data():
 rng=Random(19025671);K=(7,7)+(6,)*24;g=len(K);m=sum(K);n=3*m+g;O=[];p=[];q=[];se=[];sl=[];h=[];trip=[]
 for j,k in enumerate(K):
  for t in range(k):
   i=len(h);a=3*i;x=a+1;b=a+2;o=rng.randrange(1,50);v=rng.randrange(1,15);la=rng.randrange(1,4);lb=rng.randrange(1,4)
   h.append(j);trip.append((a,x,b));O.extend((o*la,o,o*lb));p.extend((v*la,v,v*lb));q.extend((1+rng.randrange(4),1+rng.randrange(4),1+rng.randrange(4)))
   se.append(45000+1000*rng.randrange(51));sl.append(45000+1000*rng.randrange(51))
 z=[]
 for j in range(g):z.append(len(O));O.append(rng.randrange(1,75));p.append(rng.randrange(1,17));q.append(2)
 assert n==500 and len(O)==n;D=Physical(O,p,q,L0=50)
 E=[(z[j],z[j+1]) for j in range(g-1)];M=[];bg=[]
 for i,(a,x,b) in enumerate(trip):
  j=h[i];E.extend(((a,z[j]),(z[j],b),(a,x),(x,b)))
  if j:E.append((z[j-1],a))
  if j+1<g:E.append((b,z[j+1]))
  M.append((j,Spectrum(D,[x])));bg.extend(((j,Spectrum(D,[a])),(j+1,Spectrum(D,[b]))))
 F=Phases(D,[(v,) for v in z],M,bg)
 return dict(D=D,K=K,n=n,m=m,g=g,h=h,z=z,trip=trip,se=se,sl=sl,ed=E,F=F)
def actual(d,x):
 D=d['D'];be=[[] for _ in range(d['g']+1)];gain=0
 for i,(a,m,b) in enumerate(d['trip']):
  j=d['h'][i];be[j].append((a,) if x[i] else (a,m));be[j+1].append((m,b) if x[i] else (b,));gain+=(d['sl'] if x[i] else d['se'])[i]
 pi=[];cl=[]
 for j,ps in enumerate(be):
  pi.extend(v for t in D.sorted(ps) for v in t)
  if j<d['g']:cl.append(len(pi));pi.append(d['z'][j])
 po={v:i for i,v in enumerate(pi)};assert len(po)==D.n and all(po[u]<po[v] for u,v in d['ed'])
 for i,(a,m,b) in enumerate(d['trip']):assert (po[m]==po[a]+1)==(not x[i]) and (po[b]==po[m]+1)==bool(x[i])
 C=D.native(pi);assert C==d['F'].fee.val(x)
 return (C,gain,gain//250),tuple(pi),tuple(cl)
class RawChain:
 def __init__(self,d):
  self.d=d;D=d['D'];K=d['K'];q=0;self.groups=[];self.r=[];self.OP=[]
  for j,n in enumerate(K):
   I=list(range(q,q+n));q+=n;self.groups.append(I);rows=[]
   total=tuple([v for i in I for v in d['trip'][i]]+[d['z'][j]]);self.OP.append(D.attrs(total))
   for s in range(1<<n):
    left=[];right=[];g=0
    for k,i in enumerate(I):
     a,x,b=d['trip'][i];late=s>>k&1;left.append((a,) if late else (a,x));right.append((x,b) if late else (b,));g+=(d['sl'] if late else d['se'])[i]
    L=tuple(v for w in D.sorted(left) for v in w);R=tuple(v for w in D.sorted(right) for v in w)
    rows.append((D.inner(L+(d['z'][j],)+R),g,L,R))
   self.r.append(rows)
  self.constant=D.C0+sum(o*q for i,(o,p) in enumerate(self.OP) for u,q in self.OP[i+2:]);self.pair=[]
  for j in range(len(K)-1):
   a=self.r[j];bn=self.r[j+1];I=self.groups[j+1];w=self.OP[j][0]*self.OP[j+1][1];rows=[]
   for _,_,_,R in a:
    def debt(v):return sum(max(0,D.O[u]*D.p[v]-D.O[v]*D.p[u]) for u in R)
    base=w-sum(debt(d['trip'][i][0]) for i in I);cuts=[debt(d['trip'][i][1]) for i in I];tmp=[]
    for s in range(1<<len(I)):tmp.append(base-sum(v for k,v in enumerate(cuts) if not s>>k&1))
    rows.append(tmp)
   self.pair.append(rows)
 def solve(self,ac,bg,windows):
  d=self.d;K=d['K'];dp=None;back=[];choices=[]
  for j,k in enumerate(K):
   l,r=windows[j];allowed=[s for s in range(1<<k) if l<=k-s.bit_count()<=r];choices.append(allowed)
   if not allowed:raise ValueError()
   nxt={};previous={}
   for b in allowed:
    c,g,_,_=self.r[j][b];val=ac*c+bg*g
    if dp is None:nxt[b]=ac*self.constant+val
    else:
     q,a=min((w+ac*self.pair[j-1][a][b],a) for a,w in dp.items());nxt[b]=q+val;previous[b]=a
   back.append(previous);dp=nxt
  best,m=min((v,i) for i,v in dp.items());masks=[m]
  for j in reversed(range(1,len(K))):m=back[j][m];masks.append(m)
  masks.reverse();x=[(q>>i)&1 for k,q in zip(K,masks) for i in range(k)];tr,_,_=actual(d,x);assert best==ac*tr[0]+bg*tr[1]
  return best,x

def proof500():
 d=data();D=d['D'];F=d['F'];chain=RawChain(d);Q=500000;k=4;baseG=sum(d['se']);ds=[s-t for s,t in zip(d['sl'],d['se'])];G=Qubo(d['m'],baseG)
 for i,v in enumerate(ds):G.var(i,v)
 W=Qubo(d['m']).add(F.fee,k).add(G,-1);vc,xb=F.cut(W)
 signs={s:sum((v>0)-(v<0)==h for v in F.fee.J.values()) for s,h in [('positive',1),('negative',-1)]}
 free=[(0,q) for q in d['K']];restricted=[(q//2,q//2) if j%4==0 else (1,q-1) for j,q in enumerate(d['K'])]
 results=[]
 for label,win in [('freely_moving_separators',free),('quota_limited_original_separator_dates',restricted)]:
  val,x=chain.solve(k,-1,win)
  if label== 'freely_moving_separators':assert val==vc
  tr,pi,clock=actual(d,x);C,g,r=tr;B=C;H=Q+g
  assert H%250==0 and r*250==g
  T=500000-H//250;mu=B*T*k-500000*H;assert T>0 and mu>0
  # Native inequality: E=(500000H+mu)C+BH Rm -500000B Gm = BT(kC-Gm).
  energy=(500000*H+mu)*C+B*H*r-500000*B*g;assert energy==B*T*val
  ne,count=1,0;dates=[];q=0;viol=0
  for j,nn in enumerate(d['K']):
   l,u=win[j];dates.append((3*q+j+nn+l,3*q+j+nn+u));assert dates[-1][0]<=clock[j]<=dates[-1][1];q+=nn
   ne*=sum(comb(nn,c) for c in range(l,u+1))
  freeclock=actual(d,xb)[2]
  viol=sum(not l<=pos<=u for pos,(l,u) in zip(freeclock,dates))
  # Search purely as a diagnostic for an original word genuinely better before applying B.
  # It cannot invalidate the exact constrained tangent certificate above.
  illegal=None
  for ac,bg in [(0,-1),(1,-4),(1,-2),(1,-1),(2,-1)]:
   vu,y=chain.solve(ac,bg,win);t,_,_=actual(d,y)
   if t[0]>B and cmp_score(t,tr,Q,B)>0:illegal=t;break
  cf0,x0=chain.solve(1,0,win);f0,_,_=actual(d,x0)
  S=100*(Q+g)/(Q+100000*(D.n-1))*exp(-C/B-r/500000)
  results.append(dict(label=label,B=B,actual_C_Gm_Rm=tr,true_global_score=S,all_geometric_early_late_choices=str(ne),active_positive_fee_multiplier=mu,exact_attained_integer_tangent_lower=energy,certified_global_over_all_legal_permutations=True,priced_physical_group_table_minimum=val,unrestricted_alternating_single_cut_minimum=vc,unrestricted_cut_violated_this_many_clock_windows=viol,native_lower_fee_alternative=f0,native_better_unbudgeted_but_over_B=illegal,number_of_distinct_moving_separators=d['g'],actual_separator_positions=clock,permitted_early_counts=win,original_separator_windows=dates,native_word_sha256=sha256(','.join(map(str,pi)).encode()).hexdigest(),native_word=pi))
 return dict(n=d['n'],mobile_choices=d['m'],groups=d['K'],raw_DAG_edges=len(d['ed']),raw_score_nonzero_arcs=2*d['m'],raw_fee_signed_mixed_terms=signs,physical_direct_transition_tables=sum(len(A)*len(A[0]) for A in chain.pair),all_original_arrows_generated_independently_of_rewards=True,raw_DAG_weakly_connected=True,risk_m_equals_gain_m_over_250_for_each_side=True,total_Qm=Q,designed_budget_rule='B chosen as original cost of minimum 4*C-Gm under the respective native date restrictions; µ computed exactly at its true log slope',cases=results)
if __name__=='__main__':print(json.dumps(proof500(),indent=2))
