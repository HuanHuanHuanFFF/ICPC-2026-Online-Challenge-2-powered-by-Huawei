"""Limited wall-time validation. Separate files and logs from fixed-work mechanism tests."""
import argparse
import csv
import random
import subprocess
import time
from build import build
from lab import DATA, OUT, inputs


def test():
    ap = argparse.ArgumentParser()
    ap.add_argument("tag")
    ap.add_argument("mode", choices=list("BEXYZ"))
    ap.add_argument("--group", default="bind")
    ap.add_argument("--built", action="store_true")
    ap.add_argument("--filter", default="")
    ap.add_argument("--runs", type=int, default=1)
    args = ap.parse_args()
    assert args.tag.isalnum()
    folder = OUT / args.tag
    folder.mkdir(exist_ok=True, parents=True)
    binaries = {m: OUT / f"b13_{m}.exe" if args.built else build(m) for m in ("A", args.mode)}
    rng = random.Random(527)
    cases = [p for p in inputs(args.group) if args.filter in p.stem]
    assert cases
    rng.shuffle(cases)
    with (folder / "wall.csv").open("w", newline="") as f:
        log = csv.writer(f)
        log.writerow(["case", "run", "mode", "order", "elapsed", "cost", "gain", "risk", "points"])
        for run in range(args.runs):
            for i, p in enumerate(cases):
                order = list(binaries)
                if (i + run) % 2:
                    order.reverse()
                result = {}
                for k, mode in enumerate(order):
                    target = folder / f"{p.stem}-{run}-{mode}.out"
                    with p.open("rb") as inp, target.open("wb") as out:
                        start = time.perf_counter()
                        subprocess.run([binaries[mode]], stdin=inp, stdout=out, check=True)
                        used = time.perf_counter() - start
                    check = subprocess.check_output([DATA / "score.exe", p, target], text=True)
                    scores = dict(line.split(": ") for line in check.strip().splitlines())
                    assert scores["valid"] == "yes"
                    result[mode] = float(scores["points"])
                    log.writerow([p.stem, run, mode, k, used, scores["cost"].split()[0],
                                  scores["gain"], scores["risk"], scores["points"]])
                print(run, p.stem, result, round(result[args.mode] - result["A"], 5), flush=True)
                f.flush()


if __name__ == "__main__":
    test()
