"""Offline experiments. All generated files, including compiler temporaries, go into market13."""
from pathlib import Path
import csv, os, random, sys, subprocess as sp, time, hashlib

src = Path(__file__).resolve().parent
base = src.parents[1] / 'solvers'/'CF2291A-Relay-Search-Astra-V11.cpp'
b = src.parents[2] / 'build' / 'cf2291'
out = b / 'market13'
out.mkdir(exist_ok=True)
os.environ.update(TMP=str(out), TEMP=str(out), TMPDIR=str(out), OMP_NUM_THREADS='1')
flags = getattr(sp, 'BELOW_NORMAL_PRIORITY_CLASS', 0)
cases = 'wide cost corr chains risk cluster dense sparse mix tight fixed small'.split()
def inputs(ix='0', names=cases):
    return [b / ('bench'+s+'-'+c+'.in') for s in ix for c in names]
def code():
    return base.read_text(encoding='utf-8')
def patch(t, a, r, count=1):
    if t.count(a) != count:
        raise ValueError((a, t.count(a), count))
    return t.replace(a,r)
def gen(name,t):
    cpp=out/(name+'.cpp')
    cpp.write_text(t, encoding='utf-8')
    print(name,hashlib.sha256(cpp.read_bytes()).hexdigest(), flush=True)
def build(name, *switches):
    cpp=out/(name+'.cpp')
    sp.run(['g++','-std=c++23','-O2','-DNDEBUG',*switches,cpp.name,'-o',name+'.exe'],
           check=True, cwd=out, creationflags=flags)
def run(name,inp,target,*args,tm=10):
    st=time.perf_counter()
    with inp.open('rb') as f, target.open('wb') as o:
        log=sp.run([str(out/(name+'.exe')), *map(str,args)],stdin=f,stdout=o,stderr=sp.PIPE,
            check=True,timeout=tm,creationflags=flags,cwd=out)
    return time.perf_counter()-st,log.stderr.decode()
def score(inp,target):
    return sp.run([str(b/'score.exe'),str(inp),str(target)],check=True,stdout=sp.PIPE,
                  stderr=sp.STDOUT,cwd=out,creationflags=flags,text=True).stdout.strip()
def snapshot():
    t=code()
    t=patch(t,'    bool broad=open',r'''
    fprintf(stderr,"%d %.4f %.4f %.5f %.4f %d %d %d %d %.4f %.4f %.4f %.4f %llu\n",
        n, freedom,chainPath::chains.size()/double(n),edgeScale*1000,n*costScale/edgeScale,
        tight,pins,int(policy.bridgeWidth),best.quality,policy.pivotShare,
        cheapest.cost/double(budget),best.cost/double(budget),elapsed(),(unsigned long long)seed);
    return;
    bool broad=open''')
    gen('snapshot',t)
    build('snapshot')
    with (out/'snap.csv').open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name n arcs chains scale relcost tight pins widths quality pivot cheapest cost elapsed seed scorer'.split())
        for inp in inputs('01'):
            y=out/(inp.stem+'.warm')
            _,log=run('snapshot',inp,y)
            official=score(inp,y)
            w.writerow([inp.stem,*log.split(),official])
            print(inp.stem,log.strip(),official,flush=True)
if __name__=='__main__':
    if sys.argv[1]=='snap': snapshot()
    elif sys.argv[1]=='base': gen('v11',code()); build('v11')
