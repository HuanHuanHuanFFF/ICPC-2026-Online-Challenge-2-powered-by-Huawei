from frontier_debt import *
from itertools import permutations
from random import Random
from math import factorial,gcd
from collections import Counter
import json
def brute_small():
 c=Counter();rng=Random(395594)
 for z in range(85):
  n=3+z%5;Q=range(n);seed=list(Q);rng.shuffle(seed);pos={u:i for i,u in enumerate(seed)}
  w=[(rng.randrange(pos[u]+1),rng.randrange(pos[u],n)) for u in Q];E=[(u,v) for u in Q for v in Q if pos[u]<pos[v] and rng.random()<.1]
  O=[rng.randrange(6) for _ in Q];p=[rng.randint(1,5) for _ in Q];q=[rng.randint(1,4) for _ in Q]
  G=[[rng.randrange(20) for v in Q] for u in Q];R=[[rng.randrange(5) for v in Q] for u in Q];args=w,E,O,p,q,3,G,R;raw={pi:x for pi in permutations(Q) if (x:=physical(pi,*args)) is not None}
  P=event_model(w,E);F=Frontier(*args,P,P.chain()['chain']);D=Debt(F);obs=D.observable();cs=sorted(set(v[0] for v in raw.values()));f=cs[0];dd=0
  for x in cs:dd=gcd(dd,x-f)
  assert dd==D.unit and D.second==(cs[1]-f if len(cs)>1 else None);c['native_graphs']+=1;c['raw_permutations']+=factorial(n);c['gcds_and_second_costs_checked']+=1
  B=rng.choice(cs);X=D.at(B,obs);bb=semantic_brute(n,[pi for pi,v in raw.items() if v[0]<=B]);assert X.up==bb.up;c['hard_semantic_order_bits_checked']+=X.N**2
  a={'arc':{},'seat':{},'order':{}}
  for pi,(cost,g,r) in raw.items():
   for nm,keys in [('arc',zip(pi,pi[1:])),('seat',[(u,i) for i,u in enumerate(pi)]),('order',[(u,v) for i,u in enumerate(pi) for v in pi[i+1:]])]:
    for x in keys:a[nm][x]=min(a[nm].get(x,cost),cost)
  assert all(obs[k]==val for k,val in a.items());c['event_thresholds_compared']+=sum(map(len,a.values()))
  maxstep=max(cs)-f;lines,rec,_=D.labels(maxstep);vals={(C,r):g for C,g,r,d in lines};exp={}
  for C in cs:
   pairs=[(g,r) for cc,g,r in raw.values() if cc==C]
   for g,r in pairs:
    if not any(gg>=g and rr<=r and (gg>g or rr<r) for gg,rr in pairs):exp[C,r]=g
  assert vals==exp
  for C,g,r,d in lines:assert physical(rec(d,r),*args)==(C,g,r)
  c['exact_native_fee_gain_risk_nondominated_triples']+=len(lines)
 return c

def joint_trap():
 n=5;w=[(0,1),(0,1),(2,2),(3,4),(3,4)];O=[1,2,1,1,2];p=q=[1]*n;S=[[0]*n for u in w];args=w,[],O,p,q,1,S,S
 P=event_model(w,[]);A=Frontier(*args,P,[5,6,7,8,9,10]);D=Debt(A);B=D.floor+1;words={pi:x[0] for pi in permutations(range(n)) if (x:=physical(pi,*args))}
 bad=max(words,key=words.get);mins=[];schedule_states=[];M=0
 for t,u in enumerate(bad):
  old=-1 if t==0 else bad[t-1];m=[]
  for s in A.order:
   if A.key[s][1:]!=(M,old):continue
   for j,a,v,d,g,r,pen in D.edges[s]:
    if v==u:m.append(pen)
  mins.append(min(m));M|=1<<u
 assert max(mins)<=B<words[bad] and sorted(words.values())==[D.floor,D.floor+1,D.floor+1,D.floor+2]
 return dict(n=n,w=w,O=O,p=p,q=q,L0=1,raw_schedules_and_fees={''.join(map(str,x)):z for x,z in words.items()},B=B,overbudget_word=bad,min_fees_for_each_exact_usedset_last_next_transition=mins)
if __name__=='__main__':print(json.dumps(dict(exhaustive=brute_small(),minimal_five_transition_trap=joint_trap()),indent=2))
