"""Pair by exposure (same input, same root and seed), not by text order."""
import collections, json, sys
from pathlib import Path

def paired(first,other,*runs):
    grid=collections.defaultdict(dict)
    for label in runs:
        for line in (Path("build/cf2291/hex13")/label/"rows.jsonl").read_text().splitlines():
            d=json.loads(line)
            grid[d["group"],d["case"],d["seed"]][d["mode"]]=d
    for panel in ["bB","rR","bBrR"]:
        values=[]
        for (g,x,t),r in grid.items():
            if g in panel and first in r and other in r:
                values.append((g,x,t,r[first]["delta"],r[other]["delta"]))
        ds=[v-u for g,x,t,u,v in values]
        if not ds:
            continue
        print(panel,first,other,"%d pairs  %.7f -> %.7f net %+.7f W/L/T %d/%d/%d  leave-best %+.7f" %
              (len(ds),sum(p[3] for p in values),sum(p[4] for p in values),sum(ds),
               sum(x>1e-9 for x in ds),sum(x<-1e-9 for x in ds),sum(abs(x)<=1e-9 for x in ds),sum(ds)-max(ds)))
        if panel=="bBrR":
            for g,x,t,u,v in sorted(values,key=lambda q:q[4]-q[3]):
                if abs(u-v)>1e-8:
                    print(g,x,t,f"{u:.6f} {v:.6f} {v-u:+.6f}")
if __name__=="__main__":
    paired(*sys.argv[1:])
