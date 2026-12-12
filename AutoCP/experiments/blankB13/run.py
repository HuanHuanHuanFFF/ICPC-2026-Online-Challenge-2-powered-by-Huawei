"""Serial-only experiment harness. Run from repository root."""
import csv
from pathlib import Path
import re
import statistics
import subprocess
import sys
import time

root=Path("build/cf2291")
out=root/"blankB13"
exe,label,group,subset,*params=sys.argv[1:]
paths=sorted(root.glob("bench"+group+"-*.in"))
if subset!="-":
    kinds=subset.split(',')
    paths=[f for f in paths if f.stem[7:] in kinds]
rows=[]
with (out/(label+".csv")).open("w",newline="") as fp:
    writer=csv.writer(fp)
    writer.writerow(("key","score","cost","gain","risk","wall","init","max","it"))
    for f in paths:
        key=f.stem
        tmp=out/(label+"-"+key+".out")
        t=time.perf_counter()
        with f.open("rb") as inp,tmp.open("wb") as dst:
            p=subprocess.run([out/(exe+".exe"),*params],stdin=inp,stdout=dst,stderr=subprocess.PIPE)
        t=time.perf_counter()-t
        log=p.stderr.decode(errors='replace')
        (out/(label+"-"+key+".log")).write_text(log)
        if p.returncode: raise SystemExit((f,p.returncode,log))
        check=subprocess.run([root/"score.exe",f,tmp],capture_output=True,text=True)
        m=dict(re.findall(r"^(\w+): ([0-9.]+)",check.stdout,flags=re.M))
        if check.returncode: print(check.stdout)
        def stat(k,s):
            x=re.search(r"\b"+k+r"=([\d.]+)",s)
            return x[1] if x else ""
        row=[key,float(m['points']),m.get('cost'),m.get('gain'),m.get('risk'),round(t,4),stat('now',log),stat('max',log.split("done")[-1]),stat('it',log.split("done")[-1])]
        writer.writerow(row)
        fp.flush()
        rows.append(row)
        print(*row,flush=True)
print("sum",sum(r[1] for r in rows),"mean",statistics.mean(r[1] for r in rows))
