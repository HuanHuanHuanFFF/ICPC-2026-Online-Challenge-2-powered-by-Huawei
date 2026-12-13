"""Sequential validation using only the requested local files. Run at repo root."""
from pathlib import Path
import sys
import subprocess as sp
import time
import os
import csv

root = Path("build/cf2291")
out = root/"blankG13"
tag, seconds, suffix = sys.argv[1:4]
picked = set(sys.argv[4:])
exe = out/"relay.exe"
run = out/tag
run.mkdir(exist_ok=True)
data = []

def score(f, path):
    raw = sp.check_output([root/"score.exe",f,path], text=True)
    d = dict(t.split(": ",1) for t in raw.strip().splitlines() if ": " in t)
    assert d["valid"] == "yes", raw
    return d

for f in sorted(root.glob("bench0-*.in")):
    name = f.stem[7:]
    if picked and name not in picked:
        continue
    base = root/"core13"/"scope9"/(f.stem+".0."+suffix+".out")
    result = run/(name+".out")
    with f.open("rb") as instream, result.open("wb") as stream:
        start = time.perf_counter()
        args = [exe,base,seconds]
        p = sp.run(args, stdin=instream,stdout=stream,stderr=sp.PIPE,text=True)
        wall = time.perf_counter()-start
    if p.returncode != 0:
        raise RuntimeError(f"{name} {p.returncode} {p.stderr}")
    lines = result.read_text().splitlines()
    assert len(lines)==1
    with f.open() as g:
        n = int(g.readline().split()[0])
    assert sorted(map(int,lines[0].split())) == list(range(1,n+1))
    d = dict(x.split("=") for x in p.stderr.split())
    before, after = score(f,base),score(f,result)
    gain = float(after["points"])-float(before["points"])
    assert abs(gain-float(d["gain"]))<1e-7 and gain>=-1e-8
    row = {"name":name,"suffix":suffix, "budget":seconds, "wall":round(wall,6), "score":after["points"],
           "before":before["points"],"delta":round(gain,10),**d,
           **{"old_"+k:v for k,v in before.items() if k!="points"},
           **{"new_"+k:v for k,v in after.items() if k!="points"}}
    data.append(row)
    print(f'{name:8} {gain:+.5f} unit={d["unit"]} {int(d["chains"]):6} chains {int(d["nodes"]):7} steps {int(d["rot"])/1e6:6.2f}M rot {d["acc"]:>5} acc ({d["up"]:>4} up, {d["deep"]:>4} deep) {d["edges"]:>4} edges {d["span"]:>3} span',flush=True)
with (run/"results.csv").open("w",newline="") as g:
    writer=csv.DictWriter(g,fieldnames=list(data[0]))
    writer.writeheader()
    writer.writerows(data)
knobs = ("HEAT","WIDTH","AMP","DEPTH","BAL","BS","BEAM","LEN","ORPHAN","JITTER")
print(tag, f'gain={sum(d["delta"] for d in data):.7f} improved={sum(d["delta"]>1e-9 for d in data)}/{len(data)} {" ".join(k+"="+os.environ[k] for k in knobs if k in os.environ)}',flush=True)
