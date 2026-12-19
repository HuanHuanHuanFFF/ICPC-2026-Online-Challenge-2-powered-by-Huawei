from pathlib import Path
import gzip,json,hashlib
from collections import Counter
Z=json.loads(Path('local-parity-500.json').read_text());src0=None
for tag,B in [('exact-low',Z['true_Cmin_among_six']),('all-six',Z['true_Cmax_among_six'])]:
 src=gzip.decompress(Path(f'local-parity-{tag}.in.gz').read_bytes());assert hashlib.sha256(src).hexdigest()==Z['raw_sha256'][tag];lines=src.splitlines()
 if src0 is not None:assert lines[1:]==src0
 src0=lines[1:];it=iter(lines);n,L,bb=map(int,next(it).split());assert bb==B;raw=[tuple(map(int,next(it).split()))for _ in range(n)];QN=sum(z[0]for z in raw)
 assert all(all(int(float(v)*1000)==0 for v in next(it).split())for _ in range(2*n));E={tuple(int(z)-1 for z in next(it).split())for _ in range(int(next(it)))};w=[tuple(int(z)-1 for z in next(it).split())for _ in range(n)];assert next(it,None)is None
 cash={};ows={k:tuple(v)for k,v in Z['source_full_orders'].items()}
 for k,pi in ows.items():
  pos={u:t for t,u in enumerate(pi)};assert len(pos)==len(pi)==n and all(a<=pos[u]<=b for u,(a,b)in enumerate(w))and all(pos[a]<pos[b]for a,b in E)
  c=L*sum(y[2]for y in raw)+sum(z[1]*z[3]for z in raw)+sum(raw[a][1]*raw[b][2]for i,a in enumerate(pi)for b in pi[i+1:]);assert c==Z['source_invoices'][k];cash[k]=c
 lo=min(cash.values());hi=max(cash.values());zp=[pi for k,pi in ows.items()if cash[k]==hi];zm=[pi for k,pi in ows.items()if cash[k]==lo];r=Z['r']
 # Independent equivalence check via all maximal windows only. Every shorter subset of diameter ≤r is a projection of one.
 for st in range(n-r):
  assert Counter(pi[st:st+r+1]for pi in zp)==Counter(pi[st:st+r+1]for pi in zm)
 assert ([sum(c<=B for c in cash.values()),len(E),QN]==([3,234,500]if tag=='exact-low'else[6,234,500]))
print(json.dumps(dict(independent_raw_inputs=2,native_words_repriced_twice=12,all_pairs_native_invoice_per_word=n*(n-1)//2,maximal_labeled_observation_windows_per_budget=n-r,smaller_intervals_certified_by_projection=True,lower_B_passing=3,higher_B_passing=6,hard_boolean_obstruction_verified=True,guaranteed_original_feasible=True),indent=2))
