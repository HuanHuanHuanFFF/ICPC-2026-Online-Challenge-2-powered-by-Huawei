"""Offline, serial driver and independent replay for the Q8 recovery gate.
Run from repo root, e.g. python -B research/experiments/jump13/study.py inventory
"""
from __future__ import annotations
import argparse
import csv
import hashlib
import json
import math
import os
from pathlib import Path
import random
import subprocess as sp

SRC = Path("research/experiments/jump13")
DIR = Path("build/cf2291")
OUT = DIR / "jump13"
OUT.mkdir(exist_ok=True, parents=True)
ENV = dict(os.environ, TMP=str(OUT.resolve()), TEMP=str(OUT.resolve()), OMP_NUM_THREADS="1")
PRIORITY = getattr(sp, "BELOW_NORMAL_PRIORITY_CLASS", 0)
PAIRS = {"late": ("0.5", "5.5"), "early": ("0.2", "0.5"), "long": ("0.2", "5.5")}


def run(*args):
    return sp.check_output([str(s) for s in args], env=ENV, text=True, creationflags=PRIORITY)


def score(inst, order):
    fields = dict(line.split(": ", 1) for line in run(DIR / "score.exe", inst, order).splitlines())
    assert fields["valid"] == "yes", fields
    return float(fields["points"]), int(fields["cost"].split()[0])


def arcs(route):
    return set(zip(route, route[1:]))


def fixtures():
    # Deliberately simple positive control, many small cycles, heterogeneous o.
    for name, n in [("easy", 24), ("rings", 40), ("credit", 48), ("equal", 48)]:
        inst = OUT / (name + ".in")
        a, t = list(range(1, n + 1)), list(range(1, n + 1))
        gains = [[0] * n for _ in range(n)]
        lengths, pins = [100] * n, [1000] * n
        if name == "easy":
            t[10], t[11] = t[11], t[10]
            for i, j in arcs(t):
                gains[i - 1][j - 1] = 100
        elif name == "rings":
            a = [i + j for i in range(n - 1, 0, -2) for j in (0, 1)]
            gains = [[99 if i != j else 0 for j in range(n)] for i in range(n)]
            for i in range(n):
                gains[i][i ^ 1] = 100
                if i % 2 and i + 1 < n:
                    gains[i][i + 1] = 99.5
        else:
            lengths = [50000 if (i % 8 == 0 and name == "credit") else 100 for i in range(n)]
            pins = [100 if i % 8 == 0 else 10000 for i in range(n)]
            t = sorted(t, key=lambda i: lengths[i - 1] / pins[i - 1])
            gains = [[65 if i != j else 0 for j in range(n)] for i in range(n)]
        cost = sum(p * (1000 + sum(lengths[:i])) + lengths[i] for i, p in enumerate(pins))
        with inst.open("w", encoding="ascii") as f:
            print(n, 1000, cost * 11 // 10, file=f)
            for o, p in zip(lengths, pins):
                print(50, o, p, 1, file=f)
            for row in gains:
                print(*row, file=f)
            for _ in range(n):
                print(*([0] * n), file=f)
            print(0, file=f)
            for _ in range(n):
                print(1, n, file=f)
        af, tf = OUT / (name + ".a"), OUT / (name + ".t")
        af.write_text(" ".join(map(str, a)) + "\n", encoding="ascii")
        tf.write_text(" ".join(map(str, t)) + "\n", encoding="ascii")
        yield name, inst, af, tf


def cases(pair):
    if pair == "toy":
        yield from fixtures()
        return
    i, j = PAIRS[pair]
    for inst in sorted(DIR.glob("bench0-*.in")):
        base = DIR / "core13/scope9" / inst.stem
        yield inst.stem[7:], inst, Path(f"{base}.{i}.out"), Path(f"{base}.{j}.out")


def read_order(path):
    return list(map(int, path.read_text(encoding="ascii").split()))


def definitions(pair, include, use_cache):
    cache = {}
    prev = OUT / "inventory" / "rows.csv"
    if use_cache and pair != "toy" and prev.exists():
        with prev.open(encoding="utf-8", newline="") as f:
            for row in csv.DictReader(f):
                if row["pair"] == pair:
                    cache[row["name"]] = row
    for name, inst, af, tf in cases(pair):
        if include and name not in include:
            continue
        if name in cache:
            x = cache[name]
            pa, ca, pt, ct = float(x["A"]), int(x["ca"]), float(x["T"]), int(x["ct"])
        else:
            pa, ca = score(inst, af)
            pt, ct = score(inst, tf)
        a, t = read_order(af), read_order(tf)
        with inst.open(encoding="ascii") as f:
            n, _, b = map(int, next(f).split())
            q = math.fsum(float(next(f).split()[0]) for _ in range(n))
        assert n == len(a) == len(t)
        ta = math.log(pa * (q + 100 * (n - 1)) / 100)
        tt = math.log(pt * (q + 100 * (n - 1)) / 100)
        diff = sorted(arcs(t) - arcs(a))
        info = dict(pair=pair, name=name, n=n, delta=len(diff), A=pa, T=pt,
                    target=math.sqrt(pa * pt), tau=(ta + tt) / 2, ca=ca, ct=ct, budget=b,
                    eligible=int(pt > pa and len(diff) >= 2))
        yield info, inst, af, a, diff


def independent(inst):
    # Parse independently of the solver, use Python integers for exact budget.
    with inst.open(encoding="ascii") as f:
        it = iter(f.read().split())
        n, l0, b = (int(next(it)) for _ in range(3))
        tasks = [(float(next(it)), int(next(it)), int(next(it)), int(next(it))) for _ in range(n)]
        s, r = ([float(next(it)) for _ in range(n * n)] for _ in range(2))
        edges = [(int(next(it)), int(next(it))) for _ in range(int(next(it)))]
        windows = [(int(next(it)), int(next(it))) for _ in range(n)]
    assert next(it, None) is None
    q = math.fsum(row[0] for row in tasks)

    def check(order, fix):
        assert len(order) == n and set(order) == set(range(1, n + 1))
        pos = {v: k + 1 for k, v in enumerate(order)}
        assert all(pos[v] == pos[u] + 1 for u, v in fix)
        assert all(pos[v] > pos[u] for u, v in edges)
        c, z = 0, l0
        for i in order:
            l, h = windows[i - 1]
            assert l <= pos[i] <= h
            _, o, p, out = tasks[i - 1]
            c += z * p + o * out
            z += o
        assert c <= b
        ix = [(u - 1) * n + (v - 1) for u, v in zip(order, order[1:])]
        g = math.fsum(s[k] for k in ix)
        e = math.fsum(r[k] for k in ix)
        return 100 * ((q + g) / (q + 100 * (n - 1))) * math.exp(-c / b - .002 * e)

    def proxy(a, *replace):
        # Objective if only these successor terms change and C remains C(A).
        succ = dict(zip(a, a[1:]))
        quality = q + math.fsum(s[(u-1)*n+v-1] for u, v in succ.items())
        dg = dr = 0.
        for u, v in replace:
            new = (u-1)*n+v-1
            old = (u-1)*n+succ[u]-1 if u in succ else None
            dg += s[new] - (s[old] if old is not None else 0.)
            dr += r[new] - (r[old] if old is not None else 0.)
        return math.log1p(dg/quality) - .002 * dr

    check.proxy = proxy
    return check


def verify(row, inst, base, check, fix):
    # .all contains every distinct true legal route, NOT a projected route.
    seen = set()
    for line in Path(str(base) + ".all").read_text(encoding="ascii").splitlines():
        route = tuple(map(int, line.split()))
        assert route not in seen
        seen.add(route)
    assert len(seen) == row["valid"], (len(seen), row)
    points = [check(r, fix) for r in seen]
    assert sum(p > row["A"] + 1e-9 for p in points) == row["better"]
    assert sum(p >= row["target"] - 1e-10 for p in points) == row["met"]
    assert abs(max(points, default=0.) - row["best"]) < 1e-8
    assert abs(min(points, default=0.) - row["worst"]) < 1e-8
    out = Path(str(base) + ".out")
    if points:
        assert tuple(read_order(out)) in seen
        official, _ = score(inst, out)
        assert abs(official - max(points)) < 1e-8
    else:
        assert not read_order(out)
        official = 0.
    row["replay"] = official
    row["hit"] = int(official >= row["target"] - 1e-10 and bool(points))
    row["rawhit"] = int(official >= (row["A"] + row["T"]) / 2 - 1e-10 and bool(points))
    return seen


def sample(pair, name, diff, trial, pick="random", check=None, a=None):
    seed = int.from_bytes(hashlib.sha256(f"229113|{pair}|{name}|{trial}".encode()).digest()[:4], "little")
    rng = random.Random(seed)
    if pick == "high":
        # Largest two single-tail log gains at fixed C(A). No score/move
        # information, including these gains, is passed to the solver.
        return seed, sorted(diff, key=lambda arc: -check.proxy(a, arc))[:2]
    return seed, rng.sample(diff, 2)


def record(path, rows):
    writer = None
    with path.open("w", encoding="utf-8", newline="") as f:
        for row in rows:
            if writer is None:
                writer = csv.DictWriter(f, fieldnames=list(row.keys()))
                writer.writeheader()
            writer.writerow(row)
            f.flush()


def experiment(opt, root):
    for pair in opt.pairs:
        for info, inst, af, a, diff in definitions(pair, opt.only, opt.action=="run" and opt.cache):
            if opt.action == "inventory":
                print(f"{pair:5} {info['name']:9} n={len(a)} d={len(diff):3} "
                      f"{info['A']:11.7f} -> {info['T']:11.7f} "
                      f"B/C={info['budget']/info['ca']:.4f} {'OK' if info['eligible'] else 'skip'}")
                yield info
                continue
            if not info["eligible"]:
                continue
            check = independent(inst)
            assert abs(check(a, []) - info["A"]) < 1e-8
            for trial in range(opt.start, opt.start + opt.reps):
                seed, fix = sample(pair, info["name"], diff, trial, opt.pick, check, a)
                for mode in opt.modes:
                    hints = ",".join(str(z) for arc in fix for z in arc)
                    base = root / f"{pair}_{info['name']}_{trial}_{mode}"
                    args = [OUT / "jump.exe", inst, af, base, info["tau"], hints, seed, opt.ms, mode, opt.steps]
                    result = json.loads(run(*args))
                    proxy=info["A"]*math.exp(check.proxy(a,*fix))
                    row = dict(info, trial=trial, seed=seed, mode=mode, ms=opt.ms, hints=hints,
                               pick=opt.pick, initialProxy=proxy, **result)
                    verify(row, inst, base, check, fix)
                    yield row
                    if opt.verbose:
                        print(base.name, json.dumps(result))
                if not opt.verbose:
                    print(f"{pair} {info['name']} {trial} ok", flush=True)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("action", choices=["build", "inventory", "run"])
    p.add_argument("--pairs", nargs="+", choices=[*PAIRS, "toy"], default=list(PAIRS))
    p.add_argument("--only", nargs="+")
    p.add_argument("--modes", nargs="+", default=["fj"])
    p.add_argument("--pick", choices=["random","high"], default="random")
    p.add_argument("--reps", type=int, default=1)
    p.add_argument("--start", type=int, default=0)
    p.add_argument("--ms", type=int, default=200)
    p.add_argument("--steps", type=int, default=0)
    p.add_argument("--tag", default="main")
    p.add_argument("--verbose", action="store_true")
    p.add_argument("--cache", action="store_true", help="use bench endpoint scores saved by inventory")
    opt = p.parse_args()
    if opt.action == "build":
        run("g++", "-std=c++23", "-O3", "-Wall", "-Wextra", "-Wshadow", SRC / "jump.cpp",
            "-o", OUT / "jump.exe")
        return
    root = OUT / (opt.tag if opt.action == "run" else "inventory")
    root.mkdir(exist_ok=True)
    record(root / "rows.csv", experiment(opt, root))


if __name__ == "__main__":
    main()
