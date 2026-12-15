"""Recompute score components, order changes and resource limits from an isolated duel."""
import csv
import hashlib
import json
import sys
from pathlib import Path
from endpoints15 import compare, summary


def audit(folder):
    result = folder/'result'
    cfg = json.loads((result/'run.json').read_bytes())
    hashes = json.loads((result/'hashes.json').read_bytes())
    cases = cfg['cases']
    def check(path, sha):
        if hashlib.sha256(path.read_bytes()).hexdigest() != sha:
            raise ValueError('hash mismatch ' + path.name)
    for role in ('base','trial'):
        check(result/(role+'.cpp'), hashes[role])
    for name, sha in zip(cases, hashes['cases'], strict=True):
        check(folder/'inputs'/name, sha)
    memory = [json.loads(s) for s in (folder/'memory.jsonl').read_text().splitlines()]
    peaks = {r['output']:r['mib'] for r in memory}
    count = len(cases)*cfg['repeats']
    if len(peaks)!=2*count or len(memory)!=2*count:
        raise ValueError('missing or duplicate peak measurements')
    seen, rows = set(), []
    with (result/'pairs.csv').open() as f:
        for record in csv.DictReader(f):
            idx, rep = int(record['id']),int(record['repeat'])
            key = idx,rep
            first = 'base' if (rep%4 in (0,3)) == (idx%2==0) else 'trial'
            if (key in seen or not 0<=rep<cfg['repeats'] or not 0<=idx<len(cases)
                    or cases[idx]!=record['case'] or first!=record['first']):
                raise ValueError('pair index or order')
            seen.add(key)
            def endpoint(role):
                target = result/f'{idx}-{rep}.{role}.out'
                status = record[role+'_status']
                if peaks[target.name] > 256:
                    return 'memory',0.,[]
                order = list(map(int,target.read_bytes().split())) if status=='valid' else []
                return status,float(record[role]),order
            row = compare(folder/'inputs'/cases[idx],endpoint('base'),endpoint('trial'))
            row.update(repeat=rep,first=first)
            for role in ('base','trial'):
                row[role+'_mib'] = peaks[f'{idx}-{rep}.{role}.out']
                row[role+'_sec'] = float(record[role+'_sec'])
            rows.append(row)
    if len(rows)!=count:
        raise ValueError('incomplete duel')
    return rows


if __name__=='__main__':
    data = audit(Path(sys.argv[1]))
    print(json.dumps(summary(data),indent=2))
    with Path(sys.argv[2]).open('x',encoding='utf8',newline='') as f:
        writer = csv.DictWriter(f,fieldnames=list(data[0]),lineterminator='\n')
        writer.writeheader()
        writer.writerows(data)
