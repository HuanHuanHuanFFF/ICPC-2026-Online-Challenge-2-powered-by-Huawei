"""Finite checks for the given paired words. All cyclic products read right to left."""
from collections import Counter
from fractions import Fraction as F
from functools import cache
from math import factorial


def succ(word):
    p = [None] * (len(word) + 1)
    for x, y in zip((0,) + word, word + (0,)):
        p[x] = y
    assert sorted(p) == list(range(len(p)))
    return p


def cycles(p):
    seen = set()
    for x in range(len(p)):
        if x in seen:
            continue
        orbit = []
        while x not in seen:
            seen.add(x)
            orbit.append(x)
            x = p[x]
        assert x == orbit[0]
        yield tuple(orbit)


def groups(p, q):
    inverse = [None] * len(p)
    for x, y in enumerate(p):
        inverse[y] = x
    return [c for c in cycles([inverse[y] for y in q]) if len(c) > 1]


def axes(parts, chosen=None):
    if chosen is None:
        chosen = [1] * len(parts)
    a, b = [], []
    for g, h in zip(parts, chosen):
        for i, x in enumerate(g):
            y = g[(h-i-1) % len(g)]
            z = g[(h-i) % len(g)]
            if x < y:
                a.append((x, y))
            if x < z:
                b.append((x, z))
    return a, b


def toggle(p, pairs):
    ans = p.copy()
    for x, y in pairs:
        ans[x], ans[y] = ans[y], ans[x]
    return ans


def interlacement(edges):
    matrix = []
    for u, v in edges:
        x, y = sorted((u, v))
        matrix.append(sum(1 << j for j, (a, b) in enumerate(edges)
                          if (x < a < y) != (x < b < y)))
    return matrix


def expand(word, parts):
    """Replace each pivot by adjacent copies, index chords by whole relative cycles."""
    width = {c[0]: len(c) - 1 for c in parts}
    start, i = {}, 0
    for x in (0,) + word:
        start[x] = i
        i += width.get(x, 1)
    edges, blocks = [], []
    for c in parts:
        blocks.append(((1 << (len(c)-1))-1) << len(edges))
        edges.extend((start[c[0]] + j, start[x]) for j, x in enumerate(c[1:]))
    return interlacement(edges), blocks


def nullity(matrix, mask):
    pivots = {}
    bits = mask
    while bits:
        key = bits & -bits
        bits ^= key
        row = matrix[key.bit_length()-1] & mask
        while row:
            j = row.bit_length()-1
            if j not in pivots:
                pivots[j] = row
                break
            row ^= pivots[j]
    return mask.bit_count() - len(pivots)


@cache
def single(shape):
    """Boccara integral by a finite signed beta sum over subsets of cycles."""
    if (sum(shape) - len(shape)) % 2:
        return F(0)
    n = sum(shape)
    coefficients = Counter({0: 1})
    for m in shape:
        sign = 1 if m % 2 else -1
        coefficients.update({j + m: sign * c for j, c in coefficients.items()})
    return F(sum(c * factorial(j) * factorial(n-j) for j, c in coefficients.items()),
             factorial(n+1))


def profile(word, other):
    p, q = succ(word), succ(other)
    parts = groups(p, q)
    matrix, blocks = expand(word, parts)
    a, b = axes(parts)
    assert toggle(toggle(p, b), a) == q
    pos = {x: i for i, x in enumerate((0,) + word)}
    cross = interlacement([(pos[x], pos[y]) for x, y in b])
    middle = 1 + nullity(cross, (1 << len(b))-1)
    assert middle == len(list(cycles(toggle(p, b))))
    k = len(parts)
    all_bits = (1 << k)-1
    ring = []
    prob = []
    for mask in range(all_bits+1):
        chosen = [i for i in range(k) if mask >> i & 1]
        chord_mask = sum(blocks[i] for i in chosen)
        excess = nullity(matrix, chord_mask)
        assert excess <= min(chord_mask.bit_count(), len(matrix) - chord_mask.bit_count())
        assert excess % 2 == chord_mask.bit_count() % 2
        ring.append(1+excess)
        prob.append(single(tuple(sorted(len(parts[i]) for i in chosen))))
    assert ring[0] == ring[-1] == 1 and prob[-1] > 0
    return parts, a, b, middle, ring, prob
