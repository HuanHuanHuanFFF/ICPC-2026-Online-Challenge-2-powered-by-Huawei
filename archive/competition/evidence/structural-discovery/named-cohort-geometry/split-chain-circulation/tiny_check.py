from split_flow import ChainProblem
from itertools import combinations,permutations
from random import Random
from collections import Counter
import json
def run():
 r=Random(39018412);stat=Counter()
 for rep in range(100):
  k=2 if rep<45 else 3;n=2*k+2
  pA=[r.randrange(4,15)for _ in range(k)];pB=[r.randrange(4,15)for _ in range(k)];h=[r.randrange(1,7)for _ in range(k)];s=r.randrange(k+1);rho=3;M=2*k
  P=ChainProblem(pA,pB,h,rho,r.randrange(5,12),r.randrange(30),[r.randrange(99000) for _ in range(k)],[r.randrange(501) for _ in range(k)],s)
  good={}
  # Independently materialize native rows and DAG edges. Tail and W have fixed dates,
  # so enumerate the unpinned labels and insert the two physical jobs.
  G=[[1000 for v in range(n)] for u in range(n)];R=[[650 for v in range(n)]for u in range(n)]
  for i in range(k):G[2*i][2*i+1]+=P.gain[i];R[2*i][2*i+1]-=P.discount[i]
  e=[(2*i,2*i+1)for i in range(k)]+[(2*i,M)for i in range(k)]
  for v in permutations(range(M)):
   stat['raw_permutations_with_pins']+=1;pi=v[:M-s]+(M,)+v[M-s:]+(M+1,);t={x:j for j,x in enumerate(pi)}
   if not all(t[u]<t[w] for u,w in e):continue
   stat['geometry_words']+=1;T=tuple(i for i in range(k)if t[2*i+1]>t[M]);L=P.L0;c=0;g=0;rr=0
   for j,u in enumerate(pi):
    c+=P.p[u]*L+P.O[u]*P.q[u];L+=P.O[u]
    if j:g+=G[pi[j-1]][u];rr+=R[pi[j-1]][u]
   good.setdefault(T,[]).append((c,g,rr))
  for T,TR in good.items():
   z=P.triple(T);assert z==(min(x[0] for x in TR),max(x[1] for x in TR),min(x[2]for x in TR)) and z in TR
  assert len(good)==len(list(combinations(range(k),s)));stat['raw_instances']+=1;stat['raw_split_classes']+=len(good)
 for rep in range(160):
  k=r.randrange(2,10);s=r.randrange(k+1);z=r.randrange(1,6);a=[r.randrange(3,13)for i in range(k)];b=[r.randrange(3,13)for i in range(k)]
  P=ChainProblem(a,b,[z]*k,3,r.randrange(2,16),r.randrange(70),[r.randrange(0,15000)for i in range(k)],[r.randrange(501)for i in range(k)],s)
  TUP=[(T,P.direct(P.canonical(T)))for T in combinations(range(k),s)]
  for ac,mg,ar in ((1,0,0),(r.randrange(20),-r.randrange(20),r.randrange(20)),(0,-1,0),(1,-25,300)):
   stat['direct_subset_prices']+=len(TUP);stat['minflows']+=1;res=P.priced(ac,mg,ar,True);z={T:ac*c+mg*g+ar*rr for T,(c,g,rr)in TUP};lo=min(z.values());T=set(res['selected']);assert res['value']==lo;cond=res['net'].toggles(res['items'])
   for j in range(k):
    Z=[y for W,y in z.items()if (j in T)!=(j in W)];stat['one_contact_certificates']+=1
    if not Z:assert cond[j] is None;continue
    gap,U=cond[j];assert (j in U)!=(j in T) and gap==min(Z)-lo and z[U]==lo+gap
  stat['price_instances']+=1
 print(json.dumps(dict(stat=stat,seed=39018412),indent=2))
if __name__=='__main__':run()
