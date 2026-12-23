"""Independent local rank and order check for the archived eight-word contrasts."""
from collections import Counter, defaultdict
from fractions import Fraction as F
from functools import cmp_to_key
from hashlib import sha256
import csv
import sys

from check_panel import HERE, get_cases, log_interval, tsv, key, route_sha
from check_spaces import rank


def reconstruct(g, order, rec):
    A, B = order
    x, u, v, w = (int(rec[name]) for name in ("x", "u", "v", "w"))
    selected = {x, u, v, w}
    pos = [{z: i for i, z in enumerate(path)} for path in order]
    host = int(rec["host"] == "B")
    pivot = sum(pos[host][i] for i in selected)
    prefix, suffix = [], []
    for i in order[host]:
        if i not in selected:
            early = any(pos[0][i] < pos[0][j] and pos[1][i] < pos[1][j] for j in selected)
            late = any(pos[0][i] > pos[0][j] and pos[1][i] > pos[1][j] for j in selected)
            assert not (early and late)
            if not (early or late):
                early = 4*pos[host][i] < pivot
            (prefix if early else suffix).append(i)
    assert len(prefix)+1 == int(rec["start"])
    paths, signs = [], []
    for k in range(4):
        for i, j in ((u, v), (v, u)):
            left = rec["w_left"] == "1"
            local = [w, i, j] if left else [i, j, w]
            local.insert(k, x)
            paths.append(tuple(prefix + local + suffix))
            signs.append((1 if i == u else -1)*(-2 if k == (0 if left else 3) else 1))
    digest = sha256("".join(map(route_sha, paths)).encode("ascii")).hexdigest()
    assert digest == rec["path8_sha"]
    tight = all(min(pos[0][z], pos[1][z]) <= i <= max(pos[0][z], pos[1][z])
                for p in paths for i, z in enumerate(p))
    assert int(tight) == int(rec["tight"])
    return paths + [A, B], signs + [0, 0]


def read_path(g, path):
    pos = {v: i for i, v in enumerate(path, 1)}
    assert len(pos) == len(path) == g.n and all(pos[i] < pos[j] for i, j in g.edges)
    H, risk, length, cost, prev = g.Q, 0, g.L, 0, 0
    for i, v in enumerate(path, 1):
        assert g.windows[v][0] <= i <= g.windows[v][1]
        cost += length*g.p[v] + g.q[v]*g.O[v]
        length += g.O[v]
        H += g.G[prev][v]
        risk += g.R[prev][v]
        prev = v
    assert cost <= g.B and H > 0
    return H, cost, risk, F(cost, g.B)+F(risk, 500000)


def true_order(a, b):
    if a[0] == b[0]:
        return (a[3] < b[3]) - (a[3] > b[3])
    lower, upper = log_interval(a[0], b[0])
    delta = a[3]-b[3]
    if upper < delta:
        return -1
    if lower > delta:
        return 1
    raise ArithmeticError("inconclusive order comparison")


def analyze(g, paths, signs):
    # The Gram matrix of [1,adjacency], formed independently by set overlap.
    arcs = [set(zip(p, p[1:])) for p in paths]
    gram = [[1+len(a & b) for a in arcs] for b in arcs]
    assert rank(r[:8] for r in gram[:8]) == 7
    augmented = rank(gram)
    assert all(sum(v*w for v, w in zip(signs, row)) == 0 for row in gram)
    values = [read_path(g, path) for path in paths]
    assert all(sum(v*w[j] for v, w in zip(signs, values)) == 0 for j in (0, 2))
    fee = sum(v*w[1] for v, w in zip(signs, values))
    sort = sorted(range(10), key=cmp_to_key(lambda i, j: true_order(values[i], values[j])))
    bands = []
    for i in sort:
        if not bands or true_order(values[bands[-1][0]], values[i]):
            bands.append([])
        bands[-1].append(i)
    partial, running = [], 0
    for band in bands:
        running += sum(signs[i] for i in band)
        partial.append(running)
    assert running == 0
    compatible = min(partial) < 0 < max(partial) or min(partial) == max(partial) == 0
    # A constructive exact check: multiply positive partial sums by minus
    # the sum of negative terms, negative ones by the sum of positive terms.
    if compatible:
        pos = sum(k for k in partial if k > 0)
        neg = -sum(k for k in partial if k < 0)
        scores = [0]*10
        cur = 0
        for band, k in zip(bands, partial):
            for i in band:
                scores[i] = cur
            cur += neg if k > 0 else pos if k < 0 else 1
        assert sum(i*j for i, j in zip(scores, signs)) == 0
        assert all(scores[b[0]] < scores[c[0]] for b, c in zip(bands, bands[1:]))
    rank10 = [""]*10
    for i, level in enumerate(bands):
        for j in level:
            rank10[j] = i+1
    info = dict(rank10=augmented, distinct=len(set(paths)), bands=len(bands),
                lo=min(partial), hi=max(partial), ordinal8=int(compatible),
                ordinal10=int(compatible) if augmented == 9 else "unknown")
    detail = [dict(i=i, c=signs[i], word_sha=route_sha(paths[i]),
                   H=v[0], C=v[1], R=v[2], level=rank10[i]) for i, v in enumerate(values)]
    joint = optimal_order(info, paths, values, bands, signs, g.B, fee)
    return info, fee, detail, joint


def optimal_order(info, paths, values, bands, signs, B, fee):
    # After identifying repeated paths the eight-term relation is the only one.
    assert info["rank10"] == info["distinct"]-1 == len(bands)-1
    assert paths[8] != paths[9]
    fixed = set(paths[8:])
    sigma = [0 if p in fixed else (c > 0)-(c < 0) for p, c in zip(paths, signs)]
    m = sum(s*c for s, c in zip(sigma, signs))
    assert 8 <= m <= 10
    plus, minus = 1, 1
    for val, c in zip(values, signs):
        if c > 0:
            plus *= val[0]**c
        elif c < 0:
            minus *= val[0]**(-c)
    kinds = [(-F(fee, B*m),)*2, tuple((t-F(fee, B))/m for t in log_interval(plus, minus))]
    valid = [1, 1]
    for low, high in zip(bands, bands[1:]):
        i, j = high[0], low[0]
        assert len({sigma[k] for k in high}) == len({sigma[k] for k in low}) == 1
        gap = tuple(t-values[i][3]+values[j][3] for t in log_interval(values[i][0], values[j][0]))
        assert gap[0] > 0
        for k, contrast in enumerate(kinds):
            change = [(sigma[i]-sigma[j])*t for t in contrast]
            if gap[0] <= max(change):
                assert gap[1] < min(change)
                valid[k] = 0
    anchor = max(next(i for i, band in enumerate(bands) if old in band) for old in (8, 9))
    h, lo, hi = (values[bands[i][0]] for i in (anchor, 0, -1))
    # Both distances, irrespective of whether one of the synthetic paths is better.
    gaps = [tuple(t-a[3]+b[3] for t in log_interval(a[0], b[0])) for a, b in ((h, lo), (hi, h))]
    for q in gaps:
        assert q[0] > F(1, 100) or q[1] <= F(1, 100)
    return dict(distinct=info["distinct"], rank=info["rank10"], unanchored_mass=m,
                order_exists=info["ordinal8"], best_fee_order=valid[0], best_log_order=valid[1],
                abs_near=int(max(q[1] for q in gaps) <= F(1, 100)))


def main():
    with (HERE / "certificates.tsv").open(encoding="utf-8") as f:
        certs = list(csv.DictReader(f, delimiter="\t"))
    records = defaultdict(list)
    for rec in certs:
        if rec["legal"] == "1":
            records[rec["case"]].append(rec)
    out, details, joint = [], [], []
    for dataset in ("probes", "dev"):
        for name, g, routes in get_cases(dataset):
            for rec in records[name]:
                k, arm = rec["k"], rec["arm"]
                i, j = (str(int(k)-1), k) if arm == "rec" else (k+":1", k+":"+arm)
                paths, signs = reconstruct(g, (routes[i][0], routes[j][0]), rec)
                fields, fee, rows, simultaneous = analyze(g, paths, signs)
                assert fee == int(rec["contrast"])
                flags = {s: rec[s] for s in ("case", "k", "arm", "mode", "host",
                                              "tight", "near", "fee_gt", "log_gt")}
                out.append(dict(**flags, **fields))
                joint.append(dict(**flags, **simultaneous))
                if rec["fee_gt"] == "1" or rec["log_gt"] == "1":
                    details.extend(dict(**flags, **r) for r in rows)
    assert len(out) == sum(t["legal"] == "1" for t in certs)
    summary = []
    for tag in ("all", "lex", "max", "fee_gt", "near_and_fee_gt", "tight_and_fee_gt"):
        rows = [r for r in out if tag in ("all", r["mode"]) or
                ("fee_gt" in tag and r["fee_gt"] == "1" and
                 (tag == "fee_gt" or r[tag.split("_and_")[0]] == "1"))]
        pairs = {key(r) for r in rows}
        ranks = sorted(Counter(r["rank10"] for r in rows).items())
        ok8 = sum(r["ordinal8"] for r in rows)
        ok10 = sum(r["ordinal10"] == 1 for r in rows)
        summary.append(f"{tag} pairs={len(pairs)} valid_sets={len(rows)} ranks={ranks} ordinal8={ok8} ordinal10={ok10}")
    both = []
    for tag in ("all", "fee_gt", "near_fee_gt", "tight_fee_gt"):
        selected = [r for r in joint if tag == "all" or
                    (r["fee_gt"] == "1" and (tag == "fee_gt" or r[tag.split("_")[0]] == "1"))]
        received = dict(sets=len(selected), pairs=len(set(map(key, selected))),
                        order=sum(r["order_exists"] for r in selected),
                        best_fee_order=sum(r["best_fee_order"] for r in selected),
                        best_log_order=sum(r["best_log_order"] for r in selected),
                        both=sum(r["best_fee_order"]*r["best_log_order"] for r in selected),
                        near_mismatch=sum(r["abs_near"] != int(r["near"]) for r in selected))
        both.append(tag+" "+" ".join(f"{k}={v}" for k,v in received.items()))
    return {"ordinal.tsv": tsv(out), "ordinal.txt": "\n".join(summary)+"\n",
            "local-witness.tsv": tsv(details), "joint.tsv": tsv(joint), "joint.txt": "\n".join(both)+"\n"}


if __name__ == "__main__":
    assert __debug__
    files = main()
    print(files["ordinal.txt"], end="")
    print(files["joint.txt"], end="")
    for name, text in files.items():
        file = HERE / name
        if "--record" in sys.argv or ("--joint-record" in sys.argv and name.startswith("joint.")):
            with file.open("x", encoding="utf-8", newline="\n") as f:
                f.write(text)
        else:
            assert file.read_text(encoding="utf-8") == text
