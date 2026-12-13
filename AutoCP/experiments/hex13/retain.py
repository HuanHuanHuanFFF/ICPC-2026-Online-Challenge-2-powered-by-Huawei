"""End-of-run retention for nested, fixed-trajectory audits."""
import json,sys,collections
from pathlib import Path
stages = (
    ("orbit","orbitTop"),
    ("explicit","walkTop"),
    ("old","base0Top base1Top base2Top"),
    ("flips","flip0Top flip1Top flip2Top"),
    ("atoms","intTop"),
    ("full","wholeTop"),
    ("randomWalk","randomWalkTop"),
    ("randomCut","randomCutTop"),
    ("sampleWalk","snapWalkTop"),
    ("sampleCut","snapCutTop"),
    ("sampleAtoms","snapAtomTop"),
    ("rolling","snapRollTop"),
)
for run in sys.argv[1:]:
    print(run)
    totals=collections.Counter()
    for line in (Path("build/cf2291/hex13")/run/"rows.jsonl").read_text().splitlines():
        row=json.loads(line)
        prev=0.
        for name,keys in stages:
            z=max([prev]+[row.get(k,0.) for k in keys.split()])
            totals[name]+=z
            if z>prev+1e-9 and name not in ("orbit","explicit"):
                print(row["case"],name,f"{z-prev:+.8f}")
            prev=z
        assert abs(row["delta"]-prev)<1e-8
    print(" ".join(f"{k}={totals[k]:.8f}" for k,_ in stages))
