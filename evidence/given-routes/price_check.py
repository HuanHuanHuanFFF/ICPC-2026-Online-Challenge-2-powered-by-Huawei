"""Certify the order of given rows and all positive common linear prices for that order."""
import argparse
import csv
import io
import json
from collections import defaultdict
from dataclasses import dataclass
from decimal import Decimal
from fractions import Fraction as F
from itertools import combinations
from math import comb
from pathlib import Path

HERE = Path(__file__).resolve().parent


@dataclass(frozen=True)
class Entry:
    label: str
    H: int
    cost: F
    risk: F
    score: Decimal
    sha: str
    C: int
    R: int


def log_interval(h1, h0):
    """Eight terms of 2*atanh. The remaining denominators are all at least 17."""
    z = F(abs(h1 - h0), h1 + h0)
    lo = sum(2 * z**i / i for i in range(1, 17, 2))
    hi = lo + 2 * z**17 / (17 * (1 - z * z))
    return (lo, hi) if h1 >= h0 else (-hi, -lo)


def direction(interval, paid):
    lo, hi = interval
    if lo > paid:
        return 1
    if hi < paid:
        return -1
    if lo == hi == paid:
        return 0
    raise ArithmeticError("log bounds inconclusive")


def common_price(comparisons, k):
    lower, upper = F(0), None
    lo_pair = hi_pair = "-"
    for a, b in comparisons:
        dt = b.cost - a.cost + b.risk - a.risk
        dh = b.H - a.H
        if b.score <= a.score or direction(log_interval(b.H, a.H), dt) != 1:
            raise ValueError(f"ranking not certified: {a.label}, {b.label}")
        if dt < 0 and dh / dt > lower:
            lower, lo_pair = dh / dt, f"{a.label},{b.label}"
        if dt > 0 and (upper is None or dh / dt < upper):
            upper, hi_pair = dh / dt, f"{a.label},{b.label}"
    possible = upper is None or lower < upper
    first = k > lower and (upper is None or k < upper)
    return [lower, lo_pair, "inf" if upper is None else upper, hi_pair,
            int(possible), k, int(first)]


def independent_prices(name, rank):
    """Check explicit certificates only on the three failed common-price rankings."""
    if name == "dev-window-pins-02":
        beta = F(46_375_000)
        gamma = beta * F(1999, 2000)
        margins = [b.H - a.H - beta * (b.cost - a.cost) - gamma * (b.risk - a.risk)
                   for a, b in zip(rank, rank[1:])]
        if min(margins) <= 0:
            raise ValueError("split price certificate failed")
        return dict(beta=str(beta), gamma=str(gamma), min_margin=str(min(margins)))

    # Zero-based rank indices. The three comparisons all increase true score.
    pairs, weights = {
        "dev-risk-coupled-01": ([(2, 3), (3, 4), (12, 13)],
                                [784425773668, 5288294249612, 3730692008245]),
        "dev-risk-coupled-02": ([(17, 18), (18, 19), (19, 20)],
                                [12454342935695, 364888867875, 7426763511778]),
    }[name]
    if any(i >= j for i, j in pairs) or min(weights) <= 0:
        raise ValueError("invalid orientation or weight")

    def det(u, v):
        return u[1]*v[2] - v[1]*u[2]

    n = len(rank)
    differences = {(i, j): (b.H-a.H, b.C-a.C, b.R-a.R)
                   for (i, a), (j, b) in combinations(enumerate(rank), 2)}
    diffs = [differences[p] for p in pairs]
    total = [sum(w*d[k] for w, d in zip(weights, diffs)) for k in range(3)]
    if total[1:] != [0, 0] or total[0] >= 0:
        raise ValueError("weighted contradiction failed")

    # Verify minimality within this finite set, for unrestricted signed prices.
    if any(not det(differences[i,j], differences[j,k]) for i,j,k in combinations(range(n), 3)):
        raise ValueError("collinear triple")
    bad_four = 0
    for i,j,k,l in combinations(range(n), 4):
        x, y, z = differences[i,j], differences[j,k], differences[k,l]
        w = (det(y,z), det(z,x), det(x,y))
        if max(w) <= 0:
            w = tuple(-t for t in w)
        if min(w) >= 0 and sum(t*d[0] for t,d in zip(w,(x,y,z))) <= 0:
            bad_four += 1
    minimum = 4 if bad_four else 5
    if len({i for p in pairs for i in p}) != minimum:
        raise ValueError("minimality certificate inconclusive")
    return dict(triples_noncollinear=comb(n,3), fours_checked=comb(n,4),
                fours_impossible=bad_four, minimum=minimum,
                comparisons=[(rank[i].label, rank[j].label) for i,j in pairs],
                differences_H_C_R=diffs, weights=weights, weighted_H_C_R=total)


def certify(panel):
    graphs = defaultdict(dict)
    with (HERE / f"{panel}-routes.tsv").open(encoding="ascii") as data:
        for r in csv.DictReader(data, delimiter="\t"):
            name, key = r["case"], r["label"]
            graphs[name][key] = Entry(key, int(r["Q_milli"]) + int(r["G_milli"]),
                                      F(int(r["C"]), int(r["B"])), F(int(r["R_milli"]), 500000),
                                      Decimal(r["score"]), r["word_sha"], int(r["C"]), int(r["R_milli"]))

    # Original direction fixed by the paired ledger. Count flips at each of four common corners.
    counts = defaultdict(lambda: [0] * 6)
    matched = defaultdict(list)
    with (HERE / f"{panel}-pairs.tsv").open(encoding="ascii") as data:
        for r in csv.DictReader(data, delimiter="\t"):
            name, arm, k = r["case"], r["arm"], r["k"]
            g = graphs[name]
            a, b = (g[str(int(k)-1)], g[k]) if arm == "rec" else (g[f"{k}:1"], g[f"{k}:{arm}"])
            interval = log_interval(b.H, a.H)
            dc, dr = b.cost - a.cost, b.risk - a.risk
            base = direction(interval, dc + dr)
            if base != int(r["direction"]):
                raise ValueError((name, arm, k))
            cell = counts[name, arm]
            if not base:
                continue
            matched[name].append((a, b) if base > 0 else (b, a))
            cell[0] += 1
            turns = [direction(interval, (i * dc + j * dr) / 20) == -base
                     for i in (19, 21) for j in (19, 21)]
            cell[1] += any(turns)
            for t, flip in enumerate(turns, 2):
                cell[t] += flip

    for name, g in graphs.items():
        words = {}
        for entry in g.values():
            words.setdefault(entry.sha, entry)
        rank = sorted(words.values(), key=lambda r: r.score)
        k = next(iter(g.values())).H
        full = common_price(zip(rank, rank[1:]), k)
        fixed = common_price(matched[name], k)
        cert = None if full[4] else independent_prices(name, rank)
        yield ([panel, name, len(rank), *full, fixed[0], fixed[2], fixed[4], fixed[6]],
               {arm: row for (graph, arm), row in counts.items() if graph == name}, cert)


def main(panel, record):
    ranked, corners = io.StringIO(), io.StringIO()
    w, c = [csv.writer(f, delimiter="\t", lineterminator="\n") for f in (ranked, corners)]
    w.writerow(("panel case unique lower tight_lower upper tight_upper possible first_H first_preserves "
                "matched_lower matched_upper matched_possible matched_first").split())
    c.writerow("panel case arm strict any_corner -- -+ +- ++".split())
    certificates = {}
    for row, arms, cert in certify(panel):
        if cert:
            certificates[row[1]] = cert
        w.writerow(row)
        for arm, numbers in arms.items():
            c.writerow([*row[:2], arm, *numbers])
    files = {"prices.tsv": ranked.getvalue(), "corners.tsv": corners.getvalue()}
    if panel == "dev":
        files["certificates.json"] = json.dumps(certificates, indent=2) + "\n"
    for key, text in files.items():
        path = HERE / f"{panel}-{key}"
        if record:
            path.write_bytes(text.encode())
        elif path.read_bytes() != text.encode():
            raise ValueError(f"ledger mismatch in {path}")
    print(panel, "certified")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--record", action="store_true")
    args = parser.parse_args()
    for dataset in ("probes", "dev"):
        main(dataset, args.record)
