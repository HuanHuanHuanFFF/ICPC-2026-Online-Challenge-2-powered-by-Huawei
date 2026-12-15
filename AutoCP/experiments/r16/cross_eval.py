"""Controlled interleaving of archive programs and no-gate ablation on fixed inputs."""
from pathlib import Path
import sys,time,json,subprocess as sp,ctypes,csv,random
if sys.argv[1]=='child':
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    root=Path.cwd()
    codes=list(sorted(root.glob('*.cpp')))
    for f in codes:
        sp.run(['g++','-O2','-std=gnu++23',f,'-o',f.with_suffix('.exe')],timeout=100,check=True)
    inputs=list(sorted(root.glob('*.in')))
    plan=[(f,c) for f in codes for c in inputs]
    random.Random(213157).shuffle(plan)
    for rep in range(int(sys.argv[2])):
        if rep and rep%2==0:random.Random(rep+878).shuffle(plan)
        for f,c in (plan if rep%2==0 else plan[::-1]):
            if (root/'STOP').exists() or time.time()>1797301220:sys.exit(3)
            fn=root/f'{f.stem}-{c.stem}-{rep}.out'
            tic=time.perf_counter()
            with c.open('rb') as inp,fn.open('xb') as out:sp.run([f.with_suffix('.exe')],stdin=inp,stdout=out,timeout=8,check=True)
            elapsed=time.perf_counter()-tic
            info=sp.check_output([root/'score.exe',c,fn],text=True,timeout=15)
            valid='valid: yes' in info
            if root.name!='R16Repeat':assert valid
            print(json.dumps(dict(solver=f.stem,case=c.name,rep=rep,elapsed=elapsed,output=fn.name,points=float(info.split()[-1]) if valid else None)),flush=True)
    sys.exit()
from prepare import a,r,d,source,sha
sys.path[:0]=[str(r.parent/'r15'),str(a.parent/'reference15')]
from box import launch,wait
from analyze import Instance
label='R16'+sys.argv[1]
codes={('V'+n if n[0].isdigit() else n):(source(n) if n[0].isdigit() else r/'main'/(n+'.cpp')) for n in sys.argv[3:]}
inputs={key:r.parent/(key+'.in') for key in ['bench0-chains','bench1-chains','bench143-chains','bench0-tight','bench0-wide']}
if label=='R16Diversity':
    inputs={k:v for k,v in inputs.items() if k.endswith('-chains')}
if label=='R16Repeat':
    inputs={}
    for row in json.loads((a/'recheck.json').read_bytes()):
        f=r/'recheck'/row['name']
        assert sha(f)==row['sha256']
        inputs[f.stem]=f
def prep(w):
    for tag,f in codes.items():(w/(tag+'.cpp')).write_bytes(f.read_bytes())
    for key,c in inputs.items():(w/(key+'.in')).write_bytes(c.read_bytes())
    for f in [r.parent/'score.exe',Path(__file__)]: (w/f.name).write_bytes(f.read_bytes())
i,o,proc=launch(label,['cross_eval.py','child',sys.argv[2]],prep)
cases={f.name:Instance(f) for f in inputs.values()}
with (a/(label+'.csv')).open('x',newline='') as dest:
    wr=None
    for raw in o:
        z=json.loads(raw)
        x=cases[z['case']]
        seq=list(map(int,(d/label/z['output']).read_bytes().split()))
        if z['points'] is None:
            try:x.evaluate(seq)
            except ValueError:pass
            else:raise AssertionError('inconsistent scorers')
            s=0
            z.update(cost='',quality='',risk='',c_over_b='',sha=sha(codes[z['solver']]))
        else:
            c,g,e,s=x.evaluate(seq)
            assert abs(z['points']-s)<1e-7
            z.update(cost=c,quality=g,risk=e,c_over_b=c/x.B,sha=sha(codes[z['solver']]))
        if not wr:wr=csv.DictWriter(dest,fieldnames=list(z),lineterminator='\n');wr.writeheader()
        wr.writerow(z);dest.flush();print(z['solver'],z['case'],round(s,5),flush=True)
assert wait(proc)==0
for tag,f in codes.items():assert sha(f)==sha(d/label/(tag+'.cpp'))

