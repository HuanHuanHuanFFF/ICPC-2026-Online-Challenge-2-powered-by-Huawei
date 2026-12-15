"""Capture real strategy code, checkpoint metadata scalars, and subsequent parent selection only."""
from prepare import a,r,d,sha
from ledger import lines,write
import json,shutil
rows=[]
for lane in ['E','G','G4','E2','G2','E3','G3','E4']:
    base=d/('R17'+lane)
    if not base.exists():continue
    until=min((x['at'] for x in lines(base.with_suffix('.audit')) if 'failed' in x or 'guard' in x),default=float('inf'))
    samples=lines(base/'parents.jsonl')
    changes=[x for x in lines(base/'meta.jsonl') if x['at']<until and x['event']=='returned' and x['before']!=x['after']]
    for i,x in enumerate(changes,1):
        f=base/f'run/sky/search/iteration_{i}/code.py'
        m=f.with_name('metadata.json')
        meta=json.loads(m.read_bytes()) if m.exists() else {}
        after=[t for t in samples if x['at']<=t['at']<until and t['strategy']==x['after']]
        if f.is_file():
            target=a/f'strategy-{lane}-{i}.py.txt'
            shutil.copyfile(f,target)
        rows.append(dict(lane=lane,iteration=x['iteration'],old=x['before'],new=x['after'],later_samples=len(after),next_parent=after[0]['sha256'] if after else '',strategy_score=meta.get('combined_score') if meta.get('pending_score') is False else None,window_start=meta.get('metrics',{}).get('search_window_start_score'),window_end=meta.get('metrics',{}).get('search_window_end_score'),pending=meta.get('pending_score'),artifact=target.name if f.exists() else '',sha256=sha(f) if f.exists() else ''))
write('strategy.csv',rows)
print([(x['lane'],x['later_samples'],x['strategy_score']) for x in rows])
