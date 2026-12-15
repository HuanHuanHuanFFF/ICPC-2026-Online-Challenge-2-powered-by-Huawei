"""Pre-feasibility benchmark only. Run until the first witness and stop."""
from lab import *
def param(s,mode):
    # Reject unaffordable exchanges before the four random adjacency loads.
    a=s.index('    int dg = 0, dr = 0;')
    b=s.index('    double delta = -dc / softBudget;',a)
    e=s[a:b]
    e=e.replace('    auto change =','    if(!costOnly){\n    auto change =')+'    }\n'
    s=s[:a]+e+s[b:]
    s=one(s,'    cur.risk += dr;\n    refresh(l, r);','''    cur.risk += dr;
    if(costOnly&&(cur.cost<cheapest.cost || cur.cost<=budget))cur.measure();
    refresh(l, r);''')
    def pick(values):return values[mode] if mode is not None else '(std::array{'+','.join(values)+'})[mode]'
    s=one(s,'elapsed() + 0.20),\n               costScale * (run % 2 ? 9 : 2)',
          'elapsed() + '+pick(['.20','.24','.14','.50','.10','.35','.45','.14'])+'),\n               costScale * '+pick(['(run % 2 ? 9. : 2.)','(run%4?0.72:3.)','(run%3?1.4:5.)','(run%3?.7:3.)','(run%3?1.:3.4)','(run%2?3.:1.25)','(run%3?2.:8.)','(run%3?.55:1.6)']))
    s=one(s,'exp(-3.7 * progress)','exp(-'+pick(['3.7','5.6','5.8','6.3','6.2','6.6','6.2','6.8'])+'*progress)')
    # Keep the exact SCC rescue on the first pass; later shuffle only occasionally.
    s=one(s,'if (best.cost > budget) rescue13::run(run, timeLimit);',
          'if(best.cost>budget && run%'+pick(['1','4','3','3','6','2','2','4'])+'==0) rescue13::run(run,timeLimit);')
    return s
def run():
    s=param(variant('perfcpu'),None)
    s=one(s,'void anneal(Route s,', 'int mode;\nvoid anneal(Route s,')
    s=s.replace('int main() {','int main(int argc,char **argv) {mode=atoi(argv[1]);seed=strtoull(argv[2],nullptr,10);')
    s=one(s,'    optimizeRoute();','    return;')
    s=one(s,'    solve();','    solve();cerr<<elapsed()<<" "<<cheapest.cost<<" "<<budget<<"\\n";')
    build(s,'first')
    measure('repairs',[213,597],list(range(8)))
def measure(name,seeds,modes):
    def one_test(job):
        k,seed,mode=job
        case=root/'rescue13'/('tight-bench0-'+k+'.in')
        out=d/'test'/f'{name}{k}-{mode}-{seed}.ans'
        with case.open('rb') as inp,out.open('wb') as dst:
            proc=sp.run([d/'first.exe',str(mode),str(seed)],stdin=inp,stdout=dst,stderr=sp.PIPE,timeout=5.4,check=True)
        elapsed,c,b=proc.stderr.decode().split()
        result=sp.run([d/'scorer.exe',case,out],capture_output=True,text=True)
        assert (result.returncode==0)==(int(c)<=int(b))
        return [k,seed,mode,elapsed,int(c)-int(b),int(result.returncode==0)]
    jobs=[(k,seed,mode)for seed in seeds for mode in modes for k in ('cluster','mix')]
    with (here/(name+'.csv')).open('x',newline='') as f:
        w=csv.writer(f);w.writerow('case seed mode time over feasible'.split())
        with cf.ThreadPoolExecutor(3)as pool:
            for row in pool.map(one_test,jobs):
                print(row,flush=True);w.writerow(row);f.flush()
if __name__=='__main__':run()
