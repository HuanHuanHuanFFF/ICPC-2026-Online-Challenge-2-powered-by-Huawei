"""Verify all published affine cases and exact solver outputs without a compiler."""
from affine import *
from release import filename
FOLDER=HERE/'findings'/'affine'
def export():
    FOLDER.mkdir(exist_ok=True,parents=True)
    src=load('aff5')+load('v200qa')
    sols=[r for r in src if r['case'].startswith('aff')]
    cases=[json.loads((AFF/(name+'.json')).read_text()) for name,*_ in case_specs(2)]
    assert len(cases)==12 and len(sols)==60
    file=FOLDER/'certificates.jsonl'
    with file.open('w',encoding='ascii',newline='\n') as f:
        for c in cases:print(json.dumps(c,separators=(',',':')),file=f)
    table(FOLDER/'outcomes.csv',sols,'case version source_sha exe_sha status cost B score wall cpu peak_ws start stop'.split())
    (FOLDER/'orders.txt').write_bytes(''.join(r['case']+' '+r['version']+' '+' '.join(map(str,r['order']))+'\n' for r in sols).encode())
def verify():
    OUT.mkdir(exist_ok=True,parents=True)
    cert={r['name']:r for r in map(json.loads,(FOLDER/'certificates.jsonl').read_text().splitlines())}
    orders={}
    for line in (FOLDER/'orders.txt').read_text().splitlines():
        key,solver,*a=line.split()
        assert (key,solver) not in orders
        orders[key,solver]=list(map(int,a))
    data=list(csv.DictReader((FOLDER/'outcomes.csv').open()))
    assert len(orders)==len(data)==len(set((r['case'],r['version']) for r in data))==60
    versions=['AL262','A299','Area','V200','V200.1']
    hashes={v+'-raw':(build.PARENTS[v][1] if v in build.PARENTS else sha(filename(v))) for v in versions}
    assert set(cert)=={x[0] for x in case_specs(2)}
    passed=collections.Counter()
    for name,f,n,seed in case_specs(2):
        c=cert[name];raw=make_text(f,n,seed)
        raw=raw.replace(str(10**15).encode(),str(c['B']).encode(),1)
        assert build.sha(raw)==c['sha256'],(name,'generator mismatch. Check NumPy version.',np.__version__)
        path=casefile(name)
        if path.exists():assert path.read_bytes()==raw
        else:path.write_bytes(raw)
        if not path.with_suffix('.json').exists():
            dump(path.with_suffix('.json'),{k:c[k] for k in ['name','kind','n','seed','sha256','B','active','pairs','m','numpy']})
        z=bench.parse(path)
        assert z.B==c['B']==c['cost'] and certify(z,c)==(c['active'],c['pairs'])
        rows=[r for r in data if r['case']==name]
        assert set(r['version'] for r in rows)==set(hashes)
        for r in rows:
            v=r['version'];a=orders[name,v]
            s=bench.score(z,[x-1 for x in a])
            assert r['source_sha']==hashes[v] and r['status']==s['status'] and int(r['cost'])==s['cost']
            assert float(r['wall'])<5.0 and int(r['B'])==z.B and abs(s['score']-float(r['score']))<1.e-9
            if s['status']=='ok':
                assert s['cost']==z.B
                passed[v]+=1
            else:assert s['status']=='budget' and s['cost']>z.B
        print(name,n,z.B,c['active'],c['sha256'][:12],flush=True)
    print('valid',dict(passed),'of 12 each. Verified 12 integer dual certificates and 60 outputs.')
if __name__=='__main__':
    if '--export' in sys.argv:export()
    verify()
