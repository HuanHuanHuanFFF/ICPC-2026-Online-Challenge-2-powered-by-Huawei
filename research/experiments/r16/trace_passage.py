from prepare import a,r,d,source
import json,csv,subprocess as sp,ctypes
from pathlib import Path
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),12)
p=r/'main'
exe=p/'diagnosis.exe'
sp.run(['g++','-O2','-std=gnu++23','-DTRACE_PORTAL','-DTIME_LIMIT=1.33',p/'Passage.cpp','-o',exe],check=True)
rows=[]
for case in sorted(r.parent.glob('bench0-*.in')):
    s=sp.run([exe],input=case.read_bytes(),capture_output=True,timeout=6)
    lines=s.stderr.decode().splitlines()
    if s.returncode:raise RuntimeError(lines[-3:])
    dst=p/('diag-'+case.stem+'.out')
    dst.write_bytes(s.stdout)
    raw=sp.check_output([r.parent/'score.exe',case,dst],text=True)
    assert 'valid: yes' in raw
    closed=[x.split() for x in lines if x.startswith('closed ')]
    improved=[float(x[-1]) for x in closed if int(x[-2]) and float(x[-1])>0]
    rows.append(dict(case=case.name,attempts=lines.count('probe'),closed=len(closed),records=len(improved),delta_raw=sum(improved),walks=sum(s.startswith('walk ') for s in lines),positive=sum(s.startswith('walk ') and float(s.split()[-1])>0 for s in lines),points=float(raw.split()[-1])))
    print(rows[-1],flush=True)
with (a/'passage.csv').open('w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
    w.writeheader();w.writerows(rows)


