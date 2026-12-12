"""Decompose paired effects without treating repeated budgets as independent graphs."""
import csv
import argparse
import ast
from statistics import mean
from report import load
from lab import OUT


def paired(rows, a, b, k="P"):
    return rows[b][k] - rows[a][k]


def inspect(data):
    modes = set.intersection(*(set(rows) for rows in data.values()))
    pairs = "A:B B:C C:D D:E A:E A:P A:H E:F A:B@A B@A:B A:E@A E@A:E D:E@D E@D:E B:V V:E A:X A:Y A:Z E:X E:Y E:Z X:Y Y:Z R:E T:E R:P T:P A0:A B0:B C0:C D0:D E0:E H0:H".split()
    for suffix in ("20", "100", "300", "ordinary"):
        subset = {(case, seed): rows for (case, seed), rows in data.items()
                  if (case.split("-")[-1] if case.startswith("bind") else "ordinary") == suffix}
        if not subset:
            continue
        samples = len({seed for case, seed in subset})
        g = list(subset.values())
        print(f"{suffix}: {len(g)} cases x seeds, averaged over {samples} seeds")
        print("a:b      dSA      dP       W/= /L     min dP    max dP")
        for p in pairs:
            a, b = p.split(":")
            if {a, b} - modes:
                continue
            ds = [paired(rows, a, b) for rows in g]
            w, l = sum(d > 1e-9 for d in ds), sum(d < -1e-9 for d in ds)
            delta_sa = sum(paired(rows, a, b, "sa") for rows in g) / samples
            print(f"{p:8s} {delta_sa:+7.3f} {sum(ds)/samples:+7.3f}   {w:2d}/{len(g)-w-l:2d}/{l:2d} "
                  f" {min(ds):+8.4f} {max(ds):+8.4f}")
        entries = [(r["A"], str(i)) for r in g for i in range(int(r["A"]["hardEntries"]))]
        overs = [(r, i) for r, i in entries if r["excess"+i] > 0]
        print(f"A over at hard switch: {len(overs)}/{len(entries)};"
              f" no move until end: {sum(r['first'+i]<0 for r,i in overs)}/{len(overs)}; "
              f" end-of-batch hard & overspent: {sum(r['A']['hardStuck'] for r in g):.0f}/{sum(r['A']['hard'] for r in g):.0f}; "
              f" observed overspent anywhere: {sum(r['A']['over']>0 for r in g)}/{len(g)}")
        if "D" in modes:
            print("Static initial price(s)", sorted(set(round(r["D"]["maxLambda"], 1) for r in g)))
        if "P" in modes:
            print(f"P active: {sum(r['P']['bind'] for r in g):.0f}/{len(g)}")
            for rows in g:
                if not rows["P"]["bind"]:
                    assert all(rows["P"][k]==rows["A"][k] for k in ("moves","over","cost","Q","R","P"))
        if "R" in modes:
            print(f"R still over budget at end of {sum(r['R']['hardStuck'] for r in g):.0f} hard batches; "
                  f"{sum(r['R']['hardStuck']==r['R']['hard'] for r in g)} entire hard epochs stuck")
        if "F" in modes:
            assert all(r["F"]["sa"] == r["E"]["sa"] for r in g)
            print(f"F full extra calls: pre-post gain {sum(r['F']['afterForest']-r['F']['sa'] for r in g)/samples:.5f}, "
                  f"mean {mean(r['F']['forest_ms'] for r in g):.1f} ms")
        if "X" in modes:
            print(f"X active: {sum(r['X']['maxLambda']>1 for r in g)}/{len(g)}")
        elif "Z" in modes and "trigger" in g[0]["Z"]:
            print(f"Z active: {sum(r['Z']['trigger']>=0 for r in g)}/{len(g)}")
        for mode in modes:
            if "@" in mode:
                parent = mode.split("@")[1]
                assert all(r[mode]["meanOffset"] == r[parent]["meanOffset"] for r in g)


def wall(tag):
    with (OUT / tag / "wall.csv").open() as f:
        rows = list(csv.DictReader(f))
    assert len(rows) % 2 == 0
    for suffix in ("20", "100", "300", "ordinary"):
        a = [row for row in rows if (row["case"].split("-")[-1] if row["case"].startswith("bind") else "ordinary") == suffix]
        if not a:
            continue
        per = []
        for i in range(0, len(a), 2):
            x, y = sorted(a[i:i+2], key=lambda r: r["mode"])
            assert x["case"] == y["case"] and x["run"] == y["run"]
            per.append(float(y["points"]) - float(x["points"]))
            print(x["case"], x["run"], y["mode"], round(per[-1], 5))
        print("sum", suffix, sum(per)/len({row["run"] for row in a}), "wins", sum(v > 0 for v in per), len(per),
              "max elapsed", max(float(row["elapsed"]) for row in a))


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("tag")
    ap.add_argument("--wall", action="store_true")
    ap.add_argument("--reference", help="load existing controls at identical seed and budget")
    args = ap.parse_args()
    if args.wall:
        wall(args.tag)
    else:
        data = load(args.tag)
        if args.reference:
            controls = load(args.reference)
            settings = [ast.literal_eval((OUT/tag/"options.txt").read_text()) for tag in (args.tag,args.reference)]
            for field in ("rounds","circuits","relink","native","exe"):
                assert settings[0][field] == settings[1][field]
            for key, rows in data.items():
                example = next(iter(rows.values()))
                for mode, ref in controls[key].items():
                    assert mode not in rows
                    for col in ("rounds", "budget", "initHash", "cheapHash", "initP"):
                        assert ref[col] == example[col]
                    rows[mode] = ref
        inspect(data)
