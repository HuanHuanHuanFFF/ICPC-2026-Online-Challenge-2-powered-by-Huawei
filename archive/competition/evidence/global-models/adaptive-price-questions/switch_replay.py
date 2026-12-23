"""Direct verification from literal original input, three literal fee tables,
and 250 physical six-order families. No theorem-construction code imported.
"""
import gzip,json,hashlib,struct
from collections import Counter
from pathlib import Path
from itertools import permutations
z=json.loads(Path('native-switch-207.json').read_text());root=Path('../rank-exchange-tariff')
rr=gzip.decompress((root/'one-arrow-before-500.in.gz').read_bytes());it=iter(rr.decode().splitlines());n,L,B=map(int,next(it).split());v=[tuple(map(int,next(it).split()))for _ in range(n)]
for q in range(2*n):assert len(next(it).split())==n
E={tuple(int(t)-1 for t in next(it).split())for _ in range(int(next(it)))};W=[tuple(int(t)-1 for t in next(it).split())for _ in range(n)];assert next(it,None)is None
T={};off=z['intercepts']
for key,f in [('x-before-y',root/'exact-after-slot-tariff-i64le.gz'),('y-before-x',Path('native-table-y-before-x-i64le.gz')),('scalar',Path('native-table-scalar-i64le.gz'))]:
 b=gzip.decompress(f.read_bytes());assert hashlib.sha256(b).hexdigest()==z['table_raw_sha'][key];T[key]=struct.unpack('<'+'q'*(n*n),b)
s={(i,j):c for i,j,c in z['raw_query_scalars']};x,y=z['x'],z['y'];B=z['true_hard_budget_for_all_lower_bound_witnesses'];counts=Counter();freq=Counter();targets=set();minreq=0
def verify(pi):
 ix={v:i for i,v in enumerate(pi)};assert len(ix)==n and all(ix[a]<ix[b]for a,b in E)and all(W[a][0]<=i<=W[a][1]for i,a in enumerate(pi))
 l=L;c=0
 for i in pi:Q,o,p,q=v[i];c+=l*p+q*o;l+=o
 k='x-before-y'if ix[x]<ix[y]else'y-before-x'
 assert c==off[k]+sum(T[k][n*a+i]for i,a in enumerate(pi));assert c==off['scalar']+sum(T['scalar'][n*a+i]for i,a in enumerate(pi))+sum(p for(a,b),p in s.items()if ix[a]<ix[b])
 return c
allrefs=json.loads(gzip.decompress(Path('all-250-original-triangles.json.gz').read_bytes()))
for a in allrefs:
 k=a['actual_start'];zz=a['z'];assert zz not in targets;targets.add(zz);pi=a['abc_word'];assert pi[k:k+3]==[x,y,zz]
 words=[pi[:k]+list(seq)+pi[k+3:]for seq in((x,y,zz),(y,zz,x),(zz,x,y),(x,zz,y),(zz,y,x),(y,x,zz))];cs=[verify(pi)for pi in words]
 assert cs==a['six_actual_C'] and max(cs)<=B;d=sum(cs[:3])-sum(cs[3:]);assert d!=0;freq[d]+=1;minreq=max(minreq,max(cs));counts['actual_hard_feasible_500_task_orders']+=6
 # Every other potential comparison is invariant across a consecutive triple,
 # hence only these three scalar coefficients can account for its contrast.
 assert s.get((x,y),0)+s.get((y,zz),0)-s.get((x,zz),0)==d
H=verify(z['explicit_higher_word']);assert H==z['explicit_higher_native_C']and H>B and minreq==B
req=min(len(allrefs),1+len(allrefs)-max(freq.values()));assert req==len(s)==z['necessary_and_sufficient_scalar_queries']==207
counts.update(one_original_order_strictly_above_B=1,different_three_task_native_contrasts=len(freq),maximum_equal_contrast_multiplicity=max(freq.values()),minimum_scalar_named_questions=req,table_switch_named_questions=1)
Path('switch-hard-replay.json').write_text(json.dumps(dict(counts=dict(counts),B=B,hard_rejected_control_C=H),indent=1)+'\n');print(dict(counts),B,H)
