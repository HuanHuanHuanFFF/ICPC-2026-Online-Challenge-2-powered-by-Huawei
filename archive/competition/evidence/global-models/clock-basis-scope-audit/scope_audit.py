"""Bounded direct checks of the arbitrary-date boundary for the existing clock book.
No official data, optimization/timing or separate solver trial."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'calendar-obstruction-trades'))
from robust_geometry import robust
from itertools import combinations,permutations
from random import Random
from collections import Counter
import json
def det(v,w):return v[0]*w[1]-w[0]*v[1]
def sub(v,w):return(v[0]-w[0],v[1]-w[1])
def fee(p,V):
 c=o=0
 for u in p:c+=o*V[u][1];o+=V[u][0]
 return c
def cashgraph(V,E,W):
 """Only pure original fee, no extra comparison questions. Direct polynomial
 robust-placement method, not extension enumeration: marks all ambiguous pairs."""
 n=len(V);ans={};stat=Counter()
 def store(a,b,p,q):
  if fee(p,V)!=fee(q,V):
   assert [i for i,(u,v)in enumerate(zip(p,q))if u!=v]==sorted([p.index(a),p.index(b)])
   ans[tuple(sorted((a,b)))]=(p,q)
 for i,j,k,l in combinations(range(n),4):
  for a,b,c,d in ((i,j,k,l),(i,k,j,l),(i,l,j,k)):
   if not det(sub(V[a],V[b]),sub(V[c],V[d])):continue
   for a,b,c,d in ((a,b,c,d),(c,d,a,b)):
    if (a,b)in ans and(c,d)in ans:continue
    Q=((a,c,b,d),(b,c,a,d),(a,d,b,c),(b,d,a,c));stat['mobile_two_pair_role_checks']+=1;z=robust(n,E,W,Q)
    if z is not None:
     for x,y in [(0,1),(2,3)]:store(a,b,z[x],z[y])
     for x,y in [(0,2),(1,3)]:store(c,d,z[x],z[y])
     assert tuple(sorted((a,b)))in ans and tuple(sorted((c,d)))in ans
 for a,b in combinations(range(n),2):
  if (a,b)in ans:continue
  starts=range(max(W[a][0],W[b][0]),min(W[a][1],W[b][1])+1)
  for s,t in combinations(starts,2):
   stat['fixed_two_role_checks']+=1;z=robust(n,E,W,[(a,b),(b,a)],{0:(s,s),1:(t,t)})
   if z is not None:
    store(a,b,*z)
    if (a,b)in ans:break
 return ans,stat
def run():
 z=Counter();r=Random(50806)
 for case in range(135):
  n=3+case%4;S=list(range(n));XY=list(combinations(S,2));E=[e for e in XY if r.random()<.19];W=[(r.randrange(i+1),r.randrange(i,n))for i in S]if case%5 else[(0,n-1)]*n
  V=[(r.randrange(18),r.randrange(1,13))for u in S];P=[p for p in permutations(S)if all(p.index(i)<p.index(j)for i,j in E)and all(a<=p.index(u)<=b for u,(a,b)in enumerate(W))];ss=set(P);at={p:[p.index(i)for i in S]for p in P};cash={p:fee(p,V)for p in P}
  B=r.choice(list(cash.values()));F=[cash,{p:c<=B for p,c in cash.items()},{p:(sum((7*a+11*b+a*b)%13 for a,b in zip(p,p[1:])),cash[p])for p in P}];gens,cs=cashgraph(V,E,W);z.update(cs);z['generated_poset_window_inputs']+=1;z['native_legal_orders']+=len(P)
  for Q in ([],[e for e in XY if r.random()<.25],[e for e in XY if r.random()<.65]):
   qsig={p:tuple(at[p][a]<at[p][b]for a,b in Q)for p in P};graph=[set()for f in F]
   for p in P:
    for a,b in XY:
     t=list(p);i=at[p][a];j=at[p][b];t[i],t[j]=t[j],t[i];t=tuple(t)
     if t not in ss or p>=t or qsig[p]!=qsig[t]:continue
     z['legal_unseen_order_bit_transpositions']+=1
     for g,f in zip(graph,F):
      if f[p]!=f[t]:g.add((a,b))
   if not Q:
    assert graph[0]==set(gens);z['poly_native_graphs_directly_crosschecked']+=1
   for mask in range(1<<n):
    M={u for u in S if mask>>u&1}
    for g,f in zip(graph,F):
     fixed={};ok=True
     for p in P:
      s=qsig[p],tuple(at[p][u]for u in sorted(M));v=f[p]
      if s in fixed and fixed[s]!=v:ok=False;break
      fixed[s]=v
     assert ok==all(a in M or b in M for a,b in g);z['complete_joint_observer_queries']+=1
     if ok:z['positive_observer_queries']+=1
 return z
def hardfail():
 V=[(4,1),(0,5),(5,1),(0,8)];E=[(0,1),(2,3)];c0=sum(o+p for o,p in V);a=[(tuple(w),fee(w,V)+c0)for w in permutations(range(4))if all(w.index(x)<w.index(y)for x,y in E)];B=120;l=[(p,v)for p,v in a if v<=B];assert len(l)==2 and l[0][1]!=l[1][1]and sum(a!=b for a,b in zip(l[0][0],l[1][0]))==4
 return {'O_p':V,'edges':E,'all_raw_windows':[0,3],'c0':c0,'B':B,'all_six_orders':a,'affordable_words':l}
if __name__=='__main__':
 v={'finite_audit':dict(run()),'four_job_disconnected_hard_sublevel':hardfail()};Path('scope-small.json').write_text(json.dumps(v,indent=1)+'\n');print(v['finite_audit'])
