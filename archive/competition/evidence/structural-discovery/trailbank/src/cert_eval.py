import csv,collections,json
from pathlib import Path
D=Path(__file__).resolve().parents[1];rr=[];sums=collections.Counter()
for i in range(10):
 rows=list(csv.DictReader((D/f'out/fib-{i}-cert.csv').open()));r=collections.Counter()
 for a in rows:
  r['domains']+=1
  for k in ['reachable','budget_infeasible','no_gain_cert','global_domain_opt','positive','expired']:r[k]+=int(a[k])
  if int(a['reachable']) and not int(a['budget_infeasible']) and int(a['global_domain_opt']) and not int(a['positive']):r['non_improvement_by_exact_opt']+=1
  if int(a['reachable'])and not int(a['no_gain_cert'])and not int(a['global_domain_opt']) and not int(a['positive']):r['undecided']+=1
  if int(a['positive']) and int(a['no_gain_cert']):raise ValueError('proof contradicted')
 r['best_gain']=max(0,max((float(a['delta']) for a in rows),default=0));rr.append({'id':i,**r})
 for k,v in r.items():
  if k!='best_gain':sums[k]+=v
(D/'raw/cert_summary.json').write_text(json.dumps(dict(by_graph=rr,total=sums),indent=2)+'\n');print(sums)
