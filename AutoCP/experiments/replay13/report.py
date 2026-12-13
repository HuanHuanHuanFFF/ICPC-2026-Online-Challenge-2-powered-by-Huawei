"""Run score.exe on unique saved answers, validate pairs and aggregate CSVs."""
import csv
import math
import re
import statistics as st
import subprocess
import sys
from collections import defaultdict

from run import BUILD, OUT, CASES


def read(file):
    with file.open(newline="") as f:
        for row in csv.DictReader(f):
            yield {k: (v if k in ("arm", "hash") else float(v)) for k, v in row.items()}


def score(name, path):
    proc = subprocess.run([str(BUILD / "score.exe"), str(BUILD / f"bench0-{name}.in"),
                           str(path)], check=True, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=15, text=True)
    report = proc.stdout
    assert "valid: yes" in report, (name, path, report)
    return float(re.search(r"points:\s*([\d.eE+-]+)", report)[1])


def independent(name):
    """Check every saved permutation against *original*, untightened constraints."""
    tokens = iter((BUILD / f"bench0-{name}.in").read_bytes().split())
    i = lambda: int(next(tokens))
    milli = lambda: round(float(next(tokens)) * 1000)
    n, init, budget = i(), i(), i()
    jobs = [None] + [(milli(), i(), i(), i()) for _ in range(n)]
    q = sum(a[0] for a in jobs[1:])
    g = [milli() for _ in range(n*n)]
    r = [milli() for _ in range(n*n)]
    edges = [(i(), i()) for _ in range(i())]
    windows = [None] + [(i(), i()) for _ in range(n)]
    assert next(tokens, None) is None

    def recompute(order):
        assert sorted(order) == list(range(1, n+1))
        where = {x: j for j, x in enumerate(order, 1)}
        assert all(where[x] < where[y] for x, y in edges)
        assert all(windows[x][0] <= j <= windows[x][1] for x, j in where.items())
        length, cost = init, 0
        for v in order:
            _, a, b, c = jobs[v]
            cost += b*length + c*a
            length += a
        assert cost <= budget
        idx = [(x-1)*n+y-1 for x,y in zip(order, order[1:])]
        gain, risk = sum(g[h] for h in idx), sum(r[h] for h in idx)
        return 100*(q+gain)/(q+100000*(n-1))*math.exp(-cost/budget-2e-6*risk)

    return recompute


def verify(group, names, full=False):
    folder = OUT / group
    answer = folder / "hit.out"
    count = unique = hits = scored = 0
    worst = 0
    with (folder / "score.csv").open("w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["case", "label", "expected", "score", "residual", "scored_as", "external"])
        for name in names:
            memo = {}
            recompute = independent(name)

            def validate(path, label, expected, official=True):
                nonlocal count, unique, worst, scored
                order = tuple(map(int, path.read_text().split()))
                if order not in memo:
                    memo[order] = recompute(order), label, None
                    unique += 1
                actual, first, external = memo[order]
                if external is None and (official or full):
                    external = score(name, path)
                    memo[order] = actual, label, external
                    first = label
                    scored += 1
                error = max(abs(actual-expected), abs(external-expected) if external is not None else 0)
                assert error < 2e-9, (name, label, actual, expected)
                worst = max(worst, error)
                count += 1
                w.writerow([name, label, expected, actual, error, first, external])
                f.flush()
                return order

            rows = list(read(folder / f"{name}.csv"))
            o = validate(folder / f"{name}.O.out", "O", rows[0]["O"])
            start = BUILD / "core13" / "scope9" / f"bench0-{name}.0.{group[-1]}.out"
            assert o == tuple(map(int, start.read_text().split()))
            t = validate(folder / f"{name}.T.out", "T", rows[0]["T"])
            validate(folder / f"{name}.seed.out", "seed", rows[0]["seedbest"])
            for a in rows:
                p = a["arm"]
                validate(folder / f"{name}.{p}.out", p, a["best"])
                validate(folder / f"{name}.{p}.end.out", p + ".end", a["end"], a["high"]>0)
                if not a["high"]:
                    continue
                seen = set()
                for j, line in enumerate((folder / f"{name}.{p}.hits").read_text().splitlines()):
                    value, perm = line.split(maxsplit=1)
                    assert float(value) > a["T"] + .005
                    answer.write_text(perm + "\n")
                    path = validate(answer, p + f".hit{j}", float(value), False)
                    assert path != o and path != t and path not in seen
                    seen.add(path)
                    hits += 1
                assert len(seen) == a["high"]
            print(group, name, "checked", count, "scored", scored, flush=True)
    print(f"{group}: {count} checked incl {hits} distinct/arm hits; {unique} unique; "
          f"{scored} scorer executions; max error {worst:.2g}", flush=True)


def total(rows, metric):
    return sum(r[metric] for r in rows)


def num(x):
    return int(x) if x.is_integer() else round(x, 4)


def summarize(rows, kind, title, print):
    arms = "abxdycn" if kind == "pair" else "ABCR"
    keys = ["tries", "slots", "enough", "ok", "first", "joined", "accepted", "changed",
            "distinct", "raw", "tiny", "high", "large", "safe", "wall", "cpu", "bank"]
    print(f"\n{title} ({len(rows)//len(arms)} starts)")
    print("arm", *keys, "high/wall", "high/cpu", "total(end-O)", "total(best-O)", "1s", "3s")
    for arm in arms:
        a = [r for r in rows if r["arm"] == arm]
        if not a:
            continue
        high = total(a, "high")
        print(arm, *(num(total(a, k)) for k in keys),
              *(round(high/max(1e-10, total(a, k)), 3) for k in ("wall", "cpu")),
              *(round(total(a, k)-total(a, "O"), 6) for k in ("end", "best", "at1", "at3")))
    if kind == "race":
        for aa, bb in ["AB", "AC", "AR", "BR", "CR"]:
            delta = defaultdict(float)
            for r in rows:
                if r["arm"] in (aa, bb):
                    delta[r["case"]] += (r["best"]-r["O"])*(1 if r["arm"] == aa else -1)
            if not delta:
                continue
            pos = sum(v > 1e-9 for v in delta.values())
            neg = sum(v < -1e-9 for v in delta.values())
            print(aa+"-"+bb, f"{pos}/{len(delta)-pos-neg}/{neg}", "total", round(sum(delta.values()), 6),
                  "median", round(st.median(delta.values()), 6), "drop best",
                  round(sum(delta.values())-max(delta.values()), 6))


def matched(runs, print):
    # Strict pairs: same grid time, same start, same parent.
    for arm1, arm2 in ("ab", "xd", "xy"):
        pairs = []
        for dir, name, rows in runs:
            t, o = rows[0]["T"], rows[0]["O"]
            events = defaultdict(dict)
            for e in read(dir / f"{name}.events.csv"):
                events[e["arm"]][e["id"]] = e
            if arm2 != "y":
                assert events[arm1].keys() == events[arm2].keys()
            else:
                assert {j for j, e in events["x"].items() if e["first"]} == events["y"].keys()
            for j, b in events[arm2].items():
                a = events[arm1][j]
                assert a["t"] == b["t"] and a["k"] == b["k"]
                pairs.append((dir.name, name, o, t, a, b))
        for label, sub in [
            ("all", pairs), ("success", [p for p in pairs if p[3] > p[2]+1e-9]),
            ("first", [p for p in pairs if p[4]["first"]]),
            ("charged", [p for p in pairs if p[4]["t"] < 324]),
            ("cool", [p for p in pairs if p[4]["t"] >= 324])]:
            if not sub:
                continue
            raw = []
            for j in (4, 5):
                vals = [(r[0], r[1], r[j]["hash"]) for r in sub
                        if r[j]["new"] and r[j]["score"] > r[3]+.005]
                raw.append((len(vals), len(set(vals))))
            win = sum(a["score"] > b["score"]+1e-9 for *_, a, b in sub)
            lose = sum(b["score"] > a["score"]+1e-9 for *_, a, b in sub)
            diff = [a["score"]-b["score"] for *_, a,b in sub]
            print(arm1+"/"+arm2, label, len(sub), "raw,uniq", *raw,
                  "W/D/L", win, len(sub)-win-lose, lose, "median", round(st.median(diff), 6))


def aggregate(groups, names):
    kind = groups[0][:-1]
    assert all(group[:-1] == kind for group in groups)
    arms = "abxdycn" if kind == "pair" else "ABCR"
    lines = []

    def emit(*args):
        lines.append(" ".join(map(str, args)))

    emit("case O T-O seedbest-O | high per arm", arms, "| best-O per arm")
    runs = []
    rows = []
    for group in groups:
        directory = OUT / group
        for name in names:
            batch = list(read(directory / f"{name}.csv"))
            assert len(batch) == len(arms)
            runs.append((directory, name, batch))
            for a in batch:
                a["case"] = name
                a["group"] = group
            batch.sort(key=lambda a: arms.index(a["arm"]))
            r = batch[0]
            emit(group + "/" + name, round(r["O"], 6), round(r["T"]-r["O"], 6),
                 round(r["seedbest"]-r["O"], 6), "|", *(int(a["high"]) for a in batch),
                 "|", *(round(a["best"]-a["O"], 6) for a in batch))
            rows.extend(batch)
    summarize(rows, kind, "All", emit)
    success = [r for r in rows if r["T"] > r["O"]+1e-9]
    if len(success) != len(rows):
        summarize(success, kind, "T > O", emit)
    if len(groups) > 1:
        for g in groups:
            summarize([r for r in rows if r["group"] == g], kind, g, emit)
    if kind == "pair":
        matched(runs, emit)
    tag = "-".join(groups)
    with (OUT / (tag + ".csv")).open("w", newline="") as f:
        writer = csv.DictWriter(f, list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)
    text = "\n".join(lines)+"\n"
    (OUT / (tag + ".txt")).write_text(text)
    print(text)


def census(groups):
    lines = []
    rows = defaultdict(list)
    for group in groups:
        directory = OUT / group
        for name in CASES:
            batch = list(read(directory / f"{name}.csv"))
            prob = list(read(directory / f"{name}.prob.csv"))
            paired = OUT / ("pair" + group[-1])
            assert (directory / f"{name}.T.out").read_bytes() == (paired / f"{name}.T.out").read_bytes()
            pair_stats = {q["arm"]: q for q in read(paired / f"{name}.csv")}

            def hit_set(source, arm, row):
                if not row["high"]:
                    return set()
                items = set((source / f"{name}.{arm}.hits").read_text().splitlines())
                assert len(items) == row["high"]
                return items

            for a, b in zip(batch, prob):
                assert a["arm"] == b["arm"]
                a["round"] = group
                key = a["arm"].lower()
                sub = pair_stats[key]
                assert sub["end"] <= a["end"]+1e-9
                assert hit_set(paired,key,sub) <= hit_set(directory,a["arm"],a)
                a.update(b)
                rows[a["arm"]].append(a)
            lines.append(" ".join([group, name] + [
                f"{a['arm']}: {int(a['ok'])} swaps {int(a['first'])} tree {int(a['distinct'])} distinct "
                f"{int(a['high'])} high p={a['pHigh']:.3g} max={a['end']-a['T']:+.6f}" for a in batch
            ]))
    for arm, batch in rows.items():
        lines.append(arm + " totals " + " ".join(
            f"{k}={num(total(batch,k))}" for k in
            ("slots", "enough", "pairs", "ok", "first", "starts", "changed", "distinct",
             "raw", "tiny", "high", "large", "wall")))
        lines.append(arm + " means " + " ".join(
            f"{k}={st.mean(a[k] for a in batch):.8g}" for k in
            ("pSwap", "pTree", "pEnd", "pWin", "pHigh")))
        lines.append(f"{arm} sum(max-T) {sum(a['end']-a['T'] for a in batch):.8g}")
        for g in groups:
            sub = [a for a in batch if a["round"] == g]
            upper = sum(max(a["best"],a["seedbest"])-a["O"] for a in sub)
            lines.append(f"{arm} {g} upper incl bank and intermediate records over O {upper:.8g}")
    text = "\n".join(lines)+"\n"
    print(text)
    (OUT / ("-".join(groups)+".txt")).write_text(text)


if __name__ == "__main__":
    groups = sys.argv[2:]
    assert groups and all(g in ("pair2", "pair3", "race2", "race3", "census2", "census3") for g in groups)
    if sys.argv[1] in ("verify", "verify-all"):
        for g in groups:
            verify(g, CASES, sys.argv[1]=="verify-all")
    elif sys.argv[1] == "census":
        census(groups)
    else:
        assert sys.argv[1] == "summary"
        aggregate(groups, CASES)
