"""Exact variance rent for a native named-order observation removed from the
unseen graph. Bridge convention and true non-submodularity examples included.
"""
from dual_ledger import *
from collections import Counter
from random import Random
import json
def resistance(n,M,i,j):
 L=[[0]*n for a in range(n)];b=[0]*n;b[i]+=1;b[j]-=1
 for a,c in M:L[a][a]+=1;L[c][c]+=1;L[a][c]-=1;L[c][a]-=1
 p=solve(L,b);return p[i]-p[j]
def fr(x):return [x.numerator,x.denominator]
def main():
 r=Random(688991);c=Counter();non=None;non2=None
 for it in range(75):
  n=r.randrange(3,8);V=[(r.randrange(24),r.randrange(1,25))for i in range(n)];E=list(combinations(range(n),2));D={e:det(V[e[0]],V[e[1]])for e in E};obs=set()if it%4==0 else {e for e in E if r.randrange(3)==0};M=set(E)-obs
  p,meas,h,initial=fit(n,D,obs);drops={}
  for e in M:
   re=resistance(n,M,*e);after=fit(n,D,obs|{e})[-1];dx=initial-after
   if re==1:assert not dx and not h[e];c['bridges']+=1
   else:assert dx==h[e]**2/(1-re)
   drops[e]=dx;c['single_quote_deletions']+=1
  if not obs:
   assert all(resistance(n,M,*e)==F(2,n)for e in M);c['full_initial_graphs']+=1
  for e,f in combinations(sorted(M),2):
   together=initial-fit(n,D,obs|{e,f})[-1];interaction=together-drops[e]-drops[f]
   rr=dict(n=n,V=V,prior_named_pairs=sorted(obs),first=e,second=f,initial_residual_energy=fr(initial),individual_drops=[fr(drops[e]),fr(drops[f])],joint_drop=fr(together),interaction=fr(interaction))
   if it%4==0 and n<=5 and interaction>0 and (non is None or n<non['n']):non=rr
   if it%4==0 and n<=5 and interaction<0 and (non2 is None or n<non2['n']):non2=rr
   c['pairwise_interactions_checked']+=1
 n=500;assert non and non2
 v=dict(audit=dict(c),positive_synergy=non,negative_synergy=non2,n500_best_possible_one_physical_pair_explained_fraction=fr(F(6,n*(n-1))),n500_possible_one_named_pair_explained_fraction=[1,1])
 Path('query-rents.json').write_text(json.dumps(v,indent=1)+'\n');print(v)
if __name__=='__main__':main()
