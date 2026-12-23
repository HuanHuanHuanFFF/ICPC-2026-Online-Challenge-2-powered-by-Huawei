"""Explicit integer and rational certificates for AB A^(m-2) B^(m-2) AB."""
from collections import defaultdict
from hashlib import sha256
import json
from math import gcd


def ring(m):
    # Sparse records modulo x^m=y^m=1. Products below are fixed short formulas.
    def add(*terms):
        result = defaultdict(int)
        for t in terms:
            for key, c in t.items():
                result[key] += c
        return {key: c for key, c in result.items() if c}

    def shift(a, i=0, j=0, scale=1):
        return {((u+i) % m, (v+j) % m): c*scale for (u, v), c in a.items()}

    def mul(a, b):
        result = defaultdict(int)
        for (u, v), c in a.items():
            for (i, j), f in b.items():
                result[(u+i) % m, (v+j) % m] += c*f
        return {key: c for key, c in result.items() if c}
    return add, shift, mul


def reduced(poly, m, modulus):
    # Coefficients of x^r (1,z) in the explicit finite quotient, z^2=-1.
    d = gcd(m, 3)
    periods = m // d
    inv = next(k for k in range(periods) if (k * (3 // d)) % periods == 1)
    values = [0] * (2 * d)
    for (i, j), c in poly.items():
        s, r = divmod(i - j, d)
        a, b = [(1, 0), (0, 1), (-1, 0), (0, -1)][j % 4]
        for _ in range((-s * inv) % periods):
            a, b = a - b, a + b
        values[2*r] += c*a
        values[2*r+1] += c*b
    return [x % modulus for x in values]


def cross(m):
    add, shift, mul = ring(m)
    one = {(0, 0): 1}
    x = lambda k: shift(one, k, 0)
    z = lambda k: shift(one, k, k)
    h, t = x(-3), add(one, z(1))
    u = add(one, mul(h, z(1)), z(-1))
    w = add(one, z(-2))
    v = mul(x(1), w)
    kernel = add(one, x(-1), z(-1))
    cube = add(mul(h, mul(h, h)), mul(t, mul(h, h)), mul(h, mul(t, t)), mul(t, mul(t, t)))
    p = shift(cube, -1, -1)
    q = add(z(4), shift(z(3), scale=4), shift(z(2), scale=5), shift(mul(t, cube), scale=-1))
    assert add(mul(p, u), mul(q, w)) == add(x(-12), shift(one, scale=4))
    if m % 4 == 0:
        k = m // (4 * gcd(m, 3))
        denominator = 4**k - (-1)**k
        inv = add(*(shift(x(-12*j), scale=(-1)**j * 4**(k-1-j)) for j in range(k)))
        p, q = mul(p, inv), mul(q, inv)
        assert 3 * sum(map(abs, p.values())) <= 15 * denominator
        assert 3 * sum(map(abs, q.values())) <= 40 * denominator
        assert not any(reduced(u, m, denominator)) and not any(reduced(v, m, denominator))
        difference = add(one, shift(one, 1, 0, -1), shift(one, 0, 1, -1), z(1))
        assert reduced(mul(difference, kernel), m, denominator) == reduced(one, m, denominator)
    else:
        denominator = 1
        length = m // gcd(m, 2)
        alt = add(*(shift(z(-2*j), scale=(-1)**j) for j in range(length)))
        assert mul(w, alt) == shift(one, scale=2)
        p = shift(p, 12)
        q = shift(add(q, shift(alt, scale=-2)), 12)
    p = mul(kernel, p)
    q = mul(kernel, q)
    assert add(mul(p, u), mul(q, w)) == shift(kernel, scale=denominator)
    if denominator == 1:
        assert max(map(abs, p.values())) <= 15 and max(map(abs, q.values())) <= 46
    else:
        assert gcd(denominator, *p.values(), *q.values()) == 1
    return denominator, p, q


def pricing(m, amount):
    # Returns integer numerators over 'scale' per thousandth of risk.
    n = 2*m
    word = 'AB' + 'A' * (m-2) + 'B' * (m-2) + 'AB'
    seats = [j for j, color in enumerate(word) if color == 'A']
    h = [n - j + 1 - (i == m-1) for i, j in enumerate(seats)]
    t = m + 1
    cols = [t - h[-i] for i in range(m)]
    q, r = divmod(sum(h) - (m-1)*t, m)
    cols.extend(q + (i < r) for i in range(m))
    rows = [-1] + [0] * (n-2) + [1]
    assert max(map(abs, cols)) <= m
    for u in range(m):
        assert sum(cols) - cols[(-u) % m] == h[u]
        assert sum(rows) - rows[n-1-u] == -int(u == 0)
    den, p, q = cross(m)
    scale = den // gcd(den, amount)
    factor = amount // gcd(den, amount)
    extras = {((-i) % m, m + (-j) % m): c*factor for (i,j), c in p.items()}
    extras.update({(m + (-j) % m, (1-i) % m): c*factor for (i,j), c in q.items()})
    radius_bound = (m + 1) * amount * scale + max(map(abs, extras.values()))
    assert radius_bound <= 500*scale
    if amount == 1:
        assert radius_bound <= 297*scale

    def ticks(i, j):
        return 500*scale - amount*scale*(rows[i]+cols[j]) - extras.get((i, j), 0)
    return word, scale, ticks, radius_bound


def read_case(m, amount, digest):
    word, scale, ticks, bound = pricing(m, amount)
    n = len(word)
    phases = [(0, 0), (0, m-1), (m-1, m-1), (m-1, 0), (m//2, (m+1)//2), (m//3-1, m-2)]
    if m <= 20:
        phases = [(u, v) for u in range(m) for v in range(m)]
    cost_min, cost_max = 10**15, 0
    for u, v in phases:
        # Direct shifted physical order, token propagation and table lookup.
        a = b = 0
        tasks = []
        for color in word:
            if color == 'A':
                tasks.append((a - u) % m)
                a += 1
            else:
                tasks.append(m + ((b - v) % m))
                b += 1
        assert sorted(tasks) == list(range(n))
        tokens, fee, risk = 1, 0, 0
        for j, task in enumerate(tasks):
            o = amount if task == 0 else 0
            fee += (1 + (task == m)) * tokens + o
            tokens += o
            if j:
                val = ticks(tasks[j-1], task)
                assert 0 <= val <= 1000 * scale
                risk += val
        assert fee <= 500000
        assert fee*scale + risk == (n + 1 + 500 * (n - 1)) * scale
        digest.update((json.dumps([m, amount, u, v, fee, risk, scale], separators=(',', ':')) + '\n').encode())
        cost_min, cost_max = min(cost_min, fee), max(cost_max, fee)
    return dict(m=m, output=amount, denominator=scale, native=scale == 1,
                phases=len(phases), direct_costs=[cost_min, cost_max],
                tick_bound_ceiling=(bound + scale - 1) // scale)


if __name__ == '__main__':
    assert __debug__
    digest = sha256()
    cases = [read_case(m, 1, digest) for m in range(3, 251)]
    extra = [read_case(m, d, digest) for m, d in [(4,5),(8,15),(12,5),(24,15)]]
    assert all(row['native'] == (row['m'] % 4 != 0) for row in cases)
    selected = {3, 4, 5, 8, 12, 16, 24, 32, 64, 128, 248, 249, 250}
    print(json.dumps(dict(unit_cases=len(cases), unit_native=sum(row['native'] for row in cases),
                          direct_readings=sum(row['phases'] for row in cases + extra),
                          selected=[row for row in cases if row['m'] in selected],
                          nonunit_examples=extra, sha256=digest.hexdigest()), indent=2))
