"""Summarize study.py CSV, optionally audit saved .all and .out against the inputs."""
import argparse
import csv
import statistics as stat
from collections import defaultdict
from study import OUT, cases, verify, independent, sample, read_order, arcs, record


def load(tag, replay):
    folder = OUT / tag
    with (folder / "rows.csv").open(encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f))
    check = None
    last = None
    for row in rows:
        for k, v in row.items():
            if k not in ("name", "pair", "mode", "hints", "pick"):
                row[k] = float(v)
        if replay:
            pair, name, trial, mode = row["pair"], row["name"], int(row["trial"]), row["mode"]
            if last != (pair, name):
                _, inst, af, tf = next(x for x in cases(pair) if x[0] == name)
                check = independent(inst)
                a, t = read_order(af), read_order(tf)
                assert abs(check(a, []) - row["A"]) < 1e-8
                assert abs(check(t, []) - row["T"]) < 1e-8
                diff = sorted(arcs(t) - arcs(a))
                last = (pair, name)
            seed, fix = sample(pair, name, diff, trial, row.get("pick","random"), check, a)
            assert row["seed"] == seed
            assert row["hints"] == ",".join(str(z) for arc in fix for z in arc)
            original = row.copy()
            verify(row, inst, folder / f"{pair}_{name}_{trial}_{mode}", check, fix)
            assert original == row
        yield row


def aggregate(group, rows):
    def total(k):
        return sum(r[k] for r in rows)

    def ratio(a, b):
        return round(100 * total(a) / total(b), 3) if total(b) else None

    def count(k):
        return sum(r[k] > 0 for r in rows)

    def med(values):
        return round(stat.median(values), 6) if values else None

    scored = [r for r in rows if r["valid"]]
    res = dict(group=group, runs=len(rows), hits=int(total("hit")), arithmetic=int(total("rawhit")),
               with_valid=len(scored), with_improvement=count("better"),
               with_cover=count("covers"), with_path=count("paths"), with_window=count("windowOK"),
               relaxed=sum(r["bestRelax"] >= r["target"] for r in rows),
               fake_pct=ratio("fakeMs", "elapsed"), fakeB_pct=ratio("fakeBudgetMs", "elapsed"),
               repeat_pct=ratio("repeat", "transitions"), degree_pct=ratio("degEvents", "events"),
               setup_ms=med([r["setupMs"] for r in rows]), median_ms=med([r["elapsed"] for r in rows]),
               max_ms=round(max(r["elapsed"] for r in rows), 3),
               median_cands=int(stat.median(r["candidates"] for r in rows)),
               valid_gap=med([r["replay"] - r["A"] for r in scored]),
               max_gap=round(max(r["replay"] - r["A"] for r in scored), 7) if scored else None,
               cand_per_record=round(total("candidates")/total("records")) if total("records") else None,
               sec=round(total("elapsed")/1000, 3))
    for key in ("valid", "better", "met", "records", "candidates", "scans", "moves", "events",
                "singles", "swaps", "groups", "times", "loads", "covers", "paths", "windowOK",
                "dagOK", "legalVisits", "goalEvents", "zEvents", "degEvents", "posEvents",
                "budgetEvents", "headTries", "swapTries", "transitions", "repeat"):
        res[key] = int(total(key))
    return res


def summarize(tag, option):
    groups = defaultdict(list)
    for row in load(tag, option.replay):
        if option.trial is not None and int(row["trial"]) != option.trial:
            continue
        label = row["mode"] + ":" + row["pair"]
        if option.by_name or row["pair"] == "toy":
            label += ":" + row["name"]
        groups[label].append(row)
        if row["pair"] != "toy" and not option.by_name:
            groups[row["mode"]+":pooled"].append(row)
    for group, rows in groups.items():
        a = aggregate(group, rows)
        if option.full:
            print(group, a)
        else:
            keys = ["runs", "hits", "with_valid", "with_improvement", "valid", "better", "with_cover",
                    "with_path", "relaxed", "fake_pct", "repeat_pct", "degree_pct", "max_gap"]
            print(f"{group:25}", *(f"{str(a[k]):>7}" for k in keys))
        yield a


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("tags", nargs="+")
    p.add_argument("--replay", action="store_true")
    p.add_argument("--by-name", action="store_true")
    p.add_argument("--trial", type=int)
    p.add_argument("--full", action="store_true")
    options = p.parse_args()
    for tag in options.tags:
        if not options.full:
            print(f"{tag:25}    runs    hits   legal   imp_r   valid     imp   cover    path relaxed   fake% repeat%    deg%    maxGap")
        label = ("names" if options.by_name else "summary")
        if options.trial is not None:
            label += str(options.trial)
        record(OUT / tag / (label + ".csv"), summarize(tag, options))
