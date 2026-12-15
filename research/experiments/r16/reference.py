"""Paired V44.3 pilot. Continuous 300s with 5s phase cycling keeps current/best, RNG & learned markets."""
from pathlib import Path
import sys, time, os, json
if __name__=='__main__' and 'child' not in sys.argv:
    root=Path('build/cf2291')
    sys.path[:0]=[str(root/'r15'),'research/experiments/reference15']
    from box import launch,wait
    import longrun
    label='R16Ref1'
    def prep(work):
        longrun.prepare(Path('research'),root,work/'inputs')
        src=Path(longrun.__file__).read_text(encoding='utf8')
        src=src.replace('CASES = ("wide", "fixed", "chains", "tight")','CASES = ("chains","wide","tight")')
        src=src.replace("p=to_chars(p,row+sizeof(row),value).ptr;",'if(row+sizeof(row)-p<32) abort();p=to_chars(p,row+sizeof(row),value).ptr;')
        src=src.replace('if(argc!=3)','if(argc!=4)').replace('seed=strtoul','cycle=atoi(argv[3]); seed=strtoul')
        src=src.replace('return original\n',"""return original.replace('void solve(double end)', 'int cycle=0; void solve(double end)').replace('double f=(seconds()-begin)/(end-begin);','double f=cycle?fmod((seconds()-begin)/5.0,1.0):(seconds()-begin)/(end-begin);')\n""")
        src=src.replace('str(seconds), str(seed)]','str(seconds), str(seed),str(group)]').replace('FIRST[group]','FIRST[0]').replace('    # One process', '    return run\n    # One process')
        (work/'inputs/probe16.py').write_text(src,encoding='utf8')
        (work/'inputs/driver.py').write_bytes(Path(__file__).read_bytes())
    i,o,p=launch(label,['inputs/driver.py','child'],prep)
    for l in o: print(l.decode().strip(),flush=True)
    sys.exit(wait(p))
if __name__=='__main__':
    import ctypes as c
    from probe16 import execute, CASES, ThreadPoolExecutor
    assert c.windll.kernel32.SetProcessAffinityMask(c.c_void_p(-1),0x7000)
    run=execute(Path('inputs').resolve(),3,0)
    def worker(case):
        # First matched pilot, then interleaved budget blocks. Overlapping restart seeds by design.
        operations=[(0,0,t) for t in (5,25,100,300)]+[(1,0,300)]
        for k in range(1,60):
            operations.append((0,k,5))
            if k%5==0: operations.append((0,k//5,25))
            if k%20==0: operations.append((0,k//20,100))
        for group,rep,t in operations:
            if time.time()+t+25>1797301248 or Path('STOP').exists(): return
            run(case,group,rep,t)
    with ThreadPoolExecutor(max_workers=3) as pool:
        list(pool.map(worker,CASES))
    print('finished')

