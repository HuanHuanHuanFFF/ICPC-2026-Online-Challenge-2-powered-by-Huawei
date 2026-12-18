"""Whole-word check: reliable two-ended unit-window feasibility and old false rejection."""
from pathlib import Path
from itertools import permutations
import random,math,json
D=Path('evidence/two-front-hall-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(670121479)
profiles=instances=contexts=old_loses=kept1=kept2=0
witnesses=[]
for seed in range(240):
    n=R.randrange(4,9);ids=list(range(1,n+1));linear=ids.copy();R.shuffle(linear)
    arcs=[(x,y)for i,x in enumerate(linear)for y in linear[i+1:]if R.random()<.21]
    P={x:{u for u,v in arcs if v==x}for x in ids}
    S={x:{v for u,v in arcs if u==x}for x in ids}
    A={x:set()for x in ids};D0={x:set()for x in ids}
    lo={x:1 for x in ids};hi={x:n for x in ids}
    if seed%3:
       for i,x in enumerate(linear,1):
          lo[x]=R.randint(1,i);hi[x]=R.randint(i,n)
    for x in linear:
       for p in P[x]:lo[x]=max(lo[x],lo[p]+1);A[x]|=A[p]|{p}
       lo[x]=max(lo[x],len(A[x])+1)
    for x in reversed(linear):
       for y in S[x]:hi[x]=min(hi[x],hi[y]-1);D0[x]|=D0[y]|{y}
       hi[x]=min(hi[x],n-len(D0[x]))
    def is_word(w):
       p={x:i for i,x in enumerate(w,1)}
       return all(p[u]<p[v]for u,v in arcs)and all(lo[x]<=p[x]<=hi[x]for x in ids)
    allw=[w for w in permutations(ids)if is_word(w)]
    assert allw
    instances+=1;profiles+=math.factorial(n)
    for rr in range(9):
       chosen=R.choice(allw);l=R.randrange(1,n+1);r=R.randrange(l,n+1)
       before,after=chosen[:l-1],chosen[r:];open=set(chosen[l-1:r]);contexts+=1
       allq=[w for w in allw if w[:l-1]==before and w[r:]==after]
       assert chosen in allq
       validL={w[l-1]for w in allq};validR={w[r-1]for w in allq}
       lo_cut=max((k for k in range(l,r+1)if sum(lo[x]>=k for x in open)==r-k+1),default=1)
       hi_cut=min((k for k in range(l,r+1)if sum(hi[x]<=k for x in open)==k-l+1),default=n)
       q0={x for x in open if lo[x]<=l<=hi[x]<=hi_cut and not(P[x]&open)}
       q1={x for x in open if lo_cut<=lo[x]<=r<=hi[x] and not(S[x]&open)}
       assert q0==validL and q1==validR,(n,l,r,arcs,lo,hi,q0,q1,validL,validR)
       old0={x for x in q0 if hi[x]<=r};old1={x for x in q1 if lo[x]>=l}
       if q0!=old0 or q1!=old1:
          old_loses+=1
          if not old0 and not old1 and len(witnesses)<4:
             witnesses.append(dict(context=[l,r],n=n,old=[[],[]],actual=[sorted(q0),sorted(q1)],
                 fixed_word=chosen,arcs=arcs,windows=[(lo[x],hi[x])for x in ids]))
       kept1+=len(validL);kept2+=len(validR)
q=dict(small_graphs=instances,physical_permutations=profiles,valid_partial_contexts=contexts,original_false_rejection_contexts=old_loses,
       exact_left_options=kept1,exact_right_options=kept2,witnesses=witnesses)
(D/'summary.json').write_text(json.dumps(q,indent=2)+'\n');print(json.dumps(q),flush=True)
