"""Independent checks of the exact two-special-block transports and polynomial weights."""
from collections import Counter
from fractions import Fraction as F
import gzip
from itertools import product
import json
from math import comb, factorial, prod
from pathlib import Path


def local(shape):
    words = ["".join(w) for w in product(*("HEDL" if s else "PMQ" for s in shape))]
    weight = {w: prod(3 if t in "HE" else 1 if t in "DL" else 4 if t == "M" else 2
                      for t in w) for w in words}
    level = {w: len(w)+sum((s or 1)*(-1 if t in "HP" else 1 if t in "LQ" else 0)
                           for t, s in zip(w, shape)) for w in words}

    def move(u, v):
        positions = [(x, y, s) for x, y, s in zip(u, v, shape) if x != y]
        if len(positions) != 1:
            return False
        x, y, s = positions[0]
        return (x+y if s != -1 else y+x) in ("HE", "HD", "EL", "PM", "MQ")

    return words, weight, level, move


def chains():
    same = [(1, "HH HE EE EL LL"), (2, "HH HE EE EL"), (3, "HH EH EE LE"),
            (1, "HH HD ED LD"), (1, "HH DH DE DL"), (1, "HH HD DD"),
            (1, "HD ED"), (2, "DH DE"), (3, "HE HL"), (3, "EH LH"),
            (2, "HE EE"), (1, "EH EE"), (1, "EH ED"), (1, "HE"), (1, "EH")]
    mixed = [(3, "HL EL EE LE LH"), (1, "DL DE DH"), (1, "HD ED LD"),
             (2, "HD HH DH"), (7, "HE HH EH"), (2, "HE EE EH"),
             (4, "EE"), (2, "ED"), (2, "DE"), (1, "DD"), (1, "LL")]
    for sign, plan in ((1, same), (-1, mixed)):
        words, w, rank, move = local((1, sign))
        count = Counter()
        for size, chain in plan:
            path = chain.split()
            assert all(move(a, b) for a, b in zip(path, path[1:]))
            twice = rank[path[0]]+rank[path[-1]]
            assert 2 <= twice <= 4 if sign == 1 else twice == 4
            for t in path:
                count[t] += size
        assert all(count[x] == w[x] for x in words) and len(count) == 16
        print("local chain signs", sign, "copies", sum(count.values()), "chains", sum(a for a, _ in plan))


def binom(n, j):
    return comb(2*n, n+abs(j))


def totals(n, mixed):
    # Evaluate through actual binomial ratios, without factor polynomials from the generator.
    B = binom(n, 0)
    if mixed:
        factor = 42*(3*n+2)*prod(n+i for i in range(1, 6))
        amount = F(120*(comb(2*n+6, n+3)//(n+4)), 14*(48*B+24*binom(n, 1)))
        assert 0 < amount <= 1
        return [F(factor*binom(n, j), B) for j in range(6)] + [
            F(factor*binom(n, j), B)*amount for j in range(2)]
    return [F(binom(n, j)*prod(n+i for i in (1, 2, 3)), B) for j in range(4)]


def coefficients(mixed):
    degree = 6 if mixed else 3
    start = 4 if mixed else 3
    counts = 8 if mixed else 4
    samples = [totals(start+i, mixed) for i in range(degree+1)]
    out = [[F(0) for _ in range(counts)] for _ in range(degree+1)]
    falling = [1]
    for k in range(degree+1):
        for j, value in enumerate(falling):
            for i in range(counts):
                out[j][i] += samples[0][i]*value/factorial(k)
        samples = [[y-x for x, y in zip(row, nxt)] for row, nxt in zip(samples, samples[1:])]
        falling = [x-k*y for x, y in zip([0]+falling, falling+[0])]
    for n in (start, start+1, 12, 45, 81):
        assert totals(n, mixed) == [sum(a[i]*(n-start)**j for j, a in enumerate(out))
                                    for i in range(counts)]
    assert all(t.denominator == 1 and t >= 0 for row in out for t in row)
    return [[int(t) for t in row] for row in out]


def marks(mask, q):
    blocks = [
        (("EHMP", "HEQM"), ("ELQM", "HDMQ"), ("DHPM", "LEMP")),
        (("EHPM", "HEMQ"), ("ELMQ", "HDQM"), ("DHMP", "LEPM")),
        (("EHPP", "HEMM"), ("ELMM", "HDPQ"), ("DHMM", "LEQP")),
        (("EHMM", "HEQQ"), ("ELQP", "HDMM"), ("DHPQ", "LEMM")),
    ]
    for i, group in enumerate(blocks):
        a = (24 if i < 2 else 12)*q[int(i >= 2)]
        if mask >> i & 1:
            yield group[0][0], group[0][1], 3*a
        else:
            for low, high in group[1:]:
                yield low, high, a


def verify(it, cells, rank0, step, values, marked):
    keys, w, rank, move = cells
    sent, take = Counter(), Counter()
    heads, tails = set(), set()
    for u, v, value in marked:
        assert rank[u] == rank[v]
        heads.add(v)
        tails.add(u)
        take[v if step == -1 else u] += value
    assert not heads & tails
    rows = next(it)
    for i, j, n in rows:
        assert type(n) is int and n > 0 and 0 <= i < len(keys) and 0 <= j < len(keys)
        x, y = keys[i], keys[j]
        if x != y:
            assert move(x, y) if step < 0 else move(y, x)
        sent[x] += n
        take[y] += n
    for word in keys:
        assert sent[word] == w[word]*values[abs(rank0+step-rank[word])]
        assert take[word] <= w[word]*values[abs(rank0-rank[word])]
    return len(rows)


def main():
    chains()
    same = local((1, 1))
    mixed = local((1, -1, 0, 0))
    rows = json.loads(gzip.decompress(Path(__file__).with_name("two.json.gz").read_bytes()))
    it = iter(rows)
    lengths = 0
    for n in range(3):
        lengths += verify(it, same, 1, 1, [binom(n, j) for j in range(4)], [])
    for values in coefficients(False):
        lengths += verify(it, same, 1, 1, values, [])
    blocks = []
    for r in range(4):
        A = 14*(48*binom(r, 0)+24*binom(r, 1))
        C = 120*(comb(2*r+6, r+3)//(r+4))
        assert A >= C
        blocks.append([A*binom(r, j) for j in range(6)]+[C*binom(r, j) for j in range(2)])
    for values in blocks + coefficients(True):
        for mask, direction in product(range(16), (-1, 1)):
            lengths += verify(it, mixed, 4, direction, values[:6], marks(mask, values[6:]))
    assert next(it, None) is None
    print("transports", len(rows), "integer shipments", lengths)
    print("mixed normalized coefficients", coefficients(True))
    for g in range(2, 84):
        target = 2**g*comb(2*g, g)
        same_count = 2**(g-2)*sum(w*binom(g-2, 1-same[2][v]) for v, w in same[1].items())
        assert target-same_count == 2**(g-2)*(binom(g-2, 1)-binom(g-2, 3))
        if g < 4:
            continue
        r = g-4
        full = 2**r*sum(w*binom(r, 4-mixed[2][v]) for v, w in mixed[1].items())
        assert full-target == 2**r * 8*(comb(2*r+6, r+3)//(r+4))
        assert 4*(2*g-1)*(full-target) == target
        if g in (4, 5, 6, 83):
            print("g", g, "matching", target, "same upper", same_count, "mixed upper",
                  target-((full-target+13)//14))


if __name__ == "__main__":
    main()
