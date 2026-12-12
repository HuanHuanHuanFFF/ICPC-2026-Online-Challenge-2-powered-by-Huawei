"""Replicate a complete standalone comparison, alternating order within each pair."""
from pathlib import Path
import subprocess as sp,sys,time,re
here=Path(__file__).resolve().parent
cases=sorted((here.parents[2]/'build/cf2291').glob('bench[01]-*.in'))
if len(sys.argv)>2:cases=[p for p in cases if re.search(sys.argv[2],p.stem)]
stop=time.monotonic()+(float(sys.argv[1]) if len(sys.argv)>1 else 1e6)
for i,p in enumerate(cases):
    if time.monotonic()+10>stop:break
    jobs=[('v7r','v7'),('release2','release')]
    if i%2:jobs.reverse()
    for group,exe in jobs:
        sp.run([sys.executable,str(here/'bench.py'),group,exe,'^'+p.stem+'$'],check=True)
