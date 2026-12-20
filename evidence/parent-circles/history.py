"""Read REC endpoints, report only structural summaries for each transition."""
import csv
import json
import sys
from collections import Counter
from math import factorial, prod, sqrt

from archive import RAW, records
from circles import F, profile, single


def summarize(data):
    exp, exp_chains, unconditional, independent, var = [F(0) for _ in range(5)]
    c, hist, size = Counter(), Counter(), Counter()
    for d in data:
        k = len(d["lengths"])
        c["pairs"] += 1
        c["first_odd"] += d["b"] % 2
        c["no_even_cycle"] += d["a"] == d["b"]
        c["single_middle"] += d["middle"] == 1
        c["nonempty"] += (1 << k)-1
        c["proper"] += (1 << k)-2
        c["parity_excluded"] += 0 if d["a"] == d["b"] else 1 << (k-1)
        c["proper_single"] += d["proper_single"]
        c["proper_single_0"] += d["proper_single"] == 0
        c["proper_single_0_k_gt_1"] += k > 1 and d["proper_single"] == 0
        c["proper_single_1"] += d["proper_single"] == 1
        c["one_group"] += k == 1
        c["complete_chains"] += d["complete_chains"]
        c["proper_complement_asymmetric_pairs"] += d["unequal_complements"]
        c["proper_single_complement_also_single"] += d["both_single"]
        c["proper_single_complement_multiple"] += d["proper_single"] - d["both_single"]
        hist.update(d["rings_nonempty"])
        size[d["middle"]] += 1
        exp += F(d["expected_proper_single"])
        exp_chains += F(d["expected_complete_chains"])
        u = F(0) if d["b"] % 2 else F(1, d["b"]+1)
        unconditional += u
        var += u * (1-u)
        independent += u / (d["a"]+1) / single(tuple(d["lengths"]))
    return dict(sorted(c.items())) | {
        "nonempty_hist": dict(sorted(hist.items())),
        "middle_hist": dict(sorted(size.items())),
        "expected_proper_single": float(exp),
        "expected_complete_chains": float(exp_chains),
        "middle_unconditional_expected": float(unconditional),
        "middle_unconditional_sd_if_independent": sqrt(var),
        "middle_conditional_wrong_independent_formula": float(independent),
    }


def analyze(path):
    with (RAW / "two_layer_oracle.csv").open(encoding="utf-8") as f:
        old = {(int(t["graph"]), int(t["transition"])): t for t in csv.DictReader(f)}
    with (RAW / "known-target-groups.csv").open(encoding="utf-8") as f:
        groups = {(int(t["id"]), int(t["k"])): t for t in csv.DictReader(f)}
    data = []
    for g, t, p, q in records(path):
        parts, a, b, mid, ring, prob = profile(p, q)
        k = len(parts)
        shape = sorted(map(len, parts))
        all_bits = (1 << k) - 1
        proper = range(1, all_bits)
        r = old.pop((g, t))
        assert (len(a), len(b), mid) == tuple(int(r[key]) for key in
                                              ("blue_pairs", "red_pairs", "middle_rings"))
        r = groups.pop((g, t))
        assert (k, sum(shape), shape.count(2)) == tuple(int(r[key]) for key in
                                                       ("groups", "changed", "two_groups"))
        expected = sum((prob[m] * prob[all_bits ^ m] for m in proper), F(0)) / prob[-1]
        chains = [1]
        for j in range(1, all_bits + 1):
            chains.append(sum(chains[j ^ (1 << i)] for i in range(k)
                              if j >> i & 1) if ring[j] == 1 else 0)
        data.append({
            "graph": g, "transition": t, "lengths": shape,
            "a": len(a), "b": len(b), "middle": mid,
            "proper_single": ring.count(1)-2, "expected_proper_single": str(expected),
            "complete_chains": chains[-1],
            "expected_complete_chains": str(factorial(k) * prod(single((m,)) for m in shape) / prob[-1]),
            "rings_nonempty": dict(sorted(Counter(ring[1:]).items())),
            "unequal_complements": sum(ring[m] != ring[all_bits ^ m] for m in proper)//2,
            "both_single": sum(ring[m] == ring[all_bits ^ m] == 1 for m in proper),
        })
    assert not old and not groups
    return dict(summary=summarize(data),
                by_graph=[summarize([d for d in data if d["graph"] == g]) for g in range(10)],
                transitions=data)


if __name__ == "__main__":
    print(json.dumps(analyze(sys.argv[1]), indent=2))
