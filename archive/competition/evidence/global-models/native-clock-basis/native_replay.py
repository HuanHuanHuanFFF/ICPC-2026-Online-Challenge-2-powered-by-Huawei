"""Standalone stdlib replay from literal raw instance, first-principles true DP
and actual words only. No generated coefficient tables, price fit, cut or scipy."""
import gzip,hashlib,json
from pathlib import Path
from collections import Counter
from native_read import parse,C,legal
from literal_native_dp import DP
V,E,W,B,c0,sha=parse();su=json.loads(Path('five-clock-summary.json').read_text());H=su['zero_based_landmarks'];assert sha==su['raw_input_uncompressed_sha256'];N=len(V);D=DP(V,E,W,H,c0);st=Counter()
# Independent physical invoice directly from (already unordered-admissible) clock counts.
OO=[0];PP=[0]
for u in D.X:OO.append(OO[-1]+V[u][0]);PP.append(PP[-1]+V[u][1])
const=c0+C(D.X,V,0)+C(H,V,0)
def intrinsic(pi):
 at={u:i for i,u in enumerate(pi)}
 return const+sum(V[h][1]*OO[at[h]-j]+V[h][0]*(PP[-1]-PP[at[h]-j])for j,h in enumerate(H))
dat=gzip.decompress(Path('native-closure-results.json.gz').read_bytes());assert hashlib.sha256(dat).hexdigest()==su['native_records_uncompressed_sha256'];ls=json.loads(dat);modes={}
for d in ls:
 g=d['gap'];ty=d['type'];P=su['groups'][ty]['labels'];k=(ty,g)
 if k not in modes:modes[k]=D.prepare(P,g if ty=='two-external'else None)
 z=D.run(modes[k],d['clock']);assert z==d.get('C');st['all_literal_DP_comparisons']+=1
 if z is None:st['infeasibilities']+=1;continue
 pi=d['native_word'];assert legal(pi,E,W)and intrinsic(pi)==C(pi,V,c0)==z
 if P:
  t=pi.index(P[0]);assert pi[t:t+len(P)]==P and(d['clock']is None or d['clock']==t)
  if ty=='two-external':assert sum(pi.index(h)<t for h in H)==g
 st['literal_primal_and_native_feereplays']+=1
pressure=json.loads(gzip.decompress(Path('native-hard-separation.json.gz').read_bytes()));assert pressure['raw_sha256']==sha and pressure['B']==B
# Raw reachability is recomputed explicitly (500 start BFS), not inferred by numeric IDs.
out=[[]for i in V]
for u,v in E:out[u].append(v)
allreach=[]
for i in range(N):
 q=[i];seen={i}
 for u in q:
  for v in out[u]:
   if v not in seen:seen.add(v);q.append(v)
 allreach.append(seen-{i})
def inc(u,v):return v not in allreach[u]and u not in allreach[v]
def verify_swap(x):
 a,b=x['pair'];t=x['start'];p=x['pre_word'];q=p[:t]+[b,a]+p[t+2:]
 assert p[t:t+2]==[a,b]and legal(p,E,W)and legal(q,E,W)and inc(a,b)
 c=C(p,V,c0);d=C(q,V,c0);assert intrinsic(p)==c and intrinsic(q)==d and (c,d)==(x['original_native_C'],x['reversed_native_C'])
 assert c-d==x['determinant']==V[a][0]*V[b][1]-V[b][0]*V[a][1]!=0 and max(c,d)<=B
 st['genuine_budget_swap_words_repriced']+=2
z=pressure['forced_minimum_chain_under_original_W_and_B']
for x in z:verify_swap(x)
v,w=[x['pair'][1]for x in z[:2]];assert v!=w and inc(v,w)and z[0]['pair'][0]==z[1]['pair'][0]==H[0]
assert {a['pair'][0]for a in z}==set(H)and all(inc(H[0],x['pair'][1])for x in z);assert all(b in allreach[a]for a,b in zip(H,H[1:]))
o=pressure['actual_common_boundary_order_monge_contradiction'];(a,b),(u,v)=o['raw_precedences'];assert (a,b)in E and(u,v)in E
for x in o['swaps']:verify_swap(x);assert x['start']==o['cut_rank']
assert [x['pair']for x in o['swaps']]==[[a,v],[b,u]]and o['swaps'][0]['determinant']>o['swaps'][1]['determinant']
print(json.dumps(dict(st),indent=1))
