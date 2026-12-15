"""Re-score every recorded best permutation. Check that the final checkpoint matches stdout."""
import csv
import json
import math
from pathlib import Path
import re
import subprocess
import sys
from endpoints15 import components, movement


def evaluate(folder, scorer):
    run = folder/'result'
    with (run/'pairs.csv').open() as f:
        pairs = list(csv.DictReader(f))
    cfg = json.loads((run/'run.json').read_bytes())
    if len(pairs)!=cfg['repeats']*len(cfg['cases']):
        raise ValueError('missing pairs')
    folder.joinpath('snapshots').mkdir()
    rows = []
    for pair in pairs:
        name = pair['case']
        case = folder/'inputs'/name
        for role in ['base','trial']:
            stem = f"{pair['id']}-{pair['repeat']}.{role}"
            lines = (run/(stem+'.stderr')).read_text().splitlines()
            final = list(map(int,(run/(stem+'.out')).read_text().split()))
            endpoints = []
            for t, info in zip((0,500,1000,2000,4500),lines,strict=True):
                when,count,*order = info.split()
                elapsed,n = float(when),int(count)
                value = 0.
                if n:
                    if t and elapsed > t+1e-4:
                        raise ValueError('late sample')
                    path=folder/'snapshots'/f'{stem}-{t}.out'
                    path.write_text(' '.join(order)+'\n')
                    report = subprocess.check_output([scorer,case,path],text=True,timeout=15)
                    if 'valid: yes' not in report:
                        raise ValueError('invalid '+name)
                    value = float(re.search(r'^points: ([\d.]+)',report,re.M)[1])
                    order = list(map(int,order))
                    endpoints.append((value,order))
                diff=movement(order,final) if n else (None,)*3
                rows.append(dict(case=name,repeat=pair['repeat'],role=role,checkpoint=t or 'first',
                    last_ms=elapsed,records=n,score=value,edges_to_end=diff[0],
                    pairs_to_end=diff[1],prefix_to_end=diff[2]))
            list(components(case,endpoints))
            if endpoints and (endpoints[-1][1]!=final or abs(endpoints[-1][0]-float(pair[role]))>1e-7):
                raise ValueError('final answer changed after cutoff '+stem)
    return rows


if __name__=='__main__':
    data = evaluate(Path(sys.argv[1]),Path(sys.argv[2]).resolve())
    with Path(sys.argv[3]).open('x',encoding='utf8',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(data[0]),lineterminator='\n')
        w.writeheader()
        w.writerows(data)
    for t in ('first',500,1000,2000,4500):
        print(t,*[round(math.fsum(x['score'] for x in data if x['role']==r and x['checkpoint']==t),6)
                  for r in ('base','trial')])
