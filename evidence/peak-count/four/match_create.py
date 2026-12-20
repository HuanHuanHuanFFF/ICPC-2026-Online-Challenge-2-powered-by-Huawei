"""Optional constructor for fixed ++++ vertical transports. Read-only replay uses match.py."""
import os
for key in ("OMP_NUM_THREADS", "MKL_NUM_THREADS", "OPENBLAS_NUM_THREADS"):
    os.environ[key] = "1"
from itertools import product, permutations, combinations
import gzip
import json
from pathlib import Path
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import maximum_flow
from ranks import cover


weights, level, arcs = cover("++++")
keys = sorted(weights)


def network(a):
    low = [s for s in keys if level[s] == a]
    hub = [s for s in keys if level[s] == 3]
    nodes = low + hub
    names = {s: i+1 for i, s in enumerate(nodes)}
    matrix = np.zeros((len(nodes)+2,)*2, dtype=np.int32)
    for v in low:
        matrix[0, names[v]] = 2*weights[v]
    for v in hub:
        matrix[names[v], -1] = 2*weights[v]
    for u, v in arcs:
        if a == 4:
            u, v = v, u
        if level[u] == a and level[v] == 3:
            matrix[names[u], names[v]] = 9999
    return matrix, names, nodes, len(low)


def choices():
    for j in range(4):
        targets = [i for i in range(4) if i != j]
        yield [row for m in range(3) for row in combinations(targets, m)]


def create():
    networks = [network(a) for a in (2, 4)]
    seen = set()
    data = []
    for subsets in product(*choices()):
        pairs = tuple((j, i) for j, row in enumerate(subsets) for i in row)
        if pairs in seen:
            continue
        for p in permutations(range(4)):
            seen.add(tuple(sorted((p[j], p[i]) for j, i in pairs)))
        certificate = [pairs]
        for original, names, nodes, n in networks:
            matrix = original.copy()
            for j, i in pairs:
                for base, pivot, marker in (("1", "0", "2"), ("0", "1", "3")):
                    word = [base]*4
                    word[j], word[i] = pivot, marker
                    matrix[names["".join(word)], -1] -= (42 if len(subsets[j]) == 1 else 27)
            flow = maximum_flow(csr_matrix(matrix), 0, len(nodes)+1)
            assert flow.flow_value == matrix[0].sum()
            shipments = flow.flow[1:n+1, n+1:-1].tocoo()
            certificate.append([[keys.index(nodes[i]), keys.index(nodes[n+j]), int(x)]
                                for i, j, x in zip(shipments.row, shipments.col, shipments.data) if x])
        data.append(certificate)
    assert len(seen) == 7**4
    return data


if __name__ == "__main__":
    path = Path(__file__).with_name("match.json.gz")
    if path.exists():
        raise SystemExit("certificate already present")
    payload = json.dumps(create(), separators=(",", ":")).encode("ascii")
    path.write_bytes(gzip.compress(payload, compresslevel=9, mtime=0))
