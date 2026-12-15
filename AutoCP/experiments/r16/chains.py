"""Interleaved production replay against three chain development graphs with verified 5s references."""
from pathlib import Path
import json,csv,ctypes,sys,hashlib,time
import subprocess as sp
def sig(f):return hashlib.sha256(f.read_bytes()).hexdigest()
if sys.argv[1]=='child':
    import random
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    folder=Path.cwd()
    sequence=list(sorted(folder.glob('V*.cpp')))
    for src in sequence:
        sp.run(['g++','-O2','-std=gnu++23',src,'-o',src.with_suffix('.exe')],check=True,timeout=100)
    cases=sorted(folder.glob('*.in'))
    order=[(s,k) for s in sequence for k in cases]
    random.Random(121559).shuffle(order)
    for rep,calls in enumerate([order,order[::-1]]):
        for s,k in calls:
            if time.time()+15>1797301248 or Path('STOP').exists():sys.exit(3)
            out=folder/(s.stem+'-'+k.stem+'-'+str(rep)+'.out')
            tic=time.perf_counter()
            with k.open('rb') as inp,out.open('xb') as dst:sp.run([s.with_suffix('.exe')],stdin=inp,stdout=dst,timeout=7,check=True)
            elapsed=time.perf_counter()-tic
            check=sp.check_output([folder/'score.exe',k,out],text=True,timeout=10)
            assert 'valid: yes' in check
            print(json.dumps(dict(version=s.stem,sha=sig(s),case=k.stem,rep=rep,score=float(check.split()[-1]),seconds=elapsed,file=out.name)),flush=True)
    sys.exit()
from prepare import a,d,r,source
sys.path[:0]=[str(r.parent/'r15'),str(a.parent/'reference15')]
from box import launch,wait
from analyze import Instance,edges
def prep(w):
    (w/'chains.py').write_bytes(Path(__file__).read_bytes())
    (w/'score.exe').write_bytes((r.parent/'score.exe').read_bytes())
    for s in ids:(w/('V'+s+'.cpp')).write_bytes(source(s).read_bytes())
    for x in ('0','1','143'):(w/('chains'+x+'.in')).write_bytes((r.parent/('bench'+x+'-chains.in')).read_bytes())
ids=sys.argv[2:]
label='R16Chains'+sys.argv[1]
p=d/label
i,o,proc=launch(label,['chains.py','child'],prep)
models={};ref={}
for key in ('chains0','chains1','chains143'):
    models[key]=Instance(p/(key+'.in'))
    where=(d/'R16Ref1' if key=='chains0' else d/'R16Ref2')
    name='chains' if key=='chains0' else key
    data=[json.loads(f.read_bytes()) for f in where.glob(name+'-*.json')]
    assert len(data)==77
    short=max((z for z in data if z['budget']==5),key=lambda z:z['score'])
    long=max((z for z in data if z['budget']>=100),key=lambda z:z['score'])
    file=where/('{case}-{group}-{restart}-{budget}.out'.format(**long))
    ref[key]=short,long,edges(list(map(int,file.read_bytes().split())))
with (a/(label+'.csv')).open('x',newline='') as file:
    wr=None
    for raw in o:
        row=json.loads(raw)
        m=models[row['case']]
        z=source(row['version'][1:])
        assert sig(z)==row['sha']
        pi=list(map(int,(p/row['file']).read_bytes().split()))
        c,g,risk,v=m.evaluate(pi)
        assert abs(v-row['score'])<1e-7
        short,long,target=ref[row['case']]
        row.update(cost=c,quality_with_gain=g,risk=risk,ratio=c/m.B,shared_long=len(target&edges(pi)),gap_short60=v-short['score'],gap_long=v-long['score'])
        if not wr:
            wr=csv.DictWriter(file,fieldnames=list(row),lineterminator='\n');wr.writeheader()
        wr.writerow(row);file.flush()
        print(row['version'],row['case'],round(v,5),flush=True)
ret=wait(proc)
assert ret==0,ret
