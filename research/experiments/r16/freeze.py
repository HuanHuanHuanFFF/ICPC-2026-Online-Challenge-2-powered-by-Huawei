"""Fresh instances, generated exactly once. No file from the holdout used during research."""
from pathlib import Path
from secrets import randbits
import sys,json,hashlib,csv
from prepare import a,r
sys.path.insert(0,str(a.parent/'core13'))
import cases
for role in ('recheck','holdout'):
    dest=r/role
    dest.mkdir()
    seed=randbits(53)
    manifest=[]
    for f in cases.FAMILIES:
        row=cases.generate(f,seed,dest)
        b=(dest/row['name']).read_bytes()
        assert hashlib.sha256(b).hexdigest()==row['sha256']
        lines=b.splitlines()
        n=row['n']
        assert max(float(x) for l in lines[n+1:2*n+1] for x in l.split())<=100
        assert max(float(x) for l in lines[2*n+1:3*n+1] for x in l.split())<=1
        manifest.append(row)
    (a/(role+'.json')).write_text(json.dumps(manifest,indent=2))
    print(role,seed,len(manifest))
