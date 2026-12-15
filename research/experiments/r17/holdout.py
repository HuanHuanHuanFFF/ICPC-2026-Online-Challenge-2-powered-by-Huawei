"""One-time predeclared screen. Do not use outputs for further algorithm development."""
import csv,json,sys,subprocess,time
from pathlib import Path
from prepare import a,r,source,sha
from ledger import write
manifest=a/'shortlist.json'
def selected():
    pairs=[('131','past peak'),('166','round peak at freeze'),('180','earlier trajectory merge'),('174','delayed repairs'),('181','Mosaic risk control'),('166.1','budget repair'),('166.2','bound sharing'),('166.3','ancestor rescue')]
    for z in csv.DictReader((a/'online.csv').open(encoding='utf8')):
        if z['official'] and float(z['official'])>910.620 and z['version'][1:] not in dict(pairs):
            pairs.append((z['version'][1:],'new high'))
    return [dict(version=v,role=k,source=source(v).name,sha256=sha(source(v))) for v,k in pairs]
if 'lock' in sys.argv:
    assert not list(a.glob('checkHold*.csv'))
    with manifest.open('x',encoding='utf8') as f:json.dump(dict(inputs=sha(a/'holdout.json'),receipts=sha(a/'receipts.txt'),solvers=selected()),f,indent=2)
    print('sealed',sha(manifest))
if 'run' in sys.argv or 'check' in sys.argv:
    m=json.loads(manifest.read_bytes())
    assert m['inputs']==sha(a/'holdout.json')
    assert all(sha(r/'holdout'/x['name'])==x['sha256'] for x in json.loads((a/'holdout.json').read_bytes()))
    stats=[]
    for x in m['solvers']:
        v=x['version']
        assert sha(source(v))==x['sha256']
        tag='Hold'+v.replace('.','_')
        f=a/('check'+tag+'.csv')
        if 'run' in sys.argv and not f.exists():
            with (r/(tag+'.log')).open('xb') as out:
                subprocess.run([sys.executable,'-B','-u',a/'reviewfinal.py',source(v),tag,'holdout'],check=True,stdout=out,stderr=subprocess.STDOUT)
        rows=list(csv.DictReader(f.open()))
        assert len(rows)==17 and all(t['sha256']==x['sha256'] for t in rows)
        stats.append(dict(version=v,role=x['role'],tests=len(rows),valid=sum(t['status']=='valid' for t in rows),seconds_max=max(float(t['seconds']) for t in rows),peak_mib=max(float(t['peak_mib']) for t in rows),synthetic_sum12=round(sum(float(t['points']) for t in rows[5:]),5)))
        print(stats[-1],flush=True)
    write('holdout_summary.csv',stats)
