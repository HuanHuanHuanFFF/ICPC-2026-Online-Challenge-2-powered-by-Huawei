"""Optional discovery of integer contradictions for the fixed 4 x 3 comparison tables."""
import os
for key in ("OMP_NUM_THREADS", "MKL_NUM_THREADS", "OPENBLAS_NUM_THREADS"):
    os.environ[key] = "1"
from itertools import product, combinations_with_replacement, permutations
from fractions import Fraction
import gzip
import json
from math import lcm
from pathlib import Path
import warnings
import numpy as np
from scipy.sparse import csr_matrix
from scipy.sparse.csgraph import maximum_flow
from scipy.optimize import linprog, OptimizeWarning


unit = np.eye(12, dtype=int).reshape(4, 3, 12)
total = unit.sum(axis=1)
letters = list(product((0, 2, 3, 4, 5), repeat=2))[:-1] + [()]


def score(profile):
    return sum(sum(col) if col else 10 for col in profile)


def rules(profile, order=(0, 1, 2, 3), shift=0):
    i, j, k, l = order
    forms = [total[i]-total[j], total[k]-total[l]]
    weak = [True, True]
    for col, marks in enumerate(profile):
        if not marks:
            continue
        a, b = col, (col+shift) % 3
        for left, right, outside, value in (
            (i, j, unit[k, b]+unit[l, b], marks[0]),
            (k, l, unit[i, a]+unit[j, a], marks[1]),
        ):
            z = a if left == i else b
            x, y = unit[left, z], unit[right, z]
            forms.extend([outside-x, outside-y])
            if value == 0:
                forms.append(outside-total[left])
            if value in (2, 3):
                forms.append(outside-total[right])
            if value in (2, 4):
                forms.extend([outside-total[left]+x, outside-total[right]+y])
    return list(zip(forms, weak + [False]*(len(forms)-2)))


base = [(v, False) for v in unit.reshape(12, 12)]


def contradiction(forms):
    forms = base + forms
    rows = np.array([list(v)+[int(not weak)] for v, weak in forms])
    objective = np.ones(len(forms))
    with warnings.catch_warnings():
        warnings.simplefilter("ignore", OptimizeWarning)
        sol = linprog(objective, A_eq=rows.T, b_eq=[0]*12+[1], method="highs-ds",
                      options={"threads": 1})
    if not sol.success:
        assert sol.status == 2
        return None
    multipliers = [Fraction(float(y)).limit_denominator(10000) for y in sol.x]
    scale = lcm(*(t.denominator for t in multipliers))
    numbers = [int(t*scale) for t in multipliers]
    assert min(numbers) >= 0
    assert list(np.array(numbers) @ rows) == [0]*12+[scale]
    return [[i, y] for i, y in enumerate(numbers) if y]


def reorders():
    for x, y in [((0, 2), (1, 3)), ((0, 3), (1, 2))]:
        for a in (x, x[::-1]):
            for b in (y, y[::-1]):
                yield a+b


def all_proofs():
    possible = []
    proofs = []
    for p in combinations_with_replacement(letters, 3):
        if score(p) > 16:
            continue
        trial = contradiction(rules(p))
        if trial is None:
            assert score(p) >= 14
            possible.append(p)
        proofs.append(trial)
    print("profiles", len(proofs), "not eliminated", len(possible), flush=True)
    for p in possible:
        if score(p) >= 16:
            continue
        for q in possible:
            if score(p) == 15 and (score(q) > 15 or (p == q and len(set(p)) == 1)):
                continue
            for y in sorted(set(permutations(q))):
                for shift in (1, 2):
                    proof = contradiction(rules(p)+rules(y, shift=shift))
                    assert proof, (p, q, shift)
                    proofs.append(proof)
    print("with pair shifts", len(proofs), flush=True)
    for p in possible:
        if score(p) != 15 or len(set(p)) != 1:
            continue
        for q in possible:
            for order in reorders():
                proof = contradiction(rules(p)+rules(q, order=order))
                assert proof, (p, q, order)
                proofs.append(proof)
    print("total tables", len(proofs), flush=True)
    return proofs


def capacities():
    states = list(product(range(4), repeat=4))
    words = ["".join(map(str, row)) for row in states]
    rank = [sum((0, 1, 1, 2)[t] if j < 2 else (2, 1, 1, 0)[t] for j, t in enumerate(row))
            for row in states]
    size = [3**sum(t <= 1 for t in row) for row in states]
    answers = []
    for event in (False, True):
        cut = ({"0110": 81, "1001": 81, "2130": 9, "3011": 9} if event else
               {w: size[i] for i, w in enumerate(words) if rank[i] == 4 and w.count("3") == 1})
        for a in (3, 5):
            matrix = np.zeros((258, 258), dtype=np.int32)
            for i, row in enumerate(states):
                if rank[i] == 4:
                    matrix[i+1, -1] = size[i]-cut.get(words[i], 0)
                if rank[i] != a:
                    continue
                matrix[0, i+1] = size[i]
                for j, x in enumerate(row):
                    for u, v in ((0, 1), (0, 2), (1, 3)):
                        if x not in (u, v):
                            continue
                        idx = states.index(row[:j]+(u+v-x,)+row[j+1:])
                        if rank[idx] == 4:
                            matrix[i+1, idx+1] = 4096
            shipment = maximum_flow(csr_matrix(matrix), 0, 257)
            assert shipment.flow_value == 928
            rows = shipment.flow.tocoo()
            answers.append([[int(i-1), int(j-1), int(x)]
                            for i, j, x in zip(rows.row, rows.col, rows.data)
                            if 0 < i < 257 and 0 < j < 257 and x > 0])
    return answers


if __name__ == "__main__":
    path = Path(__file__).with_name("transport.json.gz")
    if path.exists():
        raise SystemExit("certificate already present")
    payload = json.dumps([capacities(), all_proofs()], separators=(",", ":")).encode("ascii")
    path.write_bytes(gzip.compress(payload, compresslevel=9, mtime=0))
