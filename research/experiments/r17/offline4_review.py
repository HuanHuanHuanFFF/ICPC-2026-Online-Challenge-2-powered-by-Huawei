"""Evaluate actual distinct local EvoX proposals on the same independent tests. No CF score inference."""
from prepare import a,r,d,sha
import sys,time,subprocess,json,csv
while not (r/'STOP').exists() and not (r/'offline4-stop').exists():
    for lane in ['E4']:
        for f in sorted((d/('R17'+lane)/'run').glob('eval*/report.json')):
            i=int(f.parent.name[4:])
            if i<3 or i>=6:continue
            label=lane[0]+str(i+78)
            log=r/('check'+label+'.log')
            if log.exists():continue
            try:row=json.loads(f.read_bytes())
            except ValueError:continue
            x=f.with_name('candidate.cpp')
            if not row['validity'] or not x.is_file() or x.is_symlink() or sha(x)!=row['sha256']:continue
            with log.open('xb') as out:
                print('start',lane,label,time.time(),flush=True)
                rc=subprocess.run([sys.executable,'-B','-u',a/'reviewfinal.py',x,label,'risk'],stdout=out,stderr=subprocess.STDOUT)
                print('end',lane,label,time.time(),rc,flush=True)
    time.sleep(10)
