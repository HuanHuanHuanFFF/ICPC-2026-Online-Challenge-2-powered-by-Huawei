"""Check saved score receipts against stage CSVs and summarize group statistics."""
from pathlib import Path
import csv, sys, statistics as st, hashlib, re

def summarize(name):
    assert name.replace("-","").replace("_","").isalnum()
    root=Path("build/cf2291/blankC13")/name
    with (root/"results.csv").open() as f:
        rows=list(csv.DictReader(f))
    snapshot=(root/"candidate.cpp").read_bytes()
    if name.split("-")[-1] in {"release","construct","quarter","checked","price","second","nobeam"}:
        assert snapshot==Path("research/experiments/blankC13/candidate.cpp").read_bytes()
    for row in rows:
        receipt=(root/(row["case"]+".score")).read_text()
        assert f'valid: {row["valid"]}' in receipt
        assert f'points: {row["points"]}' in receipt
        if row["valid"]=="yes":
            for key in ("cost","gain","risk"):
                assert f'{key}: {row[key]}' in receipt
            c,b=map(int,row["cost"].split("/"))
            assert c<=b
            if name.split("-")[-1]=="price":
                log=(root/(row["case"]+".log")).read_text()
                assert int(re.search(r"price .*?C=(\d+)",log)[1])==c
    print("source",hashlib.sha256(snapshot).hexdigest())
    if name.split("-")[-1]=="construct":
        ratios=[float(re.search(r"seed 0 .*?C=([\d.]+)",(root/(x["case"]+".log")).read_text())[1]) for x in rows]
        print("first-seed budget ratios",f"{min(ratios):.6f}..{max(ratios):.6f}")
    for label in ("0","1","all"):
        batch=[x for x in rows if label=="all" or x["case"].startswith("bench"+label)]
        if not batch or label=="all" and len({x["case"][5] for x in rows})==1:continue
        pts=[float(x["points"]) for x in batch]
        valid=sum(x["valid"]=="yes" for x in batch)
        peak=max(int(x.get("peak_kib") or 0) for x in batch)
        wall=max(float(x["seconds"]) for x in batch)
        print(f"{name:<15} {label:<4} {valid:2}/{len(pts):2} mean={st.mean(pts):.7f} worst={min(pts):.6f} max={wall:.4f}s peak={peak}KiB")

for name in sys.argv[1:]:
    summarize(name)
