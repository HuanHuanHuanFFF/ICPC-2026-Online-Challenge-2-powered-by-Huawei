"""Post-stratify finite histograms. Simulation errors concern numerical integration only."""
from fractions import Fraction as F
from json import dumps, loads
from math import sqrt
from archive import ROOT


def read(stem):
    return loads((ROOT / f"{stem}.json").read_text(encoding="utf-8"))


def pool(histograms, statistic):
    total, variance = F(0), F(0)
    for multiplicity, exact, hist in histograms:
        count = sum(hist.values())
        first = sum(statistic(k)*n for k,n in hist.items())
        second = sum(statistic(k)**2*n for k,n in hist.items())
        total += multiplicity*F(first, count)
        if not exact:
            variance += F(multiplicity**2*(count*second - first**2), count**2*(count-1))
    return {"sum": float(total), "estimated_simulation_se": sqrt(variance)}


def report(histograms):
    return {key: pool(histograms, stat) for key,stat in
            [("single", lambda x: int(x == 1)), ("eight_plus", lambda x: int(x >= 8)),
             ("total_rings", lambda x: x)]}


def run():
    old = read("history")["transitions"]
    random = read("conditional")["shapes"]
    axes = read("axes")
    counts = read("moments")["pairs"]
    physical = report([(r["multiplicity"], r["exact"], dict(enumerate(r["counts_from_one"], 1)))
                       for r in random])
    anchored = report([(1, r["sentinel_fixed"]["space"] <= axes["limit"],
                        {int(k):v for k,v in r["sentinel_fixed"]["hist"].items()})
                       for r in axes["pairs"]])
    observed = report([(1, True, {r["middle"]: 1}) for r in old])
    for group, prefix in [(physical, "conditioned_"), (anchored, "axis_"), (observed, "")]:
        for size in ("one", "two"):
            total = sum(F(r[prefix+size]) for r in counts)
            group[size] = {"exact": str(total), "decimal": float(total)}
        group["short"] = group["one"]["decimal"] + group["two"]["decimal"]
    assert len(counts) == len(old) == sum(r["multiplicity"] for r in random)
    backup = [r for r in old if (r["graph"], r["transition"]) != (7, 8)]
    return {"observed": observed, "uniform_both_single": physical,
            "sentinel_axis": anchored,
            "short_fraction": (observed["short"] - physical["short"]) /
                (observed["total_rings"]["sum"] - physical["total_rings"]["sum"]),
            "chain_without_7_8": {"observed": sum(r["complete_chains"] for r in backup),
                "expected": float(sum(F(r["expected_complete_chains"]) for r in backup))},
            "nontrivial_lower_bound_pairs": sum(
                3*len(r["lengths"]) - sum(r["lengths"]) > 2 for r in old)}


if __name__ == "__main__":
    print(dumps(run(), indent=2))
