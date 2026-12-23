"""Small complete domains for two given words. Python 3.10+, standard library."""

from fractions import Fraction
from itertools import combinations, permutations, product
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
P = 10_000
L = 50_000


def starts(order, w):
    x = [0] * len(order)
    t = 0
    for i in order:
        x[i] = t
        t += w[i]
    return x


def relative(order):
    """Second word in first-word ranks."""
    out = [0] * len(order)
    incoming = out.copy()
    arcs = [(i, j) for i, j in combinations(order, 2) if i > j]
    for i, j in arcs:
        out[i] += 1
        incoming[j] += 1
    return arcs, out, incoming


def blocks(order):
    n = len(order)
    links = {i for i, j in zip(order, order[1:]) if j == i + 1}
    bins, index = [[]], []
    for i in range(n):
        if i and i - 1 not in links:
            bins.append([])
        bins[-1].append(i)
        index.append(len(bins) - 1)
    return bins, tuple(dict.fromkeys(index[i] for i in order))


def h2(z, a, b):
    """Twice the area of z + u > v inside [0,a] x [0,b]."""
    return (max(z + a, 0)**2 - max(z, 0)**2
            - max(z + a - b, 0)**2 + max(z - b, 0)**2)


def transport(order, w, *, expand=False):
    n = len(order)
    x, y = starts(range(n), w), starts(order, w)
    arcs, _, _ = relative(order)
    d = [a - b for a, b in zip(x, y)]
    out, incoming = [0] * n, [0] * n
    for i, j in arcs:
        out[i] += w[j]
        incoming[j] += w[i]
    assert d == [a - b for a, b in zip(out, incoming)]
    assert sum(a * b for a, b in zip(w, d)) == 0
    A = sum(a * max(b, 0) for a, b in zip(w, d))
    K = sum(w[i] * w[j] for i, j in arcs)
    assert K - A == sum(a * min(b, c) for a, b, c in zip(w, out, incoming))
    assert (K == A) == all(not (b and c) for b, c in zip(out, incoming))
    diagonal2 = sum(a*a - max(a - abs(b), 0)**2 for a, b in zip(w, d))
    extra2 = 0
    disjoint = True
    for i, j in combinations(order, 2):
        if i < j:
            extra2 += h2(x[i] - y[j], w[i], w[j]) + h2(y[i] - x[j], w[i], w[j])
            disjoint &= max(x[i], y[i]) + w[i] <= min(x[j], y[j])
    assert 2 * (2 * A - K) == diagonal2 + extra2
    assert disjoint == (not extra2)
    if expand:
        # Expand integer mass into distinct unit labels and change prefix sets by hand.
        old = [(i, j) for i in range(n) for j in range(w[i])]
        new = [(i, j) for i in order for j in range(w[i])]
        past, now, prefix = set(), set(), 0
        for a, b in zip(old, new):
            past.add(a)
            now.add(b)
            prefix += len(past - now)
        assert prefix == A
        assert sum(a > b for a, b in combinations(new, 2)) == K
    return K, A, d, diagonal2


def collapse(order, w, O, *, expand=False):
    bins, word = blocks(order)
    mass = [sum(w[i] for i in group) for group in bins]
    outputs = [sum(O[i] for i in group) for group in bins]
    K, A, d, h = transport(order, w, expand=expand)
    k, a, e, g = transport(word, mass)
    assert (K, A) == (k, a) and g >= h
    assert all(d[i] == e[j] for j, group in enumerate(bins) for i in group)
    diff = sum(u*v for u, v in zip(O, d))
    assert diff == sum(u*v for u, v in zip(outputs, e))
    def width(values):
        return max(values) - min(values)
    individual = A * width([Fraction(u, v) for u, v in zip(O, w)])
    grouped = A * width([Fraction(u, v) for u, v in zip(outputs, mass)])
    assert abs(diff) <= grouped <= individual
    return K, A, diff, individual, grouped, g


def direct(order, O, p):
    # Literal instance: L0=q=Q=1, no precedence, full windows, all S=R=0.
    n = len(order)
    assert sorted(order) == list(range(n))
    total = 0
    t = 1
    for k, i in enumerate(order, 1):
        assert 1 <= k <= n and 0 <= O[i] <= L and 1 <= p[i] <= P
        total += t * p[i] + O[i]
        t += O[i]
    assert total <= 10**15
    return total


def involution(order):
    if any(order[j] != i for i, j in enumerate(order)):
        return False
    swaps = [(i, j) for i, j in enumerate(order) if i < j]
    return all(not (i < k < j < l) for (i, j), (k, l) in combinations(swaps, 2))


def endpoint(order, corners):
    n = len(order)
    edges, a, b = relative(order)
    K = len(edges)
    A = sum(max(i - j, 0) for i, j in zip(a, b))
    middle = [i for i in range(n) if a[i] and b[i]]
    short = not any(u > v > w > z for u, v, w, z in combinations(order, 4))
    upper = sum(P*u - v for u, v in zip(a, b) if u)
    coarse = (P-1)*K + A
    best3 = 0
    for col in product(range(3), repeat=n):
        if any(col[i] > col[j] for i, j in edges):
            continue
        value = sum((P - (col[j] == 1)) for i, j in edges if col[i] < col[j])
        loss = (P - 1) * sum(col[i] == col[j] for i, j in edges)
        loss += sum(abs(u-v) for u, v, c in zip(a, b, col) if (u>v) == (c==2))
        assert value == coarse - loss
        best3 = max(best3, value)
    # At n<=5 there is no analytic shortcut on either set of corners.
    if corners:
        old = range(n)
        best = max(direct(order, O, p) - direct(old, O, p)
                   for O in product((0, L), repeat=n) for p in product((1, P), repeat=n))
        assert best == L * best3
    else:
        # At n=6 check every p and use the linear coefficient of each O.
        best = 0
        for p in product((1, P), repeat=n):
            x, y = starts(range(n), p), starts(order, p)
            best = max(best, sum(max(u-v, 0) for u, v in zip(x, y)))
        assert best == best3
    assert best3 <= upper <= coarse
    assert (best3 == upper) == short
    assert (best3 == coarse) == (short and all(a[i] >= b[i] for i in middle))
    return K, A, best3, upper, coarse, short


def envelope(n, b):
    parts = b + 1
    m, r = divmod(n, parts)
    maxK = (n*n - r*(m+1)**2 - (parts-r)*m*m)//2
    best = P * (n*n//3) - (n//3)*((n+1)//3) if b>=2 else P*maxK
    return [maxK, best]


def main():
    out = dict(unit=0, weighted=0, full_corners=0, price_corners_n6=0, per_n=[])
    for n in range(1, 8):
        cnt = dict(n=n, pairs=0, no_321=0, diagonal_exact=0, no_4321=0, coarse_exact=0)
        best = [[0, 0] for _ in range(n)]
        seen = {}
        for word in permutations(range(n)):
            groups, _ = blocks(word)
            b = len(groups) - 1
            K, A, d, diagonal = transport(word, [1]*n, expand=True)
            assert (2*(2*A-K) == diagonal) == involution(word)
            assert 2*A - K >= (b+3)//4
            cnt["pairs"] += 1
            cnt["diagonal_exact"] += int(involution(word))
            cnt["no_321"] += int(K == A)
            out["unit"] += 1
            if n <= 5:
                O = [(137*i + 31) % 19 for i in range(n)]
                for w in product((1, 2, 3), repeat=n):
                    kw, aw, cost, *_ = collapse(word, w, O, expand=True)
                    assert (kw == aw) == (K == A)
                    assert direct(word, O, w) - direct(range(n), O, w) == cost
                    out["weighted"] += 1
            if n <= 6:
                k, a, M, U, C, short = endpoint(word, n<=5)
                assert (K, A) == (k, a)
                out["full_corners" if n<6 else "price_corners_n6"] += (4 if n<6 else 2)**n
                cnt["no_4321"] += int(short)
                cnt["coarse_exact"] += int(C == M)
                rec = dict(word=[x+1 for x in word], K=k, A=a, breaks=b, maximum=M, upper=U, coarse=C)
                best[b] = [max(best[b][0], k), max(best[b][1], M)]
                if short and C != M:
                    out.setdefault("first_short_coarse_failure", rec)
                if not short:
                    out.setdefault("first_upper_failure", rec)
                key = (b, k, a)
                old = seen.setdefault(key, rec)
                if old["maximum"] != M:
                    out.setdefault("different_maximum_same_counts", [old, rec])
        if n <= 6:
            assert best == [envelope(n, b) for b in range(n)]
            cnt["max_K_and_maximum_by_breaks"] = best
        else:
            del cnt["no_4321"], cnt["coarse_exact"]
        out["per_n"].append(cnt)
    return out


if __name__ == "__main__":
    assert __debug__
    data = main()
    (HERE / "small.json").write_bytes((json.dumps(data, ensure_ascii=False, indent=2)+"\n").encode())
    print("checked", {k: v for k, v in data.items() if isinstance(v, int)})
