"""Serial warm-start tests and separate score.exe evaluation, run from repository root."""
from pathlib import Path
import argparse
import subprocess as sp
import csv
import time
import sys

base = Path("build/cf2291")
dst = base / "blankE13"
p = argparse.ArgumentParser()
p.add_argument("exe")
p.add_argument("tag")
p.add_argument("seconds", type=float)
p.add_argument("cases", nargs="*", default=["wide","cost","mix","risk"])
p.add_argument("-s", "--stages", default="3")
args = p.parse_args()
if args.cases==["all"]:
    args.cases = sorted(q.stem[7:] for q in base.glob("bench0-*.in"))
folder = dst / args.tag
folder.mkdir(exist_ok=True)
def score(graph, result):
    text = sp.check_output([base / "score.exe", graph, result], text=True)
    if "valid: yes" not in text:
        raise ValueError(text)
    return float(text.split("points: ")[-1]), text
def arcs(path):
    v=[0]+list(map(int,path.read_text().split()))+[0]
    return set(zip(v,v[1:]))

with (folder / "scores.csv").open("w", newline="") as f:
    writer=csv.writer(f)
    writer.writerow("case stage initial final delta arcs wall stderr".split())
    for stage in args.stages:
        tot = 0
        for name in args.cases:
            label=f"bench0-{name}"
            stem=f"{label}.0.{stage}"
            graph=base / f"{label}.in"
            src=base / "core13/scope9" / f"{stem}.out"
            out=folder / f"{stem}.out"
            t=time.perf_counter()
            with graph.open("rb") as fi, out.open("wb") as fo:
                task=sp.run([dst / f"{args.exe}.exe",src,str(args.seconds)],stdin=fi,stdout=fo,
                            stderr=sp.PIPE,text=True,check=True,timeout=max(10,args.seconds*3))
            wall=time.perf_counter()-t
            a,ta=score(graph, src)
            b,tb=score(graph, out)
            dr=b-a
            tot+=dr
            (folder / f"{stem}.log").write_text(task.stderr+"\n# score.exe initial\n"+ta+"\n# score.exe final\n"+tb)
            diag=task.stderr.strip().split("\n")[-1]
            changed=len(arcs(src)-arcs(out))
            print(f"{name:9s} {stage} {a:10.6f} -> {b:10.6f} {dr:+.6f} {changed:3}  {diag}",flush=True)
            writer.writerow([name, stage, a, b, f"{dr:.10f}", changed, f"{wall:.4f}", diag])
            f.flush()
        print(f"stage {stage} total gain = {tot:+.8f}",flush=True)
