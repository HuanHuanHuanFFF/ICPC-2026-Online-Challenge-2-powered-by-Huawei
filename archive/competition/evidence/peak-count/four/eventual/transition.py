"""Exact coefficient diagnostics for the growing rare-type law and the rounding estimate."""
from collections import Counter
from fractions import Fraction as F
from itertools import product
from math import comb


def shortfall():
    local = tuple((0, -1, 0, 3)[n.bit_count()] for n in range(8))
    corrected = tuple(v-(v == 3) for v in local)
    assert sum(v*v for v in local) == 12
    energy = Counter()
    tests = 0
    for signs in product((1, -1), repeat=3):
        ranks, raw = {}, {}
        for u in product(range(8), repeat=3):
            ranks[u] = sum(s*corrected[x] for s, x in zip(signs, u))
            raw[u] = sum(3*s*local[x] for s, x in zip(signs, u))
        diff = [raw[x]-4*ranks[x] for x in raw]
        assert max(diff)-min(diff) == 3
        for word in ranks:
            for t in range(3):
                for j in (1, 2, 4):
                    other = word[:t]+(word[t] ^ j,)+word[t+1:]
                    assert (ranks[word]-ranks[other])*(raw[word]-raw[other]) > 0
                    tests += 1
        mean = F(sum(i*i for i in ranks.values()), 512)
        loss = F(9, 2)-mean
        assert loss == (F(57, 32) if abs(sum(signs)) == 3 else F(61, 32))
        energy[loss] += 1
    print("signed three-group correction tests", tests, "gain multiplicities", dict(energy))


def tail():
    def remaining(r):
        return F(3*sum((3-j)*comb(r, j)*3**(r-j) for j in range(min(2, r)+1)), 4**r)
    for r in range(161):
        atom = F(sum(comb(r, j)*3**(r-j) for j in range(min(2, r)+1)), 4**r)
        assert remaining(r)-remaining(r+1) == F(3, 4)*atom
        if r in (2, 10, 20, 40, 80, 100, 160):
            print("keep", r, "remaining-energy bound", format(float(remaining(r)), ".10g"))


def distribution(m, p):
    freq = Counter({0: 1})
    for i in range(m):
        term = Counter()
        sign = 1 if i < p else -1
        for value, count in freq.items():
            term[value] += 4*count
            term[value-sign] += 3*count
            term[value+3*sign] += count
        freq = term
    assert sum(freq.values()) == 8**m
    assert sum(v*q for v, q in freq.items()) == 0
    assert 2*sum(v*v*q for v, q in freq.items()) == 3*m*8**m
    return freq


def ratios():
    # Only the exact central count of the specified construction is used.
    for m in (4, 8, 16, 32, 64, 128, 256):
        g = m*m
        n = g-m
        B = [comb(2*n, n)]
        for i in range(3*m):
            B.append(B[-1]*(n-i)//(n+i+1))
        norm = (1 << m)*comb(2*g, g)
        result = []
        for p in (m, m//2):
            freq = distribution(m, p)
            center = sum(count*B[abs(v)] for v, count in freq.items())
            ratio = F(center, norm)
            result.append(format(float((1-ratio)*g/m), ".10f"))
        print("g", g, "m", m, "scaled gap all/split", *result)


if __name__ == "__main__":
    shortfall()
    tail()
    ratios()
