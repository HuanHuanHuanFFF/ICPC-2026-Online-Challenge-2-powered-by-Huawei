"""Literal certificate verification only. Quadratic all-ordered-pair invoice,
not the generator's adjacent update or its linear prefix evaluation."""
import gzip,json,hashlib
from itertools import combinations
from pathlib import Path
r=json.loads(gzip.decompress(Path('five-budget-stars.json.gz').read_bytes()));raw=gzip.decompress((Path('..')/'native-clock-basis'/'five-clock-native-500.in.gz').read_bytes())
assert hashlib.sha256(raw).hexdigest()==r['unchanged_native_input_sha256'];rows=raw.decode().splitlines();n,L,B=map(int,rows[0].split());V=[list(map(int,t.split()))for t in rows[1:n+1]];k=1+3*n;ne=int(rows[k]);edge=[tuple(int(x)-1 for x in t.split())for t in rows[k+1:k+1+ne]];W=[tuple(int(x)-1 for x in t.split())for t in rows[k+1+ne:]];assert B==r['B']and len(W)==n
O=[t[1]for t in V];P=[t[2]for t in V];fixed=L*sum(P)+sum(u*t[3]for u,t in zip(O,V))
def price(p):
 assert len(set(p))==n and set(p)==set(range(n));a={u:t for t,u in enumerate(p)}
 assert all(a[u]<a[v]for u,v in edge)and all(s<=a[u]<=t for u,(s,t)in enumerate(W))
 return fixed+sum(O[u]*P[v]for i,v in enumerate(p)for u in p[:i])
out={}
for g,rr in r['chosen'].items():
 ps=[]
 for z in rr:
  p=z['original_word'];s=z['monitor_old_pos'];t=z['monitor_new_pos'];h=z['monitor'];x=z['outsider'];assert p[s]==h and p[t]==x and abs(s-t)==1;q=p[:];q[s],q[t]=q[t],q[s]
  a,b=price(p),price(q);assert (a,b)==(z['C_before'],z['C_after'])
  if g=='hard_membership':assert (a<=B)!=(b<=B)
  else:assert a!=b and max(a,b)<=B
  ps.append((h,x))
 expr=sorted({x for e in ps for x in e});works=[]
 for k in range(6):
  for A in combinations(expr,k):
   if all(a in A or b in A for a,b in ps):works.append(list(A))
 assert works==[[1,2,3,4,5]];out[g]=dict(selected_raw_edges=len(ps),repriced_full_native_words=2*len(ps),all_covers_size_at_most_five_on_witness_vertices=works)
print(json.dumps(out,indent=1))
