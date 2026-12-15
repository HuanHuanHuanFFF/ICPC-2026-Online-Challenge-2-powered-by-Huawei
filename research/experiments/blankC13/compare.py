"""Small report from the official scorer CSVs."""
import sys, csv, statistics as st
from pathlib import Path

def get(name):
    assert name.replace("-","").replace("_","").isalnum()
    with (Path("build/cf2291/blankC13")/name/"results.csv").open() as f:
        return {a["case"]:float(a["points"]) for a in csv.DictReader(f)}
names=sys.argv[1:]
stages=[get(x) for x in names]
keys=sorted(set.intersection(*(set(x) for x in stages)))
print(f"{'case':>15}",*(f"{n:>10}" for n in names),"    last-1")
def emit(k,v):
    print(f"{k:>15}",*(f"{x:10.5f}" for x in v),f"{v[-1]-v[0]:+10.5f}")
for k in keys:
    emit(k,[x[k] for x in stages])
for label,members in [("wide","wide,sparse,risk,cluster"),("narrow","dense,chains,tight,fixed"),("others","small,cost,mix,corr"),("all",None)]:
    take=[k for k in keys if not members or k.partition("-")[2] in members.split(",")]
    if take:emit(label,[st.mean(x[k] for k in take) for x in stages])
