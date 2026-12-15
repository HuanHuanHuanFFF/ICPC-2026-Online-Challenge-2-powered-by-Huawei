"""Out-of-distribution cap stress. These constructed budgets equal witness costs."""
from lab import *
def evaluate(job):
    case,name=job
    g=root/'rescue13'/f'tight-bench0-{case}.in'
    out=d/'test'/f'limit-{case}-{name}.ans'
    data=g.read_bytes().split()
    n,start,b=map(int,data[:3])
    with g.open('rb')as src,out.open('wb')as dest:
        t=time.perf_counter()
        run=sp.run([d/(name+'.exe')],stdin=src,stdout=dest,timeout=6)
        wall=time.perf_counter()-t
    grade=sp.run([d/'scorer.exe',g,out],capture_output=True,text=True)
    a=dict(l.split(': ',1)for l in grade.stdout.splitlines()if ': 'in l)
    ids=[int(x)-1 for x in out.read_bytes().split()]
    cost=0
    assert sorted(ids)==list(range(n))
    for i in ids:
        j=4+4*i;o,p,q=map(int,data[j:j+3]);cost+=start*p+q*o;start+=o
    assert (cost>b)==(a.get('reason','')=='token-cost budget exceeded')
    return (case,name,wall,run.returncode,b,cost,cost-b,a['valid'],a.get('reason',''),a['points'],hashlib.sha256(g.read_bytes()).hexdigest())
if __name__=='__main__':
    with (here/'caps.csv').open('x',newline='') as f:
        w=csv.writer(f);w.writerow('case build wall_s exit budget cost over valid reason score input_sha256'.split())
        with cf.ThreadPoolExecutor(2)as pool:
            for row in pool.map(evaluate,[(k,tag)for tag in sys.argv[1:]for k in ('mix','cluster')]):
                print(row[:8],flush=True);w.writerow(row);f.flush()
