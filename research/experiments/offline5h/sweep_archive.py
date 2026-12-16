"""Verify the one-exception artifacts. Use --duals to regenerate all per-slot duals."""
from sweep import *
from release import filename
PUBLISH=HERE/'findings'/'sweep'
def export():
    PUBLISH.mkdir(exist_ok=True,parents=True)
    cases=[json.loads(p.read_text()) for p in sorted(SW.glob('one*.json'))]
    out=[r for r in load('one7')+load('v202qa') if r['case'].startswith('one')]
    assert len(cases)==12 and len(out)==48
    with (PUBLISH/'cases.jsonl').open('w',encoding='ascii',newline='\n') as f:
        for c in cases:print(json.dumps(c,separators=(',',':')),file=f)
    fields='case version source_sha exe_sha status cost B score wall cpu peak_ws start stop'.split()
    table(PUBLISH/'outcomes.csv',out,fields)
    (PUBLISH/'orders.txt').write_bytes(''.join(r['case']+' '+r['version']+' '+' '.join(map(str,r['order']))+'\n' for r in out).encode())
def verify_archive(duals):
    SW.mkdir(exist_ok=True,parents=True);OUT.mkdir(exist_ok=True,parents=True)
    if duals:compile_cert()
    cases={c['case']:c for c in map(json.loads,(PUBLISH/'cases.jsonl').read_text().splitlines())}
    out=list(csv.DictReader((PUBLISH/'outcomes.csv').open()))
    orders={}
    for line in (PUBLISH/'orders.txt').read_text().splitlines():
        name,v,*q=line.split()
        assert (name,v) not in orders
        orders[name,v]=list(map(int,q))
    assert len(out)==len(orders)==48 and len(cases)==12
    good=collections.Counter()
    for name,f,n,seed in case_specs(2):
        name=name.replace('aff','one')
        c=cases[name]
        d,x,old,new=make_exception(f,n,seed)
        assert x==c['exception'] and old==c['old'] and new==c['new']
        if duals:
            cert=solve_checked(d);assert cert and not cert['uncertain']
            for k in ['cost','exception','valid','slots','missing','uncertain']:assert c[k]==cert[k]
            if c['cert_sha']!=cert['cert_sha']:print(name,'different dual witness, reverified')
        raw=d.replace(str(10**15).encode(),str(c['cost']).encode(),1)
        assert build.sha(raw)==c['sha256']
        p=casefile(name)
        if p.exists():assert p.read_bytes()==raw
        else:p.write_bytes(raw)
        if not p.with_suffix('.json').exists():dump(p.with_suffix('.json'),{k:c[k] for k in ('case','n','kind','seed','B','m','sha256')})
        z=bench.parse(p)
        assert c['cost']==c['B']==z.B and bench.score(z,[v-1 for v in c['order']])['cost']==z.B
        rows=[r for r in out if r['case']==name]
        assert {r['version'] for r in rows}=={'V200-raw','V200.1-raw','V202-raw','V202.1-raw'}
        for r in rows:
            v=r['version'];a=orders[name,v]
            assert r['source_sha']==sha(filename(v.removesuffix('-raw')))
            t=bench.score(z,[i-1 for i in a])
            assert t['status']==r['status'] and int(r['cost'])==t['cost'] and abs(t['score']-float(r['score']))<1.e-9 and int(r['B'])==z.B
            if t['status']=='ok':
                assert t['cost']==z.B;good[v]+=1
            else:assert t['status']=='budget'
    print('one-exception',len(cases),'inputs',len(out),'outputs',dict(good),'full slot duals recomputed',duals)
if __name__=='__main__':
    if '--export' in sys.argv:export()
    verify_archive('--duals' in sys.argv)
