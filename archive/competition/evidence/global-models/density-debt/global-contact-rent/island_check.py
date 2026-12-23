from island_spectra import *
from global_rent import fee_set_cover
from type_cactus import cmp_score
from itertools import product,permutations
from collections import Counter
from random import Random
from math import exp,factorial
from hashlib import sha256
import json
def raw_micro():
 rng=Random(19450677);ct=Counter()
 for z in range(74):
  sizes=[(2,2),(3,2),(3,2,2),(3,3),(4,2),(2,2,2),(3,3,2)][z%7] if z<14 else [(2,2,2),(3,2),(3,2,2),(3,3),(2,2)][z%5];n=sum(sizes);D=Physical([rng.randrange(11) for _ in range(n)],[rng.randrange(1,8) for _ in range(n)],L0=3)
  blocks=[];E=[];arcs=[];q=0;spec=[]
  for k in sizes:
   V=tuple(range(q,q+k));ee=[(u,v) for u,v in combinations(V,2) if rng.random()<.5];E+=ee;blocks.append(V)
   if rng.random()<.8:a,b=rng.sample(V,2)
   else:a,b=V[:2]
   arcs.append((a,b));sp=[]
   for act in (0,1):
    try:
     S=Spectrum(D,V,ee,[(a,b)] if act else [],check=True)
     for t in ((1,1),(0,6),(11,3),(18,7),D.attrs(V)):
      H=S.attrs;p_all=sum(p for o,p in H);best=None
      for m in range(1<<len(H)):
       if any(m>>j&1 and not(m>>i&1) for i,j in S.edges):continue
       val=sum(o*t[1] for i,(o,p) in enumerate(H) if m>>i&1)+t[0]*(p_all-sum(p for i,(o,p) in enumerate(H) if m>>i&1));best=val if best is None else min(best,val)
      assert S.single_tax(*t)==best;ct['native_ideal_singleton_tariffs']+=1
     sp.append(S);ct['local_spectra_both_methods']+=1
    except Invalid:sp.append(None);ct['locally_infeasible_states']+=1
   spec.append(sp);q+=k
  rows=(p for p in permutations(range(n)) if all(p.index(u)<p.index(v) for u,v in E));vals,w=fee_set_cover(D,arcs,rows)
  ct['raw_permutations_seen']+=factorial(n)
  for m,v in enumerate(vals):
   C=[S[m>>i&1] for i,S in enumerate(spec)];good=all(c is not None for c in C);assert good==(v is not None)
   if good:
    val,p=combine(D,C);assert val==v and all(p.index(u)<p.index(t) for u,t in E)
    assert all(not(m>>i&1) or p.index(b)==1+p.index(a) for i,(a,b) in enumerate(arcs));ct['global_raw_subset_optima']+=1
   else:ct['global_raw_subset_impossible']+=1
  if len(blocks)==3 and None not in vals:
   assert sum(v*(-1)**(3-m.bit_count()) for m,v in enumerate(vals))==0;ct['no_three_island_interaction_checks']+=1
  ct['models']+=1
 return dict(ct)
def mix500():
 # The three local O/p classes were chosen from upfront-generated tiny raw DAGs to exhibit both interaction signs.
 # This is a designed structural test. No online or ordinary benchmark. Local classes and counts here are fixed.
 W=(([4,20,16,22,0],[3,4,5,4,2]),([17,7,19,6,23],[3,4,2,4,1]),([25,8,22,0,17],[2,1,4,3,4]));K=(34,33,33);ed=((0,2),(1,2),(2,4),(1,3),(3,4));g=(82000,95000,91000);risk=(100,750,350);Qm=500000
 D=Physical(sum((o*k for (o,p),k in zip(W,K)),[]),sum((p*k for (o,p),k in zip(W,K)),[]),L0=50)
 sp=[tuple(Spectrum(Physical(o,p),range(5),ed,[(0,1)] if b else [],check=True) for b in (0,1)) for o,p in W]
 f0=D.C0+sum(k*s[0].local for k,s in zip(K,sp))+sum((k*(k-1)//2)*s[0].tariff(s[0]) for k,s in zip(K,sp))+sum(K[i]*K[j]*sp[i][0].tariff(sp[j][0]) for i,j in combinations(range(3),2))
 h=[b.local-a.local+sum((K[j]-(i==j))*(b.tariff(t[0])-a.tariff(t[0])) for j,t in enumerate(sp)) for i,(a,b) in enumerate(sp)]
 J=[[alias_gram(*a,*b) for b in sp] for a in sp]
 def fee(x,mode=2):
  c=f0+sum(a*b for a,b in zip(h,x))
  if mode>0:c+=sum(J[i][i]*z*(z-1)//2 for i,z in enumerate(x))
  if mode>1:c+=sum(J[i][j]*x[i]*x[j] for i,j in combinations(range(3),2))
  return c
 B=f0+2*(fee(K)-f0)//5
 # Strictly monotone utility of extra true links: log(1+s/H) >= s/(H+s), and H+s <= Q+Σk*g.
 Hmax=Qm+sum(a*b for a,b in zip(K,g))
 assert all(500000*s>risk_i*Hmax for s,risk_i in zip(g,risk))
 best=[None]*3;xs=[None]*3;tie=[0]*3;total=feas=0
 for x in product(*(range(k+1) for k in K)):
  G=sum(a*b for a,b in zip(g,x));R=sum(a*b for a,b in zip(risk,x));total+=1
  for mode in (0,1,2):
   C=fee(x,mode)
   if C>B:continue
   if mode==2:feas+=1
   t=(C,G,R);cc=1 if best[mode] is None else cmp_score(t,best[mode],Qm,B)
   if cc>0:best[mode]=t;xs[mode]=x;tie[mode]=1
   elif cc==0:tie[mode]+=1
 actual=[]
 for x in xs:
  q=0;arr=[];allE=[];links=[]
  for i,((o,p),k) in enumerate(zip(W,K)):
   for j in range(k):
    V=range(q,q+5);e=[(q+u,q+v) for u,v in ed];arc=(q,q+1);allE+=e;links.append((arc,g[i],risk[i]));arr.append(Spectrum(D,V,e,[arc] if j<x[i] else []));q+=5
  C,word=combine(D,arr);po={v:j for j,v in enumerate(word)};assert all(po[u]<po[v] for u,v in allE)
  S=sum(s for (u,v),s,r in links if po[v]==po[u]+1);R=sum(r for (u,v),s,r in links if po[v]==po[u]+1);assert C==fee(x)
  if x==xs[2]:assert (C,S,R)==best[2]
  actual.append(dict(minimum_true_C=C,C_minus_B=C-B,raw_actual_Gm=S,raw_actual_Rm=R,order_digest=sha256(','.join(map(str,word)).encode()).hexdigest(),word=word if x==xs[2] else None))
 C,G,R=best[2];score=100*(Qm+G)/(Qm+100000*(D.n-1))*exp(-C/B-R/500000)
 return dict(n=D.n,original_DAG_arrows=5*sum(K),all_windows_open=True,all_native_score_nonzero_entries_described=True,families=[dict(copies=K[i],O=W[i][0],p=W[i][1],local_edges=ed,named_award=[0,1],Sm=g[i],Rm=risk[i],unselected_internal_min=sp[i][0].local,selected_internal_min=sp[i][1].local,unselected_profile=sp[i][0].profile,selected_profile=sp[i][1].profile) for i in range(3)],Qm=Qm,B=B,C0=D.C0,base_global_min=f0,linear_debits=h,mixed_Gram=J,complete_count_vectors=total,budget_admissible_count_vectors=feas,unique_winning_count_vector=tie[2]==1,linear_model_selection=xs[0],within_type_quadratic_only=xs[1],complete_global_choice=xs[2],actual_three_witnesses=actual,global_score=score,scope='full 500! optimum by native lemma; synthetic chosen to show both signs, not ordinary test performance')
def anchor500():
 n=500;k=460;rng=Random(500318);A=list(range(k));O=[rng.randrange(0,90) for i in range(n)];p=[rng.randrange(1,19) for i in range(n)];D=Physical(O,p,L0=31);E=set()
 # A weakly connected, reproducible sparse anchor DAG without linking every consecutive pair into one chain.
 for j in range(1,k):E.add((rng.randrange(max(0,j-28),j),j))
 for j in range(1,k):
  for _ in range(3):E.add((rng.randrange(j),j))
 S=Spectrum(D,A,tuple(E),internal=False);assert S.local is None
 ncut=S.cut_calls;outside=[(i,i+1) for i in range(k,n,2)];spec=[[Spectrum(D,w),Spectrum(D,w,links=[w])] for w in outside]
 # Absolute anchor optimum intentionally not solved. Relative change cancels it exactly.
 def part(on):
  T=[u[int(j in on)] for j,u in enumerate(spec)];return sum(x.local for x in T)+sum(S.tariff(x) for x in T)+sum(x.tariff(y) for x,y in combinations(T,2))
 f=part(set());h=[part({i})-f for i in range(20)];J={(i,j):alias_gram(*spec[i],*spec[j]) for i,j in combinations(range(20),2)}
 for r in range(54):
  pick={i for i in range(20) if rng.randrange(2)}
  assert part(pick)-f==sum(h[i] for i in pick)+sum(J[i,j] for i,j in combinations(sorted(pick),2))
 pick={i for i in range(20) if i%3!=1};linear=sum(h[i] for i in pick);exact=part(pick)-f
 return dict(n=n,weakly_connected_anchor_size=k,original_DAG_edges=len(E),isolated_true_named_pairs=len(outside),profile_blocks=len(S.blocks),profile_min_cut_calls=ncut,anchor_optimum_not_computed=True,global_difference_independent_of_unknown_anchor_optimum=True,reproducible_picked_pairs=sorted(pick),linear_sum_only=linear,exact_native_global_fee_increment=exact,gram_correction=exact-linear,checked_selections=54,isolated_pair_interaction_signs={s:sum((x>0)-(x<0)==v for x in J.values()) for s,v in [('positive',1),('zero',0),('negative',-1)]})
if __name__=='__main__':print(json.dumps(dict(micro=raw_micro(),mixed_500=mix500(),connected_anchor_500=anchor500()),indent=2))
