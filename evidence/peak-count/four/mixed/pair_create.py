"""Optional integer-witness constructor, only for the four-row mixed orientation."""
import os
for key in ("OMP_NUM_THREADS", "MKL_NUM_THREADS", "OPENBLAS_NUM_THREADS"):
    os.environ[key] = "1"
from fractions import Fraction
import gzip
from itertools import product, combinations, combinations_with_replacement
import json
from math import lcm
from pathlib import Path
import sys
import warnings
import numpy as np
from scipy.optimize import linprog, OptimizeWarning
sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "ordinary"))
from transfer_create import shipment


orders = [(0, 1, 2, 3), (0, 2, 1, 3), (0, 3, 1, 2)]
basis = np.eye(21, dtype=np.int64)
strict = basis[-1]


def atom(i):
    return (basis[12+i], basis[i]-basis[12+i]-basis[16+i], basis[16+i])


base = [basis[i]-basis[i+1] for i in range(3)] + [basis[3]+strict, basis[2]+basis[3]-basis[0]]
for j in range(4):
    x, y, z = atom(j)
    base.extend((x-y, y-z, z+strict))


def tests(order, info, offset=4):
    cnt, k, H = info
    a, b, c, d = [basis[j] for j in order]
    r = (basis[offset], basis[offset+1], a+b-basis[offset]-basis[offset+1])
    t = (basis[offset+2], basis[offset+3], c+d-basis[offset+2]-basis[offset+3])
    conditions = [r[0]-r[1], r[1]-r[2], r[2]+strict, t[0]-t[1], t[1]-t[2], t[2]+strict]
    for target, vec, n in zip((a, b, c, d), (t, t, r, r), cnt):
        if n < 3:
            conditions.append(vec[2-n]-target+strict)
    for l, row, vec in [(0, r, t), (2, t, r)]:
        x = atom(order[l])
        y = atom(order[l+1])
        for z in (x, y):
            for i, j in product(range(3), repeat=2):
                if (i+1)*(3-j) > k:
                    conditions.append(vec[j]-z[i]+strict)
        for i, j in product(range(3), repeat=2):
            if i+j < 3:
                conditions.append(x[i]+y[j]-row[i+j])
            if i+j >= 2:
                conditions.append(row[i+j-2]-x[i]-y[j])
        if H is None:
            continue
        h, target = H[l//2], basis[order[l]]
        if h < 1:
            conditions.append(sum(vec)-2*target+strict)
        if h < 2:
            conditions.append(sum(vec)-target+strict)
        if h < 3 and k == 0:
            conditions.append(vec[2]+vec[2-h]-target+strict)
        for index in order[l:l+2]:
            z = atom(index)
            for i, j in product(range(3), repeat=2):
                if (3-i)*(3-j) >= 3*h + 3:
                    conditions.append(z[i]+vec[j]-basis[index]+strict)
    return conditions


def proof(forms):
    rows = np.asarray(forms)
    with warnings.catch_warnings():
        warnings.simplefilter("ignore", OptimizeWarning)
        sol = linprog(np.ones(len(forms)), A_eq=rows.T, b_eq=strict, method="highs-ds",
                      options={"threads": 1})
    if not sol.success:
        assert sol.status == 2
        return None
    rational = [Fraction(float(y)).limit_denominator(10000) for y in sol.x]
    scale = lcm(*(q.denominator for q in rational))
    u = np.array([int(q*scale) for q in rational], dtype=np.int64)
    assert min(u) >= 0 and np.array_equal(u @ rows, scale*strict)
    return [[i, int(v)] for i, v in enumerate(u) if v]


def cost(profile):
    count, k, h = profile
    return 6*sum(count)+18*k+3*sum(h)


def certificates():
    two = list(combinations_with_replacement(range(4), 2))
    parts = [[] for _ in orders]
    records = []
    for i, order in enumerate(orders):
        for k, (q, p), (t, s) in product(range(4), two, two):
            count = p, q, s, t
            if 6*sum(count)+18*k > 60:
                continue
            witness = proof(base + tests(order, (count, k, None)))
            records.append(witness)
            if witness:
                continue
            for h in product(range(1, 4), range(4)):
                info = count, k, h
                if cost(info) > 63:
                    continue
                witness = proof(base + tests(order, info))
                records.append(witness)
                if witness is None:
                    assert cost(info) >= 45
                    parts[i].append(info)
        print("pairing", i, "min", min(map(cost, parts[i])), "kept", len(parts[i]), flush=True)
    for i, j in combinations(range(3), 2):
        for left, right in product(parts[i], parts[j]):
            if cost(left)+cost(right) >= 108:
                continue
            witness = proof(base+tests(orders[i], left)+tests(orders[j], right, 8))
            assert witness is not None, (i, j, left, right)
            records.append(witness)
    print("records", len(records), "proofs", sum(p is not None for p in records), flush=True)
    return records


def transports():
    all_cells = ["".join(x) for x in product("0123", repeat=4)]
    rank = {"0": 0, "1": 1, "2": 1, "3": 2}
    reserved = []
    for v in all_cells:
        if v.count("3") == 1 and v.index("3") >= 2 and sum(rank[x] for x in v[:2]) == sum(rank[x] for x in v[2:]):
            reserved.append((v, v[2:]+v[:2], 3**sum(x in "01" for x in v)))
    assert sum(t[2] for t in reserved) == 96
    pair = [("0000", "1111"), ("0110", "1001"), ("0101", "1010")]
    results = []
    for a, b in combinations(pair, 2):
        for x, y in product((a, a[::-1]), (b, b[::-1])):
            results.append(shipment("++--", 4, reserved+[(*x, 81), (*y, 81)]))
    return results


if __name__ == "__main__":
    path = Path(__file__).with_name("pair.json.gz")
    if path.exists():
        raise SystemExit("certificate already present")
    payload = json.dumps([transports(), certificates()], separators=(",", ":")).encode("ascii")
    path.write_bytes(gzip.compress(payload, compresslevel=9, mtime=0))
