"""Finite falsification tests for the joint prefix-area and inversion envelope."""

from collections import defaultdict
from itertools import permutations, combinations, product
from math import isqrt
from random import Random
from pathlib import Path
import json

from envelope import fixed_pair, invoice, metrics, prediction, P, L

ROOT = Path(__file__).resolve().parent


def threshold(n, A):
    return (n-isqrt(n*n-4*A)+1)//2


def sharp(n, A, K, omit=False):
    k = threshold(n, A)
    t = K-A
    assert 0 <= t <= A-k
    # Encode the max by its value, last and first class sizes, and Y indegree sum.
    if not A:
        return 0, 0, 0, 0
    p = min(k-1, (n-k)//2)
    T, a = max((A-k*k, k), (p*(n-k-p), p))
    y = min(t, T)
    best = (P*A + (P-1)*y, k, a, y)
    for c in range(1, k):
        # Both candidate terms are nondecreasing in a up to (n-c)/2.
        for a in range(min(c, (n-c)//2), c+1):
            y = min(a*(n-c-a), t-(0 if omit else (k-c)*(c-a)))
            best = max(best, (P*c*(n-c) + (P-1)*y, c, a, y))
    return best


def scatter(total, caps):
    assert 0 <= total <= sum(caps)
    out = []
    for top in caps:
        x = min(total, top)
        out.append(x)
        total -= x
    return out


def permute(seq, extra, caps=None):
    # c_i inversions with later labels. Place label i in unused seat c_i+1.
    n = len(seq)
    if caps is None:
        caps = list(range(n-1, -1, -1))
    at = list(range(n))
    out = [-1]*n
    for i, c in enumerate(scatter(extra, caps)):
        out[at.pop(c)] = seq[i]
    return out


def interleave(X, Y, counts):
    assert len(Y) == len(counts)
    result, last = [], 0
    for y, end in zip(Y, counts):
        assert last <= end <= len(X)
        result.extend(X[last:end])
        result.append(y)
        last = end
    return result + X[last:]


def shifted(Y, d, D, K):
    b = len(Y)
    h = b-d
    m = threshold(h, D)
    deficit = m*(h-m)-D
    # d large labels first; on the rest use m nested swaps with the innermost
    # endpoint pulled left by deficit. Then vary the order in the two label sets.
    order = list(range(h))
    for i in range(m):
        j = h-1-i - (deficit if i+1 == m else 0)
        order[i], order[j] = order[j], order[i]
    order = list(range(b-1, h-1, -1)) + order
    hi = d*b-d*(d+1)//2+2*D-m
    lo = D+d*m
    assert lo <= K <= hi
    # Sorting adjacent values costs one inversion and leaves excess unchanged.
    pos = [0]*b
    for i, value in enumerate(order):
        pos[value] = i
    while hi > K:
        changed = False
        for r in range(b-1):
            if r+1 != m and pos[r] > pos[r+1]:
                pos[r], pos[r+1] = pos[r+1], pos[r]
                hi -= 1
                changed = True
                if hi == K:
                    break
        assert changed
    return [Y[i] for i in sorted(range(b), key=pos.__getitem__)]


def construct(n, A, K):
    value, c, a, y = sharp(n, A, K)
    k, t = threshold(n, A), K-A
    if not A:
        return list(range(n)), list(range(n)), [0]*n, "identity"
    b = n-c-a
    X, Y, Z = list(range(a)), list(range(a, a+b)), list(range(a+b, n))
    col = [0]*a + [1]*b + [2]*c
    d, m = c-a, k-c
    cx, cz = a*(a-1)//2, c*(c-1)//2
    if c == k:
        r = c*(n-c)-A
        v = [c-1]*r + [c]*(b-r)
        caps = [min(a, vi) for vi in v]
        u = list(reversed(scatter(y, list(reversed(caps)))))
        old = interleave(Z, Y, v) + X
        dx, dz, dy = scatter(t-y, [cx, cz, sum(min(vi-a, b-j-1) for j, vi in enumerate(v))
                                            if d else 0])
        if dy:
            assert all(vi >= a for vi in v) and all(ui == a for ui in u)
            Y = permute(Y, dy, [min(vi-a, b-j-1) for j, vi in enumerate(v)])
        new = interleave(permute(X, dx), Y, u) + permute(Z, dz)
        return old, new, col, "principal-equal" if a == c else "principal-unequal"
    D = A-c*(n-c)
    assert y >= a*m
    if y == a*b:
        dx, dz, dy = scatter(t-y-m*d, [cx, cz, d*b-d*(d+1)//2+2*D-m-(D+m*d)])
        new = permute(X, dx) + shifted(Y, d, D, D+m*d+dy) + permute(Z, dz)
        return Z+Y+X, new, col, "secondary-full"
    y_old = [a-u for u in scatter(y-a*m, [a]*(b-m))]
    old = Z + Y[:m] + interleave(X, Y[m:], y_old)
    new = X + shifted(Y, d, D, D+m*d) + Z
    return old, new, col, "secondary-partial"


def examine(n, A, K):
    old, new, col, kind = construct(n, A, K)
    value, c, a, y = sharp(n, A, K)
    oldcost, newcost = invoice(old, col), invoice(new, col)
    assert metrics(old, new)[0] == A, (n, A, K, kind, a, c, y)
    position = dict(zip(old, range(n)))
    assert sum(position[i] > position[j] for i, j in combinations(new, 2)) == K
    assert newcost-oldcost == L*value
    return kind, dict(n=n, A=A, K=K, best=value, a=a, c=c, y=y,
                      old=[i+1 for i in old], new=[i+1 for i in new],
                      colors="".join("XYZ"[i] for i in col), costs=[oldcost, newcost])


def prices(n):
    return [(p, [sum(p[i+1:]) for i in range(n)]) for p in product((1, P), repeat=n)]


def complete(n):
    table = defaultdict(int)
    profiles = defaultdict(set)
    rows = prices(n) if n <= 7 else None
    for new in permutations(range(n)):
        K = sum(a > b for a, b in combinations(new, 2))
        for d in range(n+1):
            D = sum(max(j-i-d, 0) for j, i in enumerate(new))
            profiles[d, D].add(K)
        if rows:
            A = metrics(range(n), new)[0]
            table[A, K] = max(table[A, K], fixed_pair(new, rows))
    for (d, D), seen in profiles.items():
        m = threshold(n-d, D)
        assert seen == set(range(D+m*d, d*n-d*(d+1)//2+2*D-m+1))
    if rows:
        for (A, K), value in table.items():
            assert sharp(n, A, K)[0] == value
    return dict(n=n, shifted_profiles=len(profiles),
                maxima=[[A, K, v] for (A, K), v in sorted(table.items())])


def first_failure():
    for n in range(2, 11):
        for A in range(1, n*n//4+1):
            for K in range(A, 2*A-threshold(n, A)+1):
                over = sharp(n, A, K, omit=True)[0]
                if over == sharp(n, A, K)[0]:
                    continue
                assert (n, A, K) == (10, 25, 34)
                # A=max n^2/4 and n even force the first and second halves to
                # change sides completely. Check all such pairs and all p corners.
                rows = prices(n)
                starts, ends = list(permutations(range(5, 10))), list(permutations(range(5)))
                count = value = 0
                for left, right in product(starts, ends):
                    word = left + right
                    if sum(i > j for i, j in combinations(word, 2)) != K:
                        continue
                    count += 1
                    value = max(value, fixed_pair(word, rows))
                kind, out = examine(n, A, K)
                assert value == out["best"] < over
                return dict(**out, kind=kind, uncorrected=over, pairs=count,
                            corners=count*len(rows))


def main():
    full = [complete(n) for n in range(1, 9)]
    failure = first_failure()
    rng = Random(20261220)
    stats = defaultdict(int)
    sample = {}
    for n in range(1, 23):
        for A in range(n*n//4+1):
            mx = 0
            for K in range(A, 2*A-threshold(n, A)+1):
                kind, row = examine(n, A, K)
                mx = max(mx, row["best"])
                stats[kind] += 1
                sample.setdefault(kind, row)
            assert mx == prediction(n, A)[0]
    for _ in range(90):
        n = rng.randint(23, 500)
        A = rng.randint(1, n*n//4)
        k = threshold(n, A)
        for K in {A, rng.randint(A, 2*A-k), 2*A-k}:
            kind, row = examine(n, A, K)
            stats[kind] += 1
    out = dict(small=full, correction=failure, witnesses=stats, examples=sample)
    (ROOT / "joint.json").write_bytes((json.dumps(out, indent=2, sort_keys=True)+"\n").encode())
    print("witness counts", dict(stats), "first correction", failure)


if __name__ == "__main__":
    assert __debug__
    main()
