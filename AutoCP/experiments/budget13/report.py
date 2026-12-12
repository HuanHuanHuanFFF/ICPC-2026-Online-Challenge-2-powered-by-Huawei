"""Paired, unrounded total per four development graphs (seeds are averaged first)."""
import argparse
import csv
import math
import statistics
from collections import defaultdict
from lab import OUT


def load(tag):
    result = defaultdict(dict)
    with (OUT / tag / "log.csv").open(newline="") as f:
        for row in csv.DictReader(f):
            name, seed, mode = (row.pop(col) for col in ("case", "seed", "mode"))
            result[(name, seed)][mode] = {k: float(v) if k not in ("initHash", "cheapHash") else v
                                          for k, v in row.items() if v}
    for rows in result.values():
        for k in ("initHash", "cheapHash", "initCost", "initP", "cheapCost", "budget", "rounds"):
            assert len({row[k] for row in rows.values()}) == 1, k
    return result


def summarize(data, field="P", modes=None):
    group = defaultdict(list)
    modes = modes or sorted(set.intersection(*(set(rows) for rows in data.values())))
    sample = defaultdict(set)
    for (case, seed), rows in sorted(data.items()):
        key = case.split("-")[-1] if case.startswith("bind") else "bench"
        group[key].append(rows)
        sample[key].add(case)
    for key in sorted(group, key=lambda k: int(k) if k.isdigit() else 0):
        G = group[key]
        print(f"{key}: {len(sample[key])} cases * {len(G)/len(sample[key]):g} seeds. Ref={modes[0]}.")
        print("mode     total  diff W/= /L   min-d  max-d   sa_ms   post  moved% hard% stuck% over% reset avgLam avgOff")
        for mode in modes:
            def avg(expr):
                return statistics.mean(expr(r[mode]) for r in G)
            diffs = [r[mode][field]-r[modes[0]][field] for r in G]
            wins = sum(d > 1e-9 for d in diffs)
            losses = sum(d < -1e-9 for d in diffs)
            print(f"{mode:6s} {avg(lambda r:r[field])*len(sample[key]):7.3f} {statistics.mean(diffs)*len(sample[key]):+6.3f} "
                  f"{wins:2d}/{len(G)-wins-losses:2d}/{losses:2d} {min(diffs):+6.3f} {max(diffs):+6.3f} "
                  f"{avg(lambda r:r['sa_ms']):6.1f} {avg(lambda r:r['post_ms']):6.1f} "
                  f"{100*avg(lambda r:r['moves']/r['rounds']/256):6.2f} "
                  f"{100*avg(lambda r:r['hard']/r['rounds']):5.1f} "
                  f"{100*avg(lambda r:r['hardStuck']/r['rounds']):5.1f} "
                  f"{100*avg(lambda r:r['over']/r['rounds']):5.1f} "
                  f"{avg(lambda r:r['repairs']):5.2f} {avg(lambda r:r['meanLambda']):6.2f} "
                  f"{avg(lambda r:r['meanOffset']):+6.2f}")


def paired(data, baseline, target):
    stats = defaultdict(list)
    for (case, seed), rows in sorted(data.items()):
        a, b = rows[baseline], rows[target]
        d = b["P"] - a["P"]
        M = d / math.log(b["P"]/a["P"]) if d else a["P"]
        parts = [math.log(b["Q"]/a["Q"]), (a["cost"]-b["cost"])/a["budget"], 2e-6*(a["R"]-b["R"])]
        assert abs(sum(parts)*M - d) < 1e-9
        stats[case].append((d, b["sa"] - a["sa"], *(M*t for t in parts), a["sa_ms"], b["sa_ms"]))
    print("case             final  dSA   dQ   dC   dR   msRef  msNew")
    for case, xs in stats.items():
        print(f"{case:18s}", " ".join(f"{statistics.mean(x):+.4f}" for x in zip(*xs)))


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("tag")
    parser.add_argument("--field", default="P")
    parser.add_argument("--modes", default="")
    parser.add_argument("--pair")
    args = parser.parse_args()
    data = load(args.tag)
    if args.pair:
        paired(data, *args.pair.split(","))
    else:
        summarize(data, args.field, args.modes.split(",") if args.modes else None)
