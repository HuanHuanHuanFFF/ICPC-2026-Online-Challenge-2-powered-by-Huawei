from staircase import *
from itertools import permutations
from random import Random
from math import factorial
import json
def extremes():
 num=0;stat=Counter();examples=0
 for n in range(1,8):
  pi=tuple(range(n));best={}
  for q in permutations(pi):
   a=Stair(pi,q);K=a.K;ans=a.stats(a.full);V=ans[1]+1;u,v=best.get(K,(-1,-1));best[K]=max(u,ans[0]),max(v,V);num+=1
   if n<=6:
    J=[m for m in range(1<<n)if all(not(a.pred[u]&~m)for u in bits(m))]
    l=sum(sum(not(a.succ[u]&m)for u in bits(m))for m in J);assert (len(J),l)==ans;stat['raw_subset_membership_comparisons']+=1<<n
  for K,v in best.items():assert extremal(n,K)[2:]==v;examples+=1
 return dict(exhaustive_relative_permutations=num,all_n_K_sharp_maxima_checked=examples,**stat)
def rooms():
 C=Counter();rng=Random(225250)
 for z in range(120):
  n=3+z%5;pi=list(range(n));ta=pi[:];rng.shuffle(pi);rng.shuffle(ta);H=Stair(pi,ta);f=H.full;E=[(u,v)for v in pi for u in bits(H.pred[v])if rng.random()<.24];w=[(rng.randint(0,min(H.x[u],H.y[u])),rng.randint(max(H.x[u],H.y[u]),n-1))for u in range(n)]
  O=[rng.randrange(15)for u in pi];p=[rng.randrange(1,6)for u in pi];q=[rng.randrange(1,7)for u in pi];G=[[rng.randrange(151)for u in pi]for v in pi];R=[[rng.randrange(17)for u in pi]for v in pi];args=w,E,O,p,q,7,G,R
  w0=[(0,n-1)]*n;U=NativeHull(H,w0,O,p,q,7,G,R);A=NativeHull(H,w,O,p,q,7,G,R);B=NativeHull(H,w,O,p,q,7,G,R,earlier_test=False)
  refs=[x for x in permutations(range(n)) if all(x.index(u)<x.index(v)for v in x for u in bits(H.pred[v]))];raw={x:z for x in refs if (z:=physical(x,*args)) is not None}
  assert len(raw)==A.count()==B.count() and U.count()==len(refs)
  one={(0,-1)};usedsets={0};rows={}
  for x in refs:
   m=0
   for j,u in enumerate(x):
    if j:
     k=x[j-1],u;rows.setdefault(k,set()).add(m)
    m|=1<<u;usedsets.add(m);one.add((m,u))
  ni,ss,edges,app=H.predicted();assert ni==len(usedsets) and ss==len(one)==U.num_states-1 and edges==U.num_physical_transitions
  assert {k:len(z)for k,z in rows.items()}==app;C['full_true_two_parent_arc_interface_counts']+=len(app)
  for wt in [(1,0,0),(5,-3,2)]:
   val={x:sum(a*b for a,b in zip(wt,v))for x,v in raw.items()};ans={};z=A.price(wt)
   for x,c in val.items():
    for e in zip(x,x[1:]):ans[e]=min(ans.get(e,c),c)
   assert z['arc']==ans and z['value']==min(val.values())==val[z['word']];C['true_fee_and_price_conditionals']+=len(ans)
  weight=[rng.randrange(-15,16)for u in pi]
  cases=[(f,0)]+[(r,d) for (x,y) in list(app)[:7] if(d_r:=H.event(x,y)) for d,r in[d_r]]
  for m,d in cases:
   z=H.size_stats(m,weight);sets=[k for k in range(1<<n) if not(k&~m) and all(not (H.pred[u]&m&~k)for u in bits(k))];rep={}
   for k in sets:
    t=k.bit_count();v=sum(weight[u]for u in bits(k));rep.setdefault(t,[]).append(v)
   assert {t:(len(g),min(g),max(g))for t,g in rep.items()}==z;C['graded_weighted_interface_coefficients']+=len(z)
  C['graphs']+=1;C['raw_permutations']+=factorial(n);C['consensus_words_unwindowed']+=len(refs);C['consensus_words_true_dates']+=len(raw)
 return dict(C)
if __name__=='__main__':print(json.dumps(dict(**extremes(),**rooms()),indent=2))
