"""Local 2x2, exact V44.3 except for a single GCC pragma, no submissions."""
from pathlib import Path
import hashlib, subprocess, csv, time, itertools, concurrent.futures as ft
root = Path(__file__).resolve().parents[3]
case = root/'build/cf2291'
dir = case/'follow14/flags'
dir.mkdir(exist_ok=True)
source = (root/'research/solvers/CF2291A-EvoX-Relay55-Astra-V44.3.cpp').read_bytes()
assert hashlib.sha256(source).hexdigest() == '94652e2183710c6650b06a783d46b5c0b76f142799c4974d4f1c2d0e23d4d679'
pragma = b'#pragma GCC optimize("O3,unroll-loops")'
assert source.count(pragma) == 1
modes = {'base':pragma,'O2_unroll':b'#pragma GCC optimize("unroll-loops")','O3':b'#pragma GCC optimize("O3")','O2':b''}
def build(tag):
    src = dir/(tag+'.cpp')
    src.write_bytes(source.replace(pragma,modes[tag]))
    subprocess.run(['g++','-std=gnu++23','-O2',src,'-o',dir/(tag+'.exe')],check=True,timeout=150)

def solve(task):
    i, f, rep, j, tag = task
    name = dir/f'{i}-{rep}-{tag}.out'
    start = time.perf_counter()
    with f.open('rb') as inp,name.open('wb') as out:
        subprocess.run([dir/(tag+'.exe')],stdin=inp,stdout=out,timeout=8,check=True)
    wall = time.perf_counter()-start
    result=subprocess.check_output([case/'score.exe',f,name],text=True,timeout=10)
    assert 'valid: yes' in result
    return f.name, rep, j, tag, float(result.split()[-1]),round(wall,4),int(wall>5)
if __name__=='__main__':
    print(subprocess.check_output(['g++','-dumpfullversion'],text=True).strip(),flush=True)
    files=sorted((case/'core13/r14new33').glob('*.in'))
    assert len(files)==24
    with ft.ThreadPoolExecutor(3) as pool:list(pool.map(build,modes))
    tasks=[]
    for rep in range(2):
        for j in range(4):
            for i,f in enumerate(files):
                tag=list(modes)[((3-j if rep else j)+i)%4]
                tasks.append((i,f,rep,j,tag))
    with (dir/'results.csv').open('w',newline='') as log,ft.ThreadPoolExecutor(4) as pool:
        w=csv.writer(log,lineterminator='\n')
        w.writerow(['case','repeat','order','mode','points','wall_s','over5'])
        for row in pool.map(solve,tasks):
            w.writerow(row);log.flush()
    print('finished',len(tasks))
