"""Regenerate witnessed synthetic inputs from the archived Dot R01 generator."""
import hashlib, json, os, sys, argparse
from pathlib import Path
for k in ['OPENBLAS_NUM_THREADS','OMP_NUM_THREADS','MKL_NUM_THREADS']:
    os.environ[k]='1'
HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
WORK=ROOT/'build/cf2291/offline5h'
OUT=WORK/'cases'
sys.path.insert(0,str(HERE.parent/'dot-r01/persistent'))
import bench
import numpy as np

# All registration numbers are chosen before any results. No seed is a CF instance.
DEV='chains8:480 sparse:500 risk:410 dense:480 local:450 gain:500 chains:450 mix:500 free:400 swap:425 window:465 cluster:470 mixedScale:440 blocky:480 geom:425 tight:465'
HOLD='chains8:500 dense:500 sparse:450 mix:460 chains:500 gain:385 risk:475 local:490 free:465 swap:500 window:500 cluster:365 mixedScale:490 blocky:425 geom:500 tight:500'
SHIFT='bipartite:480 sgain:450 srisk:430 contrary:480 likewise:450 weakdag:495 jitter:370 shallow:460 pinched:455 steep:410 smallhold:105 planted:500'
SEEDS={'dev':[278371,552641,735971,1140611],'hold':[7079713,8052027,12032009,12599609],
       'shift':[1579411,2306933],'smoke':[47387]}
SUITES={'dev':DEV,'hold':HOLD,'shift':SHIFT,'smoke':bench.SUITES['smoke']}
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def spec(split):
    for j,s in enumerate(SEEDS[split]):
        for f in SUITES[split].split():
            kind,n=f.split(':')
            yield f'{split}{j}-{kind}{n}',kind,int(n),s

def casefile(name): return OUT/(name+'.in')
def generate(name,kind,n,s):
    OUT.mkdir(parents=True,exist_ok=True)
    p=casefile(name)
    log=p.with_suffix('.json')
    w=Path(str(p)+'.witness')
    if log.exists():
        old=json.loads(log.read_text())
        if (old['kind'],old['n'],old['seed'],old['sha256'],old['wsha'])==(kind,n,s,sha(p),sha(w)):
            return
        raise ValueError('case identity changed: '+name)
    t=p.with_suffix('.part')
    bench.mkcase(kind,n,s,t)
    # Canonical Unix newlines make input and witness hashes portable.
    for a,b in [(t,p),(Path(str(t)+'.witness'),w)]:
        a.write_bytes(a.read_bytes().replace(b'\r\n',b'\n'))
        a.replace(b)
    z=bench.parse(p)
    r=bench.inspect(z,w.read_text())
    assert r['status']=='ok' and z.n==n and len(z.edges)<=5000 and 0<z.B<=10**15
    meta=dict(name=name,kind=kind,n=n,seed=s,sha256=sha(p),wsha=sha(w),numpy=np.__version__,
              generator_sha=sha(Path(bench.__file__)),m=len(z.edges),B=z.B,wcost=r['cost'])
    log.write_text(json.dumps(meta,sort_keys=True)+'\n')
    print(name,meta['m'],meta['B'],flush=True)

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('splits',nargs='+',choices=SUITES)
    options=parser.parse_args()
    for split in options.splits:
        for rec in spec(split): generate(*rec)
