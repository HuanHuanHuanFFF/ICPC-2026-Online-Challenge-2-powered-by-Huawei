"""Additional diagnostics strictly on literal raw input. Try to disprove both (i) a
smaller basis after W,B and (ii) any unconditional order-Monge table on actual
dates, not relying on their unconditional counterparts."""
from native_read import parse,C,legal
from literal_native_dp import DP
import gzip,json
from pathlib import Path
from itertools import combinations
V,E,W,B,c0,sha=parse();sy=json.loads(Path('five-clock-summary.json').read_text());H=sy['zero_based_landmarks'];D=DP(V,E,W,H,c0);orig=D.run(D.prepare([]),witness=True)[1];pos={u:t for t,u in enumerate(orig)};det=lambda u,v:V[u][0]*V[v][1]-V[v][0]*V[u][1]
def swap_witness(h,v,t=None):
 lo=max(W[h][0],W[v][0]);hi=min(W[h][1],W[v][1])-1
 if t is not None:lo=max(lo,t);hi=min(hi,t)
 if lo>hi:return
 z=D.run(D.prepare([h,v]),set(range(lo,hi+1)),witness=True)
 if z is None:return
 c,pi=z;s=pi.index(h);other=pi[:s]+[v,h]+pi[s+2:];assert pi[s+1]==v and legal(pi,E,W)and legal(other,E,W);k=C(other,V,c0)
 assert c==C(pi,V,c0)and c-k==det(h,v)
 return dict(pair=[h,v],start=s,pre_word=pi,original_native_C=c,reversed_native_C=k,determinant=c-k,all_hard_affordable=max(c,k)<=B)
hits=[];band={u:k for k,t in enumerate(D.bands)for u in t};cand=lambda h:sorted([v for v in D.X if v not in(0,499)and det(h,v)!=0 and max(W[h][0],W[v][0])<min(W[h][1],W[v][1])],key=lambda v:(abs(pos[v]-pos[h]),v))
for h in H:
 good=[];candidates=cand(h)
 for v in candidates:
  if h==H[0]and good and band[v]!=band[good[0]['pair'][1]]:continue
  if h==H[0]and len(D.bands[band[v]])<2:continue
  z=swap_witness(h,v)
  if z and z['all_hard_affordable']:good.append(z)
  if len(good)>=(2 if h==H[0]else 1):break
 assert len(good)>=(2 if h==H[0]else 1),(h,len(good));hits+=good
assert hits[0]['pair'][1]!=hits[1]['pair'][1]and band[hits[0]['pair'][1]]==band[hits[1]['pair'][1]]
# Same-boundary arrows on physical native dates. Prefer hard-feasible in all four
# schedules; at least verify the geometric objection under actual W.
candlinks=[];prefix=0
for A,T in zip(D.bands,D.bands[1:]):
 prefix+=len(A)
 for i,(h,k)in enumerate(zip(H,H[1:])):
  t=i+prefix
  for u in A:
   for v in T:
    if (u,v)not in E or det(h,v)<=det(k,u):continue
    if all(W[x][0]<=t<t+1<=W[x][1]for x in(h,k,u,v)):candlinks.append((abs(pos[h]-t)+abs(pos[k]-t),h,k,u,v,t))
best=None
for _,h,k,u,v,t in sorted(candlinks):
 a=swap_witness(h,v,t);b=swap_witness(k,u,t)
 if not a or not b:continue
 cand=dict(cut_rank=t,raw_precedences=[[h,k],[u,v]],swaps=[a,b],determinant_lhs_rhs=[a['determinant'],b['determinant']],all_four_hard_affordable=a['all_hard_affordable']and b['all_hard_affordable'])
 if best is None:best=cand
 if cand['all_four_hard_affordable']:best=cand;break
assert best is not None
z={'B':B,'raw_sha256':sha,'forced_minimum_chain_under_original_W_and_B':hits,'actual_common_boundary_order_monge_contradiction':best};Path('native-hard-separation.json.gz').write_bytes(gzip.compress(json.dumps(z,separators=(',',':')).encode(),mtime=0))
print('forced',[(p['pair'],p['start'],p['determinant'])for p in hits]);print('order Monge',best['raw_precedences'],best['cut_rank'],best['determinant_lhs_rhs'],best['all_four_hard_affordable'],[(x['original_native_C'],x['reversed_native_C'])for x in best['swaps']])
