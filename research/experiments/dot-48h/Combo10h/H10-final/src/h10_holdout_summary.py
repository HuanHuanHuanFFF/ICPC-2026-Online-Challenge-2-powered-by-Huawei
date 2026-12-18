from pathlib import Path
import json,statistics,sys,math
P=Path('evidence/h10-independent')
rows=[json.loads(s)for p in sorted(P.glob('run-*.jsonl'))for s in p.read_text().splitlines()]
base='Flex'
comparison=[('Flex-repeat',base),('Companion',base),('Corridor',base),('Taxed',base),
            ('Companion','Companion-hold'),('Corridor','Corridor-hold')]
a={}
for k,v in comparison:
 z={row['case']['path']+':'+str(row['random_seed']):row['arms'][k]['score']-row['arms'][v]['score']
    for row in rows if k in row['arms'] and row['arms'][k]['valid'] and row['arms'][v]['valid']}
 b=list(z.values());a[k+'/'+v]=dict(n=len(b),w=sum(x>1e-10 for x in b),l=sum(x<-1e-10 for x in b),
   mean=statistics.mean(b)if b else None,min=min(b,default=None),max=max(b,default=None),delta=z)
q=dict(n_matched=len(rows),n_arms=sum(len(r['arms'])for r in rows),
    legal=sum(x['valid']for r in rows for x in r['arms'].values()),
    score_diffs=a)
(P/'summary.json').write_text(json.dumps(q,indent=2)+'\n')
print(json.dumps({k:{i:j for i,j in v.items()if i!='delta'}for k,v in a.items()}))
