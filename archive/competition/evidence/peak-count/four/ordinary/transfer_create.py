"""Create fixed integer transports for +++0 and +-00; not needed for verification."""
import os
for key in ("OMP_NUM_THREADS", "OPENBLAS_NUM_THREADS", "MKL_NUM_THREADS"):
    os.environ[key] = "1"
import gzip
from itertools import permutations
import json
from pathlib import Path
import sys
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import maximum_flow
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from ranks import cover


def three(main):
    # main=-1 has all basic charges, otherwise also an exceptional HE-only comparison.
    for i, j, k in permutations(range(3)):
        def word(s):
            return "".join(s[[i, j, k, 3].index(t)] for t in range(4))
        if j < k:
            yield word("2110"), word("3001"), 18
            yield word("1110"), word("3001"), 18 if main < 0 else 6
            if i == main:
                yield word("0111"), word("1002"), 54
        yield word("2011"), word("3100"), 9 if main < 0 else 6


def two():
    for x, y, value in (("1010", "0121", 72), ("1321", "0212", 24), ("2001", "3110", 24)):
        yield x, y, value
        yield x[:2]+x[:1:-1], y[:2]+y[:1:-1], value


def shipment(signs, peak, marks):
    size, level, arcs = cover(signs)
    words = sorted(size)
    names = {w: i+1 for i, w in enumerate(words)}
    n = len(words)+2
    out = []
    for start in (peak-1, peak+1):
        table = np.zeros((n, n), dtype=np.int32)
        for w in words:
            if level[w] == start:
                table[0, names[w]] = size[w]
            if level[w] == peak:
                table[names[w], n-1] = size[w]
        for x, y, t in marks:
            table[names[y if start < peak else x], n-1] -= t
        assert np.all(table >= 0)
        for u, v in arcs:
            if start > peak:
                u, v = v, u
            if level[u] == start and level[v] == peak:
                table[names[u], names[v]] = 5000
        flow = maximum_flow(csr_matrix(table), 0, n-1)
        assert flow.flow_value == table[0].sum()
        mat = flow.flow.tocoo()
        out.append([[words[i-1], words[j-1], int(a)] for i, j, a in zip(mat.row, mat.col, mat.data)
                    if 0 < i < n-1 and 0 < j < n-1 and a > 0])
    return out


if __name__ == "__main__":
    path = Path(__file__).with_name("transfers.json.gz")
    if path.exists():
        raise SystemExit("certificate already exists")
    data = [shipment("+++0", 3, list(three(i))) for i in range(-1, 3)]
    data.append(shipment("+-00", 4, list(two())))
    path.write_bytes(gzip.compress(json.dumps(data, separators=(",", ":")).encode("ascii"), mtime=0))
