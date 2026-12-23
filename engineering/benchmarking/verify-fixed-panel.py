"""Only Python stdlib and raw decimal score matrix; verifies all refutations."""
import json,csv,hashlib
from decimal import Decimal as D
from pathlib import Path
H=Path(__file__).resolve().parents[2]/'archive/competition/evidence/validation/family-mixture-consistency'
M=H.parent/'closed-loop-panel/archive-first-family/balanced-126.csv';data=json.loads((H/'result.json').read_bytes());assert hashlib.sha256(M.read_bytes()).hexdigest()==data['sha'];rows=list(csv.DictReader(M.open()));F=data['families'];A={(r['name'],r['family']):D(r['local_original_score'])for r in rows};Y={r['name']:D(r['online_total_points'])for r in rows};simple=[float(A['BreezeDock',f]-A['KeystonePocket',f])for f in F];assert max(simple)<-.011 and Y['BreezeDock']-Y['KeystonePocket']==D('.824')
for b,v in data['tests'].items():
 a=v['integer_certificate'];w=a['weights'];tot=sum(r['w']for r in w)
 for r in w:assert r['w']>0 and isinstance(r['w'],int)and Y[r['better']]-Y[r['worse']]>=D(b)and Y[r['better']]>Y[r['worse']]
 errs=[]
 for i,f in enumerate(F):
  exact=sum(r['w']*(A[r['better'],f]-A[r['worse'],f])for r in w);up=D(a['integer_weighted_family_differences_1e9'][i]+a['outward_error_per_family_1e9'])/D(10**9);assert exact<=up<0;errs.append(float(-up/tot/2))
 assert abs(min(errs)-a['certified_radius_per_source_points'])<1e-12
print(json.dumps(dict(data_sha=data['sha'],direct_pair=dict(official_gap=.824,six_local_true_delta=simple),independent_certificates=len(data['tests'])),indent=1))
