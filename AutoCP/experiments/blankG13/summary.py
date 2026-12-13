"""Compare two complete same-budget runs, suffix .0.2 and .0.3 in this order."""
import sys
import csv
from pathlib import Path

def read(tag):
    path = Path("build/cf2291/blankG13")/tag/"results.csv"
    with path.open() as f:
        rows = list(csv.DictReader(f))
    assert all(row["old_valid"] == row["new_valid"] == "yes" for row in rows)
    return {row["name"]:row for row in rows}

def field(a, key):
    return [float(x[key]) for x in a.values()]

def report(a):
    gain=field(a,"delta")
    print(f'start={sum(field(a,"before")):.8f} score={sum(field(a,"score")):.8f} gain={sum(gain):.8f} improved={sum(g>1e-9 for g in gain)}/{len(gain)}')
    for k in ("time","wall","chains","nodes","rot","acc","up","deep","windows",
              "leaves","bnodes","trans","bacc","bup","edges","changed","span",
              "jumpEdges","jumpSpan","jumpDepth","jumpPoints"):
        arr=field(a,k)
        print(f'{k}: total={sum(arr):.6f} min={min(arr):g} max={max(arr):g}')

a,b = map(read,sys.argv[1:3])
assert a.keys()==b.keys()
report(a)
report(b)
baseline = sum(field(b,"before"))-sum(field(a,"before"))
print(f'gap={baseline:.8f} margin={sum(field(a,"delta"))-baseline:+.8f}')
for k,x in a.items():
    y=b[k]
    print('| {} | {:.5f} | {:+.5f} | {:.5f} | {:+.5f} | {} / {} | {} / {} |'.format(
        k,float(x["before"]),float(x["delta"]),float(y["before"]),float(y["delta"]),
        x["edges"],x["span"],x["jumpEdges"],x["jumpSpan"]))
