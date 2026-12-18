"""Optional AL262 + Stitch standalone experiment. Only writes under the ignored local workspace."""
from mkprobe import *
from tail import integrate
sys.path.insert(0,str(here.parents[1]/'core13'))
import pack
def digest(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def build():
    plain=integrate(raw())
    plain=first(plain,'#include <memory>','')
    plain=first(plain,'#include <cassert>','#include <cassert>\n#include <memory>')
    src=out/'tail-source.cpp';src.write_bytes(plain.encode())
    packed=pack.shorten(src.read_bytes(),compact=True,single=True,limit=65000)
    target=out/'tail-test.cpp';target.write_bytes(packed)
    assert len(packed)+packed.count(b'\n')<=65535 and packed.isascii()
    assert all(x not in packed for x in [b'fopen(',b'getenv(',b'system(',b'cuda'])
    for f in [src,target]:
        with f.open('rb') as fi:
            assert not run(['g++','-x','c++','-std=gnu++23','-DNDEBUG','-O2','-S','-','-o',str(f.with_suffix('.s'))],60,fi)
    assert src.with_suffix('.s').read_bytes()==target.with_suffix('.s').read_bytes()
    exe=out/'tail-test.exe'
    assert not run(['g++','-std=gnu++23','-O2',str(target),'-o',str(exe)],60)
    rec=dict(source=digest(src),packed=digest(target),exe=digest(exe),assembly=digest(src.with_suffix('.s')),lf=len(packed),crlf=len(packed)+packed.count(b'\n'))
    print(rec);(out/'tail-build.json').write_text(json.dumps(rec,indent=2)+'\n')
def run_sample():
    dst=out/'standalone';dst.mkdir(exist_ok=True)
    prefix=out/'tail-test.exe'
    rows=[]
    scorer=out/'official.exe'
    for case in ['smoke0-zero1','dev0-chains8480','dev0-blocky480','dev0-dense480','dev0-mixedScale440','aff0-uniform440']:
        p=old/'cases'/(case+'.in');answer=dst/(case+'.out');log=dst/(case+'.log')
        with p.open('rb') as f:assert not run([str(prefix)],10,f,answer)
        info=json.loads(ledger.read_text().splitlines()[-1])
        rc=run([str(scorer),str(p),str(answer)],12,dest=log)
        values=dict(a.split(': ',1) for a in log.read_text().splitlines())
        assert (rc==0 and values['valid']=='yes') or (case=='aff0-uniform440' and rc==1 and values['reason']=='token-cost budget exceeded')
        if case=='smoke0-zero1':assert answer.read_text().strip()=='1'
        rec=dict(case=case,rc=rc,valid=values['valid'],reason=values.get('reason',''),points=values['points'],wall=info['wall'],cpu=info['cpu'],peak=info['peak'],input=digest(p),output=digest(answer),source=digest(out/'tail-test.cpp'))
        rows.append(rec);print(rec)
    import csv
    with (out/'standalone.csv').open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
if __name__=='__main__':
    if '--build' in sys.argv:build()
    if '--run' in sys.argv:run_sample()
