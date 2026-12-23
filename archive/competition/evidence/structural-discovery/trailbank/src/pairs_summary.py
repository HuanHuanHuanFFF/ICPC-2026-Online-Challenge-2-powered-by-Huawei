import csv,collections,json
from pathlib import Path
D=Path(__file__).resolve().parents[1];s=list(csv.DictReader((D/'raw/pair_scores.csv').open()));g=collections.defaultdict(collections.Counter)
for z in s:
 for k,v in z.items():
  if k!='id' and k!='label' and k!='method':g[z['label']+'_'+z['method']][k]+=int(v)
j=dict(g);(D/'raw/pair_summary.json').write_text(json.dumps(j,indent=2)+'\n');print(j)
