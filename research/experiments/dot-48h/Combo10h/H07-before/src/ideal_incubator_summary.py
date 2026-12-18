"""Turn moved, frozen solver runs into aggregate alternate-seed continuation evidence."""
from pathlib import Path
import json,re,statistics
root=Path('batches/IdealIncubator-Compare')
rows=list(map(json.loads,(root/'runs.jsonl').read_text().splitlines()))
stats={}
for name in ['clone','global','live']:
 z=[r['arms']['bin/idealincubator-'+name] for r in rows]
 t=[]
 for a in z:
    line=re.search(r'INCUBATOR.*',a['trace'])[0].split()[1:]
    t.append(dict(zip(line[::2],map(float,line[1::2]))))
 stats[name]={'total':len(t),'legal':sum(a['valid']for a in z),'entered':sum(x['entered']for x in t),
             'started_below_parked_root':sum(x['beganLower']for x in t),'beat_parked_root_during_phase':sum(x['passed']for x in t),
             'different_prefix_at_n_over_2_from_parked':sum(x['keptDifferent']for x in t),
             'phase_cpu_median':statistics.median(x['seconds']for x in t),
             'mean_initial_log_score_gap':statistics.mean(x['initGap']for x in t)}
(root/'phase-summary.json').write_text(json.dumps(stats,indent=2)+'\n');print(json.dumps(stats))
