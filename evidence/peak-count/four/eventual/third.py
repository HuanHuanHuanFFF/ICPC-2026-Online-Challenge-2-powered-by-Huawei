"""Independent arithmetic and the 91/97-task crossover panels."""
from collections import Counter
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import permutations, product
from math import comb, factorial, prod
from pathlib import Path
import sys
from physical import item
from second import next_size


def chain_loss():
    ordinary = (4, 2, 2)
    special = (3, 2, 2, 1)
    opposite = (5,)*3+(3,)*13+(1,)*10
    for chains in ((ordinary, ordinary, special), (ordinary, opposite)):
        distribution = Counter()
        for choice in product(*chains):
            for p in product(*(range(d) for d in choice)):
                distribution[sum(p)-sum(d-1 for d in choice)//2] += 1
        assert sum(distribution.values()) == 512
        second = F(sum(p*p*q for p, q in distribution.items()), 512)
        assert second == (F(2) if len(chains) == 3 else F(15, 8))
        print("three factors", len(chains), "centered chain energy", second,
              "first loss", second-F(3, 2))


def source(g):
    n = 6*g+1
    quality = 248318-494*(g-2)
    lines = [f"{n} 1 {n}"]
    lines.extend(item(min(100000, max(0, quality-100000*i)))+" 0 1 1" for i in range(n))
    gain = [[0]*n for _ in range(n)]
    win = [(1, 1)]
    for group, a in enumerate(range(1, n, 6)):
        win += [(a+i, a+j) for i, j in ((1, 6), (2, 3), (2, 3), (4, 5), (4, 5), (1, 6))]
        for x, y, z in product((0, 1), repeat=3):
            (u, v), (s, t), (p, q) = (a+5*x, a+5-5*x), (a+1+y, a+2-y), (a+3+z, a+4-z)
            if group < 2:
                w = 319 if group == 0 else 261
                for prev in ([0] if not group else [1, 6]):
                    gain[prev][u] = w*(x ^ group)
                gain[u][s] = w*((x == y) ^ group)
                gain[s][t] = w*(y ^ group)
                gain[t][p] = w*((y == z) ^ group)
                gain[p][q] = w*(z ^ group)
                gain[q][v] = w*((z == x) ^ group)
            else:
                gain[u][s] = 493*(x ^ y)
                gain[t][p] = y ^ z
                gain[p][q] = 493*z
                gain[q][v] = z ^ x
    for t in (1, 2):
        lines.extend(" ".join(item(t*v) for v in row) for row in gain)
    lines.append("0")
    lines.extend(f"{a} {b}" for a, b in win)
    return ("\n".join(lines)+"\n").encode("ascii")


def rank(x, y):
    f = (0, -1, 0, 3)
    z = (0, -1, 0, 1)
    a, b = x.bit_count(), y.bit_count()
    real = 11*f[a]-9*f[b]+2
    rounded = z[a]-z[b]+(a == 3 and b != 3)
    assert abs(real-17*rounded) <= 8
    return real, rounded


def formula(g):
    n = g-2
    B, D, E, H = (comb(2*n, n+i) for i in range(4))
    return 2**n*(26*B+28*D+7*E+3*H)


def read(raw):
    stream = iter(raw.split())

    def units():
        t = next(stream)
        x, _, y = t.partition(b".")
        assert len(y) <= 3 and x.isdigit()
        return 1000*int(x)+int(y.ljust(3, b"0"))

    n, first, budget = (int(next(stream)) for _ in range(3))
    g = n//6
    assert first == 1 and n == budget == 6*g+1 <= 97
    tasks = [(units(), int(next(stream)), int(next(stream)), int(next(stream))) for i in range(n)]
    assert all(0 <= q <= 100000 and (o, p, r) == (0, 1, 1) for q, o, p, r in tasks)
    Q = sum(t[0] for t in tasks)
    assert Q == 248318-494*(g-2)
    G, R = [[[units() for j in range(n)] for i in range(n)] for _ in range(2)]
    for i, j in product(range(n), repeat=2):
        assert 0 <= G[i][j] <= 493 and R[i][j] == 2*G[i][j]
        assert i != j or G[i][j] == 0
        if (i-1)//6 != (j-1)//6:
            assert G[i][j] == 319*(i == 0 and j == 6)+261*(i in (1, 6) and j == 7)
    assert int(next(stream)) == 0
    win = [(int(next(stream))-1, int(next(stream))-1) for i in range(n)]
    assert win[0] == (0, 0) and next(stream, None) is None
    choices = []
    for start in range(1, n, 6):
        group = start//6
        ids = range(start, start+6)
        assert all(start <= win[i][0] <= win[i][1] < start+6 for i in ids)
        words, table = {}, {}
        for word in permutations(ids):
            if not all(win[i][0] <= j <= win[i][1] for i, j in zip(word, ids)):
                continue
            x, y, z = (int(word[i] != start+i) for i in (0, 1, 3))
            mask = x+2*y+4*z
            assert mask not in words
            words[mask] = word
            seq = (start-1,)+word
            value = sum(G[i][j] for i, j in zip(seq, seq[1:]))
            if group == 0:
                assert value == 319*(3, 2, 3, 6)[x+y+z]
            elif group == 1:
                assert value == 261*(3, 4, 3, 0)[x+y+z]
            else:
                assert value == 493*((x ^ y)+z)+(x ^ z)+(y ^ z)
            table[mask] = value
        assert len(words) == 8
        assert all(table[0]+table[i+j] != table[i]+table[j] for i, j in ((1, 2), (1, 4), (2, 4)))
        choices.append(words)
    denom = (Q+100000*(n-1))*factorial(36)*250000**36
    cache = {}

    def measure(mask):
        code = [mask >> (3*i) & 7 for i in range(g)]
        order = (0,)+sum((table[key] for table, key in zip(choices, code)), ())
        assert sorted(order) == list(range(n))
        tokens, bill, X, risk = first, 0, 0, 0
        for i, v in enumerate(order):
            assert win[v][0] <= i <= win[v][1]
            q, o, a, b = tasks[v]
            bill += tokens*a+o*b
            tokens += o
            X += q
            if i:
                X += G[order[i-1]][v]
                risk += R[order[i-1]][v]
        assert bill == budget and risk == 2*(X-Q)
        s, h = rank(code[0], code[1])
        ordinary = extra = 0
        for j in code[2:]:
            x, y, z = (j >> b & 1 for b in range(3))
            ordinary += (x ^ y)+z-1
            extra += (x ^ z)+(y ^ z)-1
        assert X == 250000+29*s+493*ordinary+extra
        assert (h+ordinary == 0) == (abs(X-250000) <= 246)
        if X not in cache:
            value = power = 1
            for k in range(1, 37):
                power *= -(250000+X-Q)
                value = value*250000*k+power
            lo, hi = 100*X*(value-power), 100*X*value
            v, u = ((2*t*10**10+denom)//(2*denom) for t in (lo, hi))
            assert v == u
            cache[X] = lo, hi, v
        return *cache[X], h+ordinary

    if g == 5:
        data = [measure(i) for i in range(8**g)]
        true = digits = 0
        smallest = 10**12
        for i, (lo, hi, q, layer) in enumerate(data):
            neighbors = [data[i ^ (1 << j)] for j in range(3*g)]
            if layer == 0:
                assert all(lo > p[1] for p in neighbors)
                smallest = min(smallest, min(q-p[2] for p in neighbors))
            else:
                assert any(hi < p[0] for p in neighbors)
            true += all(lo > p[1] for p in neighbors)
            digits += all(q > p[2] for p in neighbors)
        assert true == digits == formula(g)
        print("full words", len(data), "peaks", true, "ten-place gap", smallest)
    else:
        for j in range(g):
            for k in range(8):
                measure(k << (3*j))
        print("g", g, "second formula", next_size(g), "third", formula(g), "expanded SHA256",
              sha256(raw).hexdigest())


if __name__ == "__main__":
    chain_loss()
    gap = F(247**2, 2*250247**2)-F(246**2, 2*249754**2)
    assert gap/4 > F(1, 10**10)
    print("uniform raw gap lower", float(gap/4))
    for g in range(5, 17):
        n = g-2
        total = 0
        for i, j in product(range(8), repeat=2):
            _, k = rank(i, j)
            assert all(rank(i ^ bit, j)[1] != k and rank(i, j ^ bit)[1] != k for bit in (1, 2, 4))
            total += 2**n*comb(2*n, n-k)
        assert total == formula(g)
        assert (total > next_size(g)) == (g < 16)
    for g in (5, 15, 16):
        raw = source(g)
        if g >= 15:
            path = Path(__file__).with_name(f"third{6*g+1}.in.gz")
            if "--fixtures" in sys.argv and not path.exists():
                path.write_bytes(gzip.compress(raw, mtime=0))
            assert gzip.decompress(path.read_bytes()) == raw
        read(raw)
