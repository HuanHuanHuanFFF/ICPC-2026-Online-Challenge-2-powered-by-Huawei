"""Extended runs are diagnostics only. Preserve the original construction limit."""
from probe import build, work, root, score
from pathlib import Path
import csv, subprocess as sp, time, sys

duration=float(sys.argv[1])
folder=root/sys.argv[2]
folder.mkdir()
src=(work.parents[1]/'solvers'/'CF2291A-Legacy-Start-Unknown-V5.cpp').read_text(encoding='utf-8')
src=src.replace('    // 用预处理后仍可能',f'    timeLimit = {duration};\n    // 用预处理后仍可能')
assert f'timeLimit = {duration};' in src
source=folder/'slow.cpp'
source.write_text(src,encoding='utf-8')
exe=folder/'slow.exe'
sp.run(['g++','-std=gnu++23','-O2',source,'-o',exe],check=True)
with (folder/'table.csv').open('w',newline='') as out:
    rows=csv.writer(out)
    rows.writerow(['name','duration','base','trial','delta','measured'])
    for f in sorted(root.glob('*.base.out')):
        name=f.name.split('.')[0]
        if len(sys.argv)>3 and name not in sys.argv[3:]:continue
        case=build/(name+'.in')
        ans=folder/(name+'.out')
        t=time.perf_counter()
        with case.open('rb') as inp,ans.open('wb') as dest:
            sp.run([exe],stdin=inp,stdout=dest,check=True,timeout=duration+4)
        dt=time.perf_counter()-t
        base=score(case,f)
        trial=score(case,ans)
        rows.writerow([name,duration,base,trial,trial-base,dt])
        print(name,round(trial-base,4),flush=True)
        out.flush()
