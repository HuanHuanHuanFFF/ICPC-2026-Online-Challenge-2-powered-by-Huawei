"""Print grouped score differences by family or by file."""
import csv,sys
from pathlib import Path
from collections import defaultdict
b=Path("build/cf2291/infeas13")
rows=[]
detail="+" in sys.argv[1:]
for x in sys.argv[1:]:
    if x!="+":
        rows.extend(csv.DictReader((b/(x+".csv")).open()))
met=list(dict.fromkeys(r["method"] for r in rows))
table=defaultdict(lambda:defaultdict(float))
runtime=defaultdict(list)
wins=defaultdict(int)
for r in rows:
    f=r["file"] if detail else r["file"].split("-")[-1]
    m=r["method"]
    d=float(r["delta"])
    for k in [f,"TOTAL"]:
        table[k][m]+=d
    wins[m]+=d>1e-7
    if r["solve"]!="-":runtime[m].append(float(r["solve"]))
print(f'{"family":15}',*(f"{x:>14}" for x in met))
for f in [x for x in table if x!="TOTAL"]+["TOTAL"]:
    print(f"{f:15}",*(f"{table[f][x]:14.6f}" for x in met))
print(f'{"wins":15}',*(f"{wins[x]:14d}" for x in met))
if runtime:
    print(f'{"avg[s]":15}',*(f"{sum(runtime[x])/max(1,len(runtime[x])):14.4f}" for x in met))
