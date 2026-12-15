"""Compare previously collected official scores without rerunning."""
import csv
import sys
from pathlib import Path

out = Path("build/cf2291/blankF13")
specs = sys.argv[1:]
runs = [{r["id"]:r for r in csv.DictReader((out/d/"run.csv").open())} for d in specs]
tests = sorted(set().union(*(set(a) for a in runs)))
print("case     ", "".join(f"{d:>11}" for d in specs))
for t in tests:
    print(f"{t:<9}", "".join(f"{float(a[t]['delta']):+11.6f}" if t in a else " "*11 for a in runs))
for label,fn in [
    ("total",lambda a:sum(float(r["delta"]) for r in a.values())),
    ("maxWall",lambda a:max(float(r["wall"]) for r in a.values())),
    ("wins",lambda a:sum(float(r["delta"])>0 for r in a.values())),
    ("changed",lambda a:sum(int(r["seams"]) for r in a.values())),
    ("maxdisp",lambda a:max(int(r["maxdisp"]) for r in a.values())),
]:
    print(f"{label:<9}", "".join(f"{fn(a):11.6f}" for a in runs))
