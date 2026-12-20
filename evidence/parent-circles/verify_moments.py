"""Independent full cyclic orders versus deletion counts and support-chain products."""
from collections import Counter
from fractions import Fraction as F
from itertools import combinations, permutations, product
from math import comb, factorial, prod
import json

from archive import ROOT
from circles import single
from moments import fixed_moments, two_cycles


def shape_partitions(n, lo=2):
    if n == 0:
        yield ()
    for m in range(lo, n+1):
        for tail in shape_partitions(n-m, m):
            yield (m,) + tail


def dist(p):
    seen = set()
    lengths = []
    for x in p:
        k = 0
        while x not in seen:
            k += 1
            seen.add(x)
            x = p[x]
        if k:
            lengths.append(k)
    return tuple(sorted(lengths))


def matchings(shape):
    a, b, group = {}, {}, {}
    base = 0
    for i, m in enumerate(shape):
        for v in range(base, base+m):
            a[v] = b[v] = v
            group[v] = i
        for j in range(m-1):
            pair = b if j%2 == 0 else a
            u, v = base+j, base+j+1
            pair[u], pair[v] = v, u
        base += m
    return a, b, group


def contract(t, c):
    # e=t o c extended by identity off the forced set. Return first returns to free labels.
    free = t.keys() - c.keys()
    r = {}
    touched = set()
    for x in free:
        y = t[x]
        while y in c:
            assert y not in touched
            touched.add(y)
            y = t[c[y]]
        r[x] = y
    return r if len(touched) == len(c) else None


def polynomial(shape):
    n = sum(shape)
    a, b, _ = matchings(shape)
    coefficients = Counter()
    for k in range(n):
        for u in combinations(range(n-1), k):
            for v in permutations(u):
                c = dict(zip(u, v))
                ra, rb = contract(a, c), contract(b, c)
                if ra is None or rb is None:
                    continue
                inv = {y: x for x, y in rb.items()}
                relative = {x: inv[y] for x, y in ra.items()}
                count = factorial(n-k-1) * single(dist(relative))
                assert count.denominator == 1
                coefficients[len(dist(c))] += int(count)
    hist = Counter()
    for i, val in coefficients.items():
        for j in range(i+1):
            hist[j+1] += val*comb(i, j)*(-1)**(i-j)
    return +hist, min(hist.values())


def direct(shape, chain_checks):
    a, b, group = matchings(shape)
    n, k = sum(shape), len(shape)
    hist, fixed, two = Counter(), Counter(), 0
    sigma = {v: b[a[v]] for v in a}
    assert dist(sigma) == shape
    steps = []
    if chain_checks:
        for length in range(1, k+1):
            for assignment in product(range(length), repeat=k):
                if len(set(assignment)) != length:
                    continue
                increments = [tuple(m for m, t in zip(shape, assignment) if t == j)
                              for j in range(length)]
                expected = prod(single(v) for v in increments) * factorial(n-1)
                masks = tuple(sum(1 << i for i, t in enumerate(assignment) if t <= j)
                              for j in range(length))
                steps.append([masks, expected, 0])
    for perm in permutations(range(1, n)):
        p = dict(zip((0,) + perm, perm + (0,)))
        q = {v: p[sigma[v]] for v in a}
        if dist(q) != (n,):
            continue
        m = dist({v: p[b[v]] for v in a})
        hist[len(m)] += 1
        fixed[m.count(1)] += 1
        two += m.count(2)
        if chain_checks:
            paths = [dist({v: (q if mask >> group[v] & 1 else p)[v] for v in a}) == (n,)
                     for mask in range(1 << k)]
            for s in steps:
                s[2] += all(paths[mask] for mask in s[0])
    total = sum(hist.values())
    assert total == factorial(n-1) * single(shape)
    for masks, predicted, seen in steps:
        assert predicted == seen, (shape, masks, predicted, seen)
    assert F(two, total) == two_cycles(shape)
    moments = fixed_moments(shape)
    assert max(fixed) < len(moments)
    for i, expect in enumerate(moments):
        assert sum(comb(j, i)*factorial(i)*cnt for j, cnt in fixed.items()) == total * expect
    return hist, fixed, two, len(steps)


def run():
    stored = json.loads((ROOT/"conditional.json").read_text(encoding="utf-8"))
    frozen = {tuple(d["shape"]): d for d in stored["shapes"] if d["exact"]}
    tests = []
    for n in range(2, 10):
        for shape in shape_partitions(n):
            if (n - len(shape))%2:
                continue
            hist, fixed, two, chains = direct(shape, n <= 8)
            if n <= 8:
                pgf, low = polynomial(shape)
                assert low >= 0 and pgf == hist
            if shape in frozen:
                data = frozen.pop(shape)
                assert sum(hist.values()) == data["accepted"]
                assert [hist[j] for j in range(1, len(data["counts_from_one"])+1)] == data["counts_from_one"]
            tests.append({"shape": shape, "full_orders": factorial(n-1),
                          "middle_rings": dict(sorted(hist.items())),
                          "deletion_pgf_checked": n <= 8, "chains_checked": chains,
                          "compressed_fixed": dict(sorted(fixed.items())), "two_total": two})
    assert not frozen
    return {"summary": {"shapes": len(tests),
                        "orders": sum(r["full_orders"] for r in tests),
                        "chain_checks": sum(r["chains_checked"] for r in tests),
                        "pgf_checks": sum(r["deletion_pgf_checked"] for r in tests)},
            "checks": tests}


if __name__ == "__main__":
    print(json.dumps(run(), indent=2))
