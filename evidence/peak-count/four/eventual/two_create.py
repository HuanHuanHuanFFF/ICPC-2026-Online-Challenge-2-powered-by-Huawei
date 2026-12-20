"""Optional generation of the finite integer transports for exactly two special blocks."""
import os
for key in ("OMP_NUM_THREADS", "MKL_NUM_THREADS", "OPENBLAS_NUM_THREADS"):
    os.environ[key] = "1"
import gzip
from itertools import product
import json
from math import comb, gcd
from pathlib import Path
import sys
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import maximum_flow
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from ranks import cover


def polynomial(factors):
    out = [1]
    for constant, slope in factors:
        out = [constant*x+slope*y for x, y in zip(out+[0], [0]+out)]
    return out + [0]*(7-len(out))


def local_counts(r, j, center):
    return [comb(2*r, r+a) for a in range(j+1)]


def general_counts(shift, j, mixed):
    data = []
    for distance in range(j+1):
        factors = [(shift-t, 1) for t in range(distance)] + [(shift+t, 1) for t in range(distance+1, j+1)]
        if mixed:
            factors = [(42, 0), (3*shift+2, 3)] + factors
        data.append(polynomial(factors))
    return data


def same_sign():
    for n in range(3):
        yield local_counts(n, 3, 1), (0, 0)
    mat = general_counts(3, 3, False)
    for i in range(4):
        yield [row[i] for row in mat], (0, 0)


def mixed_sign():
    for r in range(4):
        counts = local_counts(r, 5, 4)
        B, D = counts[:2]
        scale = 14*(48*B+24*D)
        x = 15*8*comb(2*r+6, r+3)//(r+4)
        yield [a*scale for a in counts], (B*x, D*x)
    counts = general_counts(4, 5, True)
    marker = [(120, 0), (9, 2), (11, 2), (13, 2), (9, 1)]
    horizontal = [polynomial(marker+[(t, 1)]) for t in (5, 4)]
    for i in range(7):
        yield [row[i] for row in counts], [row[i] for row in horizontal]


def reservations(mask, amounts):
    for index, (s, t, exchange) in enumerate(((1, 0, False), (1, 0, True), (0, 0, False), (1, 1, False))):
        def word(first, u, v):
            return first+(f"{v}{u}" if exchange else f"{u}{v}")
        p, q = 1-t, 1-s
        scale = amounts[int(index >= 2)]*(24 if index < 2 else 12)
        if mask >> index & 1:
            yield word("10", s, t), word("01", s+1, t+1), 3*scale
        else:
            yield word("13", s+1, p), word("02", s, p+1), scale
            yield word("20", q, t+1), word("31", q+1, t), scale


def shipment(profile, center, step, masses, markers):
    w, level, arcs = profile
    keys = sorted(w)
    ids = {v: i for i, v in enumerate(keys)}
    n = len(keys)
    left = [w[x]*masses[abs(center+step-level[x])] for x in keys]
    right = [w[x]*masses[abs(center-level[x])] for x in keys]
    for lower, upper, cost in markers:
        assert level[lower] == level[upper]
        right[ids[lower if step > 0 else upper]] -= cost
    assert min(left+right) >= 0
    unit = max(1, gcd(*(left+right)))
    limit = sum(left)//unit
    assert limit < 2**31
    mat = np.zeros((2*n+2, 2*n+2), dtype=np.int32)
    for j, (a, b) in enumerate(zip(left, right)):
        mat[2*n, j] = a//unit
        mat[j, n+j] = limit
        mat[n+j, 2*n+1] = b//unit
    for x, y in arcs:
        if step > 0:
            x, y = y, x
        mat[ids[x], n+ids[y]] = limit
    result = maximum_flow(csr_matrix(mat), 2*n, 2*n+1)
    assert result.flow_value == limit
    data = result.flow[:n, n:2*n].tocoo()
    return [[int(i), int(j), int(num)*unit] for i, j, num in zip(data.row, data.col, data.data) if num]


if __name__ == "__main__":
    path = Path(__file__).with_name("two.json.gz")
    if path.exists():
        raise SystemExit("certificate already present")
    same, mixed = cover("++"), cover("+-00")
    rows = [shipment(same, 1, 1, p, []) for p, _ in same_sign()]
    for masses, amounts in mixed_sign():
        for mask, step in product(range(16), (-1, 1)):
            rows.append(shipment(mixed, 4, step, masses, reservations(mask, amounts)))
    print("tables", len(rows), "entries", sum(map(len, rows)))
    path.write_bytes(gzip.compress(json.dumps(rows, separators=(",", ":")).encode("ascii"),
                                   compresslevel=9, mtime=0))
