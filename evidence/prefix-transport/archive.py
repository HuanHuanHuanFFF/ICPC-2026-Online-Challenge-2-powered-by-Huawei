"""Read all H6 paired fixtures in memory. Never write to an archived path."""

from fractions import Fraction
import gzip
import hashlib
from itertools import combinations
import json
import math
from pathlib import Path
import re
from zipfile import ZipFile

from check import collapse, blocks

HERE = Path(__file__).resolve().parent
PACK = HERE.parent / "controlled-reconnection/landing-mechanisms/REPLAY-PACK.zip"
NUMBER = re.compile(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?")


def digest(buf):
    return hashlib.sha256(buf).hexdigest()


def number(tok, limit):
    assert NUMBER.fullmatch(tok)
    a, _, b = tok.partition(b".")
    val = int(a)*1000 + int(b.ljust(3, b"0"))
    assert 0 <= val <= limit*1000
    return val


def read(raw):
    tokens = raw.split()
    cur = iter(tokens)

    def pick(lo, hi):
        t = next(cur)
        assert t.isdigit() and lo <= int(t) <= hi
        return int(t)

    n, L0, B = pick(1, 500), pick(1, 200000), pick(1, 10**15)
    agents = [(number(next(cur), 100), pick(0, 50000), pick(1, 10000), pick(1, 10000))
              for _ in range(n)]
    change, matrices = [], []
    for k, limit in enumerate((100, 1)):
        mat = [number(next(cur), limit) for _ in range(n*n)]
        change.append(sum(bool(t) for t in mat[::n+1]))
        for i in range(n):
            pos = (n+1)*i
            mat[pos] = 0
            tokens[3+4*n+k*n*n+pos] = b"0"
        matrices.append(mat)
    m = pick(0, 5000)
    arrows = [(pick(1, n)-1, pick(1, n)-1) for _ in range(m)]
    assert len(set(arrows)) == m and all(i != j for i, j in arrows)
    windows = [(pick(1, n), pick(1, n)) for _ in range(n)]
    assert all(l <= r for l, r in windows)
    assert next(cur, None) is None
    meta = dict(n=n, L0=L0, B=B, m=m, nonzero_diagonals=change,
                raw_sha256=digest(raw), normalized_sha256=digest(b" ".join(tokens)+b"\n"))
    return meta, agents, matrices, arrows, windows


def judge(instance, raw):
    meta, agents, (S, R), arrows, windows = instance
    n = meta["n"]
    assert all(t.isdigit() and len(t) <= 10 for t in raw.split())
    order = tuple(int(t)-1 for t in raw.split())
    assert sorted(order) == list(range(n))
    ranks = dict(zip(order, range(1, n+1)))
    cost, t, Q = 0, meta["L0"], 0
    for i in order:
        base, O, p, q = agents[i]
        cost += t*p + q*O
        t += O
        Q += base
    G = sum(S[n*i+j] for i, j in zip(order, order[1:]))
    E = sum(R[n*i+j] for i, j in zip(order, order[1:]))
    errors = []
    if any(ranks[i] >= ranks[j] for i, j in arrows):
        errors.append("arrow")
    if any(not a <= ranks[i] <= b for i, (a, b) in enumerate(windows)):
        errors.append("window")
    if cost > meta["B"]:
        errors.append("budget")
    score = 100*(Q+G)/(Q+100000*(n-1))*math.exp(-cost/meta["B"]-0.000002*E)
    return order, dict(sha256=digest(raw), C=cost, Q1000=Q, G1000=G, E1000=E,
                       points_approx=round(score, 10) if not errors else 0, errors=errors)


def compare(instance, old, new):
    _, agents, *_ = instance
    ranks = {j: t for t, j in enumerate(old)}
    word = tuple(ranks[j] for j in new)
    p = [agents[j][2] for j in old]
    O = [agents[j][1] for j in old]
    bins, perm = blocks(word)
    n = len(word)
    # Independent reference: unweighted prefix sets, weighted inversions and signs.
    A, prefix = 0, set()
    for i, t in enumerate(word):
        prefix.add(t)
        A += sum(x > i for x in prefix)
    b = len(set(zip(old, old[1:])) - set(zip(new, new[1:])))
    assert b+1 == len(bins)
    k, a, delta, native, grouped, floor2 = collapse(word, p, O)
    edges = [(i, j) for i, j in combinations(word, 2) if i > j]
    gap = [O[i]*p[j] - O[j]*p[i] for i, j in edges]
    assert sum(gap) == delta and sum(p[i]*p[j] for i, j in edges) == k
    assert 2*A >= len(edges) >= A
    # Bound on the active blocks. Match the positive and negative loads using
    # only the grounded p-prefix displacement, independently of any p expansion.
    def first(word):
        at = {}
        t = 0
        for i in word:
            at[i] = t
            t += p[i]
        return at

    x, y = first(range(n)), first(word)
    d = [x[i]-y[i] for i in range(n)]
    assert sum(p[i]*max(0, d[i]) for i in range(n)) == a
    assert sum(O[i]*d[i] for i in range(n)) == delta
    rates = [Fraction(sum(O[i] for i in group), sum(p[i] for i in group))
             for group in bins if d[group[0]]]
    active = a*(max(rates)-min(rates))
    assert abs(delta) <= active <= grouped <= native
    return dict(n=n, b=b, K=len(edges), A=A, Kp=k, Ap=a, dC=delta,
                sum_abs_det=sum(map(abs, gap)), block_diagonal_twice=floor2,
                tasks_bound=str(native), blocks_bound=str(grouped), active_blocks_bound=str(active))


def main():
    data, unique, outputs = [], 0, 0
    records = []
    with ZipFile(PACK) as archive:
        for path in sorted(x for x in archive.namelist() if x.endswith("/case.in.gz")):
            base = path.removesuffix("/case.in.gz")
            instance = read(gzip.decompress(archive.read(path)))
            meta = instance[0]
            meta["directory"] = base
            meta["outputs"] = {}
            distinct = {}
            for name in sorted(x for x in archive.namelist()
                               if x.endswith(".out") and x.rsplit("/", 1)[0] == base):
                output = name.split("/")[-1]
                order, audit = judge(instance, archive.read(name))
                if order in distinct:
                    audit["duplicate_of"] = distinct[order]
                else:
                    distinct[order] = output
                meta["outputs"][output] = audit
            assert any(not r["errors"] for r in meta["outputs"].values())
            outputs += len(meta["outputs"])
            unique += len(distinct)
            data.append(meta)
            for old, new in combinations(distinct, 2):
                row = compare(instance, old, new)
                row.update(case=base.rsplit("/", 1)[-1], old=distinct[old], new=distinct[new])
                ca, cb = (meta["outputs"][distinct[o]] for o in (old, new))
                assert row["dC"] == cb["C"]-ca["C"]
                row["both_legal"] = not (ca["errors"] or cb["errors"])
                records.append(row)
    legal = [r for r in records if r["both_legal"]]
    summary = dict(cases=len(data), outputs=outputs, distinct=unique, pairs=len(records),
                   legal_outputs=sum(not r["errors"] for d in data for r in d["outputs"].values()),
                   legal_pairs=len(legal),
                   strict_collapse=sum(Fraction(r["blocks_bound"]) < Fraction(r["tasks_bound"])
                                       for r in legal),
                   strict_active=sum(Fraction(r["active_blocks_bound"]) < Fraction(r["blocks_bound"])
                                     for r in legal),
                   tenfold_loose=sum(0 < abs(r["dC"])*10 < Fraction(r["blocks_bound"]) for r in legal),
                   cancellations=sum(abs(r["dC"]) < r["sum_abs_det"] for r in legal))
    result = dict(archive_sha256=digest(PACK.read_bytes()), summary=summary, inputs=data, pairs=records)
    (HERE / "archive.json").write_bytes((json.dumps(result, indent=2, sort_keys=True)+"\n").encode())
    print(summary)
    for d in data:
        print(d["directory"], [(name, r["errors"]) for name, r in d["outputs"].items() if r["errors"]])


if __name__ == "__main__":
    assert __debug__
    main()
