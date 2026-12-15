"""Compare historical and current per-test records. No case identifiers enter any solver."""
import csv
from collections import defaultdict, Counter
from decimal import Decimal, ROUND_HALF_UP
from pathlib import Path

HERE = Path(__file__).resolve().parent
CP = HERE.parents[1]


def read(file):
    with file.open(encoding="utf-8-sig") as f:
        return list(csv.DictReader(f))


def points(raw):
    return Decimal(raw).quantize(Decimal(".001"), rounding=ROUND_HALF_UP)


def coverage():
    runs = defaultdict(dict)
    early = read(CP / "CF2291A_scores.csv")
    for name in ("V1a","V2","V1b","V3","V4","V4.1"):
        runs[name] = {int(row["test"]): points(row[name + "_raw"]) for row in early}
    for table, col in (("CF2291A_online.csv","raw"), ("experiments/silicon13/online.csv","raw"),
                       ("experiments/round14/online.csv","points"), ("experiments/follow14/points.csv","points"),
                       ("experiments/evo15/points.csv","points"), ("experiments/r16/points.csv","points")):
        for row in read(CP / table):
            key = row["submission"]
            t = int(row["test"])
            if t in runs[key]:
                raise ValueError(f"Duplicate {key} case {t}")
            runs[key][t] = points(row[col])
    if not all(set(s) == set(range(1,26)) for s in runs.values()):
        raise ValueError("Incomplete per-test information")
    active = {row["submission"]: row for row in read(HERE/"online.csv") if row["official"]}
    old = runs.keys() - active.keys()
    if len(old) != 140 or not active.keys() <= runs.keys():
        raise ValueError("Expected all prior submissions and all new scores")
    native = {sid for sid, rec in active.items()
              if rec["source"].startswith("CF2291A-EvoX-") and "-Port" not in rec["source"]
              and "-Recovered" not in rec["source"] and rec["version"]!="V103"}
    best = max(native, key=lambda x: Decimal(active[x]["official"]))
    records = []
    for t in range(1,26):
        def top(group):
            return max(runs[x][t] for x in group)
        def owners(group):
            value = top(group)
            return " ".join(sorted(active[x]["version"] for x in group if runs[x][t] == value))
        ref = runs["402052595"][t]
        records.append(dict(test=t, historical_record=top(old), v44_3=ref, current_record=top(active),
                            current_owners=owners(active), native_record=top(native), native_owners=owners(native),
                            native_best_program=active[best]["version"], native_best_score=runs[best][t],
                            historical_gain=max(0,top(active)-top(old)), native_gap=ref-top(native)))
    return records, len(active), len(native)


def main():
    rows, count, native = coverage()
    with (HERE / "coverage.csv").open("w", newline="", encoding="utf8") as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)
    print(count, "current scores,", native, "unmodified native solvers")
    for name in ("historical_record", "v44_3", "current_record", "native_record", "historical_gain"):
        print(name, sum(row[name] for row in rows))
    print("native vs V44.3", Counter((x["native_gap"]>0)-(x["native_gap"]<0) for x in rows))
    print("largest gaps", [(row["test"], str(row["native_gap"])) for row in
                           sorted(rows, key=lambda v: -v["native_gap"])[:5]])


if __name__ == "__main__":
    main()
