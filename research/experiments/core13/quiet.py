"""One-worker timing check. Record Windows whole-machine busy share during
each solver+scorer evaluation. The machine has other tasks; this is not an
estimate of the online judge's clock, and does not restrict other processes."""
import csv,ctypes,sys,time
from probe import root,work,build
from assemble import auto
import cases,landscape,forest
sys.path.insert(0,str(work.parent))
import duel

def usage():
    t=[ctypes.c_ulonglong() for _ in range(3)]
    if not ctypes.windll.kernel32.GetSystemTimes(*(ctypes.byref(x) for x in t)):
        raise OSError(ctypes.get_last_error())
    return t[0].value,t[1].value+t[2].value

if __name__=='__main__':
    tag,seed=sys.argv[1:]
    p=root/('holdQuiet'+tag);p.mkdir()
    samples=[(cases.generate,'gates'),(forest.gen,'ash'),(landscape.write,'braid24'),
             (forest.gen,'fir'),(cases.generate,'riskgrid'),(landscape.write,'runway')]
    for i,(make,kind) in enumerate(samples):
        if make==forest.gen:make(p,kind,int(seed)+i)
        else:make(kind,int(seed)+i,p)
    prefix='quiet'+tag
    sys.argv=[str(work.parent/'duel.py'),str(auto/'solvers'/'CF2291A-Fusion-Slots-Astra-V21.1.cpp'),
              '--baseline',str(auto/'solvers'/'CF2291A-Relay-Search-Astra-V17.1.cpp'),'--scorer',str(build/'score.exe'),
              '--cases',str(p),'--report',str(root/prefix),'--repeat','4','--jobs','1']
    original=duel.evaluate
    with (p/'load.csv').open('x',newline='')as f:
        w=csv.writer(f);w.writerow('case role wall_solver_s wall_pair_side_s system_busy'.split())
        def observe(exe,case,output,scorer,timeout):
            i,t=usage();start=time.perf_counter()
            ret=original(exe,case,output,scorer,timeout)
            j,u=usage()
            w.writerow([case.name,exe.stem,ret[2],time.perf_counter()-start,1-(j-i)/(u-t)])
            f.flush()
            return ret
        duel.evaluate=observe
        duel.main()
