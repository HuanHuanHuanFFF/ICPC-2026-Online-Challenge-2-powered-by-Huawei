"""Read-only check of selected reference improvements. Never runs the contest submission endpoint."""
from scan import *
from drive import run
import json
def confirm(tag):
    archive={r['case']:r for r in map(json.loads,(field/'frontier.jsonl').read_text().splitlines())}
    loc=out/('witness-'+tag);loc.mkdir(exist_ok=True)
    rows=read(out/(tag+'-wins.csv'));ok=[]
    src=root/'build/cf2291/files/local_scorer.cpp';exe=out/'official.exe'
    assert sha(src.read_bytes())=='b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e'
    if not exe.exists():assert not run(['g++','-O2','-std=c++17',str(src),'-o',str(exe)],40)
    for r in rows:
        c=r['case'];p=old/'cases'/(c+'.in')
        assert r['input_sha']==sha(p.read_bytes())==archive[c]['input_sha']
        z=bench.parse(p)
        start=bench.score(z,[i-1 for i in archive[c]['order']])
        check=bench.inspect(z,r['order'])
        assert check['status']=='ok' and start['status']=='ok'
        assert abs(start['score']-float(r['original']))<1.e-8
        assert abs(check['score']-float(r['score']))<1.e-8
        assert check['score']>start['score']+1.e-9
        f=loc/(c+'.out');f.write_text(r['order']+'\n',encoding='ascii')
        log=loc/(c+'.log')
        if not log.exists():
            assert not run([str(exe),str(p),str(f)],12,dest=log)
        values=dict(a.split(': ',1) for a in log.read_text().splitlines())
        assert values['valid']=='yes' and abs(float(values['points'])-check['score'])<2.e-9
        ok.append(dict(**r,verified=values['points'],rawC=check['cost'],rawG=check['quality'],rawE=check['E'],output_sha=sha(f.read_bytes())))
    save(out/(tag+'-verified.csv'),ok)
    print(tag,'verified',len(ok),sum(float(r['score'])-float(r['original']) for r in ok))
if __name__=='__main__':confirm(sys.argv[1])
