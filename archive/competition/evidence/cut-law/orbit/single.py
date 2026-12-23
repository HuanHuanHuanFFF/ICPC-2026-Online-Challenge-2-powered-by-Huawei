"""Integer risk checks for the specified one-cycle perturbation. No solver."""
from collections import Counter
from hashlib import sha256
from itertools import permutations
import json
from math import gcd


def residue_lift(count, target):
    """Signed residues by the successive gcds in this finite support."""
    m = len(target) - 1
    value = sum(target)
    subgroups = []
    g = m
    for h in sorted(count):
        smaller = gcd(g, count[h])
        if smaller < g:
            subgroups.append((h, g, g // smaller))
        g = smaller
    assert value % g == 0
    correction = {}
    for h, old, index in subgroups[::-1]:
        amount = next(k for k in range(-(index // 2), index // 2 + 1)
                      if (value - k * count[h]) % old == 0)
        value -= amount * count[h]
        correction[h] = amount
    assert value % m == 0
    assert sum(map(abs, correction.values())) <= m // (2 * g)
    return correction


def inspect(w, digest):
    n = len(w)
    m = n - 1
    assert sorted(w) == list(range(n))
    delta = {i: (j - i) % n for i, j in zip(w, w[1:])}
    count = Counter(delta.values())
    g = gcd(*count.values())
    amount = n * (n + 1) // 2
    ok = amount % g == 0
    assert ok == (g == 1 or (g == 2 and n % 4 == 3))
    # If absolute equality fails, preserve ratios via a common shift.
    shift = 0 if ok else (amount + m // 2) % m - m // 2
    y = [n - w.index(t) - shift for t in range(n)]
    residual = residue_lift(count, y)
    z = [residual.get(delta.get(t), 0) for t in range(n)]
    d = [a - b for a, b in zip(y, z)]
    assert sum(d) % m == 0
    total, subtotal = sum(y), sum(d) // m
    row = {(w[-1] - t) % n: subtotal - d[t] for t in range(n)}
    radius = 0
    for i in range(n):
        for j in range(n):
            if i == j:
                continue
            discount = row[i] + (residual.get(j, 0) if i == 0 else 0)
            radius = max(radius, abs(discount))
            t = (w[-1] - i) % n
            assert abs((discount + y[t]) * m - total) <= (m // (2 * g)) * m
    assert radius <= 500
    # Direct token accounting on each shifted schedule.
    for t in range(n):
        order = [(i - t) % n for i in w]
        assert sorted(order) == list(range(n))
        tokens, fee, risk = 1, 0, 0
        for j, task in enumerate(order):
            emitted = int(task == 0)
            fee += tokens + emitted
            tokens += emitted
            if j:
                prev = order[j - 1]
                risk += 500 - row[prev] - (residual.get(task, 0) if prev == 0 else 0)
        assert fee <= 500000
        assert fee + risk == n + 500 * m + shift
    digest.update((json.dumps([w, g, shift, row, residual], separators=(',', ':')) + '\n').encode())
    return g, ok, shift, radius


if __name__ == '__main__':
    assert __debug__
    digest = sha256()
    table = []
    for n in range(2, 9):
        freq = Counter()
        good = bound = 0
        for tail in permutations(range(1, n)):
            g, ok, shift, radius = inspect((0,) + tail, digest)
            freq[g] += 1
            good += ok
            bound = max(radius, bound)
        table.append(dict(n=n, gcd_histogram=dict(sorted(freq.items())), absolute=good,
                          total=sum(freq.values()), max_tick_change=bound))
    boundary = []
    for n in [499, 500]:
        w = tuple(range(n))
        for name, sample in [('natural', w), ('end-transposition', w[:-2] + w[-2:][::-1]),
                             ('two-jumps', (0,) + w[2:] + (1,)),
                             ('parities', w[::2] + w[1::2])]:
            g, ok, shift, radius = inspect(sample, digest)
            boundary.append(dict(n=n, name=name, g=g, absolute=ok, shift=shift, max_tick_change=radius))
    print(json.dumps(dict(small=table, large=boundary, sha256=digest.hexdigest()), indent=2))
