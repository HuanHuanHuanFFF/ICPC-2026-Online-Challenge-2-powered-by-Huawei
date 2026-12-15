"""Run one candidate serially on explicitly allowed inputs; no external packages."""
import argparse
import pathlib
import re
import subprocess
import time

root = pathlib.Path(__file__).resolve().parents[3] / "build" / "cf2291"
work = root / "blankD13"
arg = argparse.ArgumentParser()
arg.add_argument("exe")
arg.add_argument("time", type=float)
arg.add_argument("variants", nargs="+", help="flags:heat[:seed] or - for release")
arg.add_argument("--bench", choices=["0", "1"], default="0")
arg.add_argument("--only", default="")
arg.add_argument("--tag", default="temp")
arg.add_argument("--fast", action="store_true", help="provisional score from solver trace")
p = arg.parse_args()
files = sorted(root.glob(f"bench{p.bench}-*.in"))
data = {f.stem.split("-", 1)[1]: f for f in files}
keys = p.only.split(",") if p.only else list(data)
totals = [0.0] * len(p.variants)
max_time = [0.0] * len(p.variants)
print("case          " + " ".join(f"{v:>11}" for v in p.variants))
for key in keys:
    file = data[key]
    values = []
    for i, v in enumerate(p.variants):
        out = work / f"{p.tag}-{p.bench}-{key}-{i}.out"
        log = out.with_suffix(".log")
        cmd = [work / (p.exe + ".exe")]
        if v != "-":
            mode, heat, *seed = v.split(":")
            cmd += [str(p.time), mode, "1", heat, *seed]
        start = time.perf_counter()
        with file.open("rb") as f, out.open("wb") as dst, log.open("wb") as err:
            subprocess.run(cmd, stdin=f, stdout=dst, stderr=err, check=True, timeout=8,
                           creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0))
        used = time.perf_counter() - start
        if p.fast and v != "-":
            rep = "internal estimate"
            found = re.search(r"final=([\d.]+)", log.read_text())
            valid = found is not None
        else:
            score = subprocess.run([root / "score.exe", file, out], capture_output=True, text=True,
                                   creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0))
            rep = score.stdout + score.stderr
            found = re.search(r"points:\s*([\d.]+)", rep)
            valid = "valid: yes" in rep
        points = float(found[1]) if valid and found else 0
        if not valid:
            print("Rejected", file.name, v, rep)
        with log.open("a") as f:
            f.write(f"\nwall={used:.5f}\n{rep}")
        values.append(points)
        totals[i] += points
        max_time[i] = max(max_time[i], used)
    print(f"{key:13} " + " ".join(f"{x:11.6f}" for x in values), flush=True)
for label, row in (("sum", totals), ("max wall", max_time)):
    print(f"{label:13} " + " ".join(f"{x:11.6f}" for x in row))
