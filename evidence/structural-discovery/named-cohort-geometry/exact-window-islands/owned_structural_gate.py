"""Read ONLY the same two already-generated, user-owned ordinary inputs in inherited plan.
No generator's own order, no solver, no new sample, no tuning.
"""
from pathlib import Path
from collections import Counter
from fractions import Fraction
from math import prod
import sys,json
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT));sys.path.insert(0,str(ROOT/'after-0925'/'global-contact-rent'))
from owned_field import parse
from global_rent import Physical,Atlas
def check(fn,expected):
 n,L0,B,O,p,q,Qm,S,R,e,w,digest=parse(ROOT/'field-owned'/'raw'/fn);assert digest==expected
 adj=[[] for _ in range(n)];inc=[[]for _ in range(n)]
 for u,v in e:adj[u].append(v);inc[v].append(u)
 deg=list(map(len,inc));top=[i for i in range(n) if not deg[i]]
 for i in top:
  for j in adj[i]:
   deg[j]-=1
   if not deg[j]:top.append(j)
 assert len(top)==n
 anc=[0]*n;des=[0]*n;length=[1]*n;prev=[-1]*n;l=[a for a,b in w];r=[b for a,b in w]
 for i in top:
  for j in inc[i]:anc[i]|=anc[j]|(1<<j);l[i]=max(l[i],l[j]+1)
  if inc[i]:prev[i]=min(inc[i],key=lambda j:(-length[j],j));length[i]=length[prev[i]]+1
 for i in reversed(top):
  for j in adj[i]:des[i]|=des[j]|1<<j;r[i]=min(r[i],r[j]-1)
 v=min(range(n),key=lambda j:(-length[j],j));chain=[]
 while v!=-1:chain.append(v);v=prev[v]
 chain.reverse();mid=chain[1:-1] if len(chain)<=28 else [chain[(j*(len(chain)-1))//27] for j in range(1,27)];protect=set(mid);g=len(mid)
 rem=[i for i in range(n) if i not in protect];tier={i:(max((h+1 for h,u in enumerate(mid) if anc[i]>>u&1),default=0),min((h for h,u in enumerate(mid) if des[i]>>u&1),default=g)) for i in rem}
 assert all(a<=b for a,b in tier.values());cnt=Counter(b-a+1 for a,b in tier.values());co=Counter(a for i,(a,b) in tier.items() if b==a+1)
 un=set(rem);com=[]
 while un:
  a=un.pop();st=[a];k=0
  while st:
   v=st.pop();k+=1
   for j in inc[v]+adj[v]:
    if j in un:un.remove(j);st.append(j)
  com.append(k)
 same=bad=0
 for x,y in e:
  if x not in tier or y not in tier:continue
  a,b=tier[x];c,d=tier[y]
  if max(a,c)<=min(b,d):
   same+=1;bad+=O[x]*p[y]>O[y]*p[x]
 geometry=dict(n=n,longest_DAG_chain=len(chain),separator_count=g,DAG_only_proves_exactly_one_tier=cnt[1],DAG_only_proves_exactly_two_adjacent_tiers=cnt[2],DAG_only_does_not_prove_width_at_most_two=sum(v for x,v in cnt.items() if x>=3),DAG_only_two_tier_max_cohort=max(co.values(),default=0),non_full_raw_windows_on_remaining=sum(w[i]!=(0,n-1) for i in rem),largest_weak_residual_component=max(com,default=0),residual_components=len(com),residual_singletons=com.count(1),potential_same_tier_arrows=same,among_them_strictly_contrary_key_ratios=bad,nonzero_directed_gains=sum(S[i][j]>0 for i in range(n) for j in range(n) if i!=j),nonzero_directed_risks=sum(R[i][j]>0 for i in range(n) for j in range(n) if i!=j))
 A=Atlas(Physical(O,p,q,L0));rank={a[0]:j for j,a in enumerate(A.tokens)};f0=A.base;slack=B-f0;C=Counter();small=None;tied=False
 for u in range(n):
  for v in range(n):
   if u==v:continue
   i,j=rank[u],rank[v];direct=O[u]*p[v]-O[v]*p[u]
   if direct==0:tied=True
   if direct>0:small=direct if small is None else min(small,direct)
   native_ok=not(anc[u]>>v&1) and not(des[u]&anc[v]) and max(l[u],l[v]-1)<=min(r[u],r[v]-1)
   need=max(0,direct);simple=f0+need>B;contact=A.joint(i,j)>B;orient=A.before(i,j)>B
   C['directed_pairs']+=1;C['pair_inversion_cheap_rejects']+=simple;C['atlas_exact_free_contact_rejects']+=contact;C['atlas_extra_contact_beyond_pair']+=contact and not simple;C['atlas_extra_contact_surviving_cheap_native_geometry']+=contact and not simple and native_ok
   C['atlas_exact_free_directed_precedence_rejects']+=orient;C['atlas_extra_reversed_precedence_beyond_single_det']+=orient and not simple
   C['passes_cheap_native_adjacency_geometry']+=native_ok
 pi=[a[0] for a in A.tokens];po={u:i for i,u in enumerate(pi)};valid=all(l<=po[i]<=r for i,(l,r) in enumerate(w)) and all(po[u]<po[v] for u,v in e)
 return dict(filename=fn,sha256=digest,geometry=geometry,invoice=dict(native_B=B,unrestricted_Smith_Cmin=f0,slack=slack,strict_positive_inversion_floor=small,any_equal_ratio=tied,Smith_order_actual_original_geometry_ok=valid,unique_budget_order_via_trivial_Smith_check=bool(valid and slack>=0 and not tied and (small is None or small>slack)),**C))
if __name__=='__main__':print(json.dumps([check('wide-dag-0.in','15eb59658cbe94b5712b7108a821d295f999c01fe44a618959bdddb7a7b8493e'),check('narrow-zip-0.in','8c726dfff5ae6cfa1cba13f468503cf2530ddc9304fcc3886d6f16edd512b6b5')],indent=2))
