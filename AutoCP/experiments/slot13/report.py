"""Summarize only the outputs from trial.py, no pre-existing score tables."""
import csv
from pathlib import Path
from statistics import mean
import sys

OUT = Path("build/cf2291/slot13")
table={}
for name in sys.argv[1:] or ["baseline", "post"]:
    for r in csv.DictReader((OUT/(name+".csv")).open()):
        name=r["case"]
        assert r["valid"]=="yes", name
        table.setdefault(name, {})[r["tag"]] = float(r["points"]), dict(
            (t.split("=")[0], float(t.split("=")[1])) for t in r["diag"].split())

tags=list(next(iter(table.values())))
print(" ".join(["name        ", "  base  "]+[f"{t[-8:]:>8s}" for t in tags[1:]]))
for name, results in table.items():
    base=results["v5"][0]
    print(f"{name:<15} {base:8.4f}", *[f"{results[t][0]-base:+8.5f}" for t in tags[1:]])
for group, selected in (
    ("trap",["trap","stride","short","noise"]),
    ("random",["iso","iso2","irreg","pair","dag","dag2","bind"]),
    ("bench",[s for s in table if s.startswith("bench")]),
):
    print(group)
    for t in tags[1:]:
        delta=[table[s][t][0]-table[s]["v5"][0] for s in selected if s in table]
        if not delta: continue
        tt=[table[s][t][1]["t"] for s in selected if s in table and "t" in table[s][t][1]]
        print(f"{t:16} {sum(delta):+.6f} {sum(x>1e-8 for x in delta)}W/{sum(x<-1e-8 for x in delta)}L t={mean(tt) if tt else 0:.3f}ms")
if "post-structure" in tags:
    keys="t passes active live span wins moves cycles maxCycle far over subset maxCross maxError2".split()
    print("  ".join(["case"]+keys))
    for s in table:
        r=table[s]["post-structure"][1]
        print(s, *(round(r.get(k,0),3) for k in keys))
