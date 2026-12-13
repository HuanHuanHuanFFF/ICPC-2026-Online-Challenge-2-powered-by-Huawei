"""Determine when cost rescue cannot be reached, independently of CPU throughput."""
import sys, subprocess, csv
from collections import Counter
from apply import BUILD
def rows():
    for group,d in [('general',BUILD.parent/'core13/pro13general'),
                    ('general-new',BUILD.parent/'core13/pro13blindPlain'),
                    ('transfer',BUILD/'holdBudget'),('pressure-new',BUILD/'holdClean')]:
        for f in sorted(d.glob('*.in')): yield group,f
    for key in ['mix','cluster','sparse','cost']:
        yield 'stress',BUILD.parent/'rescue13'/f'tight-bench0-{key}.in'
if __name__=='__main__':
    counts=Counter()
    with (BUILD/sys.argv[1]).open('x',newline='') as out:
        w=csv.writer(out);w.writerow('group case n cap cheapest_initial feasible'.split())
        for group,f in rows():
            r=subprocess.check_output([BUILD/'gate.exe'],input=f.read_bytes(),timeout=6).split()
            n,cap,low,feasible=map(int,r)
            assert (low<=cap)==bool(feasible)
            w.writerow((group,f.name,n,cap,low,feasible))
            counts[group,feasible]+=1
    print(counts)
    assert sum(counts.values())==44
