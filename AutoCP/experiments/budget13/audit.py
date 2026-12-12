"""Post-interruption audit: check exact set of outputs, hashes and independently recomputed endpoints."""
import argparse
import ast
import csv
import hashlib
from math import exp
from lab import inputs, OUT


def parse(inp):
    stream = iter(inp.read_bytes().split())
    def num():
        return int(next(stream))
    def scaled():
        return round(1000 * float(next(stream)))
    n, l0, budget = num(), num(), num()
    qsum, fixed = 0, 0
    o, p = [0], [0]
    for _ in range(n):
        qsum += scaled()
        o.append(num())
        p.append(num())
        fixed += num() * o[-1]
    def graph():
        return [[]] + [[0]+[scaled() for _ in range(n)] for _ in range(n)]
    g, risk = graph(), graph()
    dag = [(num(), num()) for _ in range(num())]
    windows = [(num(), num()) for _ in range(n)]
    assert next(stream, None) is None
    def evaluate(x):
        assert sorted(x) == list(range(1, n+1))
        pos = [0]*(n+1)
        cost, quality, r, length = fixed, qsum, 0, l0
        for i, y in enumerate(x):
            lo, hi = windows[y-1]
            assert lo <= i+1 <= hi
            pos[y] = i+1
            cost += length * p[y]
            length += o[y]
            if i:
                quality += g[x[i-1]][y]
                r += risk[x[i-1]][y]
        assert all(pos[u] < pos[v] for u, v in dag)
        assert cost <= budget
        return cost, quality, r, 100*quality/(qsum+100000*(n-1))*exp(-cost/budget-r*2e-6)
    return evaluate


def audit(tags):
    cases = {p.stem:p for p in inputs("dev")}
    runs = {}
    for tag in tags:
        folder = OUT / tag
        opts = ast.literal_eval((folder/"options.txt").read_text())
        expected = {(p.stem, s, m) for p in inputs(opts["group"]) if opts["filter"] in p.stem
                    for s in opts["seeds"].split(",") for m in opts["modes"].split(",")}
        with (folder/"log.csv").open(newline="") as f:
            logs = list(csv.DictReader(f))
        rows = {(r["case"],r["seed"],r["mode"]):r for r in logs}
        assert len(rows)==len(logs) and set(rows)==expected
        for r in rows.values():
            assert None not in r and None not in r.values()
            assert int(r["rounds"])==opts["rounds"]
            if opts["verify"]=="all" or r["mode"] in opts["verify"].split(","):
                assert abs(float(r["verified"])-float(r["P"])) < 1e-8
        assert {p.name for p in folder.glob("*.out")} == {"-".join(key)+".out" for key in expected}
        runs[tag] = rows
    manifests = {tag:[] for tag in runs}
    for case, inp in cases.items():
        evaluate = None
        initial = set()
        for tag, rows in runs.items():
            for key, r in rows.items():
                if key[0]!=case:
                    continue
                initial.add((r["initHash"],r["cheapHash"],r["initP"], r["initCost"],r["cheapCost"]))
                if evaluate is None:
                    evaluate = parse(inp)
                name = "-".join(key)+".out"
                raw = (OUT/tag/name).read_bytes()
                cost, q, risk, points = evaluate(list(map(int, raw.split())))
                assert (cost, q, risk) == tuple(int(r[k]) for k in ("cost", "Q", "R")), (tag,key)
                assert abs(points-float(r["P"])) < 1e-8
                manifests[tag].append(f"{hashlib.sha256(raw).hexdigest()}  {name}\n")
        assert len(initial)<=1, (case, initial)
    for tag, lines in manifests.items():
        assert len(lines)==len(runs[tag])
        folder = OUT/tag
        text = "".join(sorted(lines)) + hashlib.sha256((folder/"log.csv").read_bytes()).hexdigest() + "  log.csv\n"
        (folder/"audit.sha256").write_text(text, encoding="ascii")
        print(f"{tag}: {len(lines)} rows and permutations OK, "
              f"{sum(bool(r['verified']) for r in runs[tag].values())} official scores in log, "
              f"log SHA256 {text.splitlines()[-1].split()[0]}")


def check_wall(tag, group, mode="E"):
    folder = OUT / tag
    with (folder/"wall.csv").open(newline="") as f:
        logs = list(csv.DictReader(f))
    expected = {(p.stem, m) for p in inputs(group) for m in ("A", mode)}
    rows = {(r["case"], r["mode"]): r for r in logs}
    assert set(rows)==expected and len(rows)==len(logs)
    manifest = []
    for inp in inputs(group):
        score = parse(inp)
        for m in ("A", mode):
            row = rows[(inp.stem, m)]
            name = inp.stem + "-0-" + m + ".out"
            raw = (folder/name).read_bytes()
            c, q, r, p = score(list(map(int, raw.split())))
            assert c==int(row["cost"]) and abs(r/1000-float(row["risk"]))<1e-7
            assert abs(p-float(row["points"]))<1e-8
            manifest.append(f"{hashlib.sha256(raw).hexdigest()}  {name}\n")
    assert len(list(folder.glob("*.out")))==len(manifest)
    manifest.append(f"{hashlib.sha256((folder/'wall.csv').read_bytes()).hexdigest()}  wall.csv\n")
    (folder/"audit.sha256").write_text("".join(manifest), encoding="ascii")
    print(f"{tag}: {len(rows)} wall-clock outputs verified")


if __name__=="__main__":
    ap=argparse.ArgumentParser()
    ap.add_argument("--wall", choices=["dev", "bind", "ordinary"])
    ap.add_argument("tags",nargs="+")
    args=ap.parse_args()
    if args.wall:
        for tag in args.tags:
            check_wall(tag, args.wall)
    else:
        audit(args.tags)
