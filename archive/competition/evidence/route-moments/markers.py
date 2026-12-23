"""Balanced layer contexts. Input panels are in problem units times 1000."""
from collections import Counter
from fractions import Fraction as F
from itertools import permutations
from math import exp, sqrt
from random import Random
from statistics import mean, stdev


def gram(x, y):
    return len(x)*sum(a*b for a, b in zip(x, y))-sum(x)*sum(y)


def fit(ranks, k):
    center = [2*r-len(ranks)+1 for r in ranks]
    rows = [sum(center[i*k:(i+1)*k]) for i in range(k)]
    cols = [sum(center[j::k]) for j in range(k)]
    return F(sum(x*x for x in rows+cols), k*sum(x*x for x in center))


def panel(k):
    m = k*k
    n = 3*m
    s = [[0]*n for _ in range(n)]
    e = [[0]*n for _ in range(n)]
    unit = 16000 if k == 3 else 750
    for a in range(m):
        i = a//k
        s[m+a][0] = k*i*unit
        s[0][2*m+a] = i*unit
        if k == 3:
            e[m+a][0] = [0, 100, 500][i]
            e[0][2*m+a] = [700, 300, 500][i]
    assert all(0 <= u <= 100000 for row in s for u in row)
    assert all(0 <= u <= 1000 for row in e for u in row)
    return s, e


def original_invoice(path, S, R):
    n = len(path)
    assert len(set(path)) == n and min(path) == 0 and max(path) == n-1
    # No precedence requirements. Every position interval is [1,n].
    bill, history = 0, 1
    for vertex in path:
        length = 1000 if vertex == 0 else 0
        bill += history + length
        history += length
    g = sum(S[u][v] for u, v in zip(path, path[1:]))
    e = sum(R[u][v] for u, v in zip(path, path[1:]))
    return bill, g, e


def path_of(k, ranks, r, rng=None):
    m = k*k
    labels = list(range(m))
    bs = [list(range(m+i*k, m+(i+1)*k)) for i in range(k)]
    ds = [list(range(2*m+j*k, 2*m+(j+1)*k)) for j in range(k)]
    if rng is not None:
        rng.shuffle(labels)
        for row in bs+ds:
            rng.shuffle(row)
    anchor = labels.index(0)
    labels[anchor], labels[r] = labels[r], labels[anchor]
    path = [None]*(3*m)
    for cell, rank in enumerate(ranks):
        i, j = divmod(cell, k)
        path[3*rank:3*rank+3] = [bs[i][j], labels[rank], ds[j][i]]
    return path


def square(k, seed):
    rng = Random(seed)
    m, n = k*k, 3*k*k
    S, R = panel(k)
    lex = list(range(m))
    if k == 3:
        magic = [7, 0, 5, 2, 4, 6, 3, 8, 1]
    else:
        assert k % 4 == 0
        magic = [m-1-r if (r//k % 4 == r % 4 or r//k % 4 + r % 4 == 3)
                 else r for r in lex]
    assert sorted(magic) == lex
    assert fit(magic, k) == 0 and fit(lex, k) == 1
    print(f"k={k} n={n} seed={seed}")
    marginal = None
    for name, matrix in [("lex", lex), ("reverse", lex[::-1]), ("magic", magic)]:
        data = [original_invoice(path_of(k, matrix, r), S, R) for r in lex]
        C, G, E = zip(*data)
        assert all(c == n + 1000*(n-1-3*r) for r, c in enumerate(C))
        assert all(c <= n+1000*(n-1) for c in C)
        assert len(set(G)) == m
        now = (Counter(C), Counter(zip(G, E)))
        assert marginal is None or now == marginal
        marginal = now
        assert gram(C, G)**2 == fit(matrix, k)*gram(C, C)*gram(G, G)
        print(f"  {name} F={fit(matrix,k)} C,G cross={gram(C,G)} C,E cross={gram(C,E)}")
        if k == 3:
            budget = 14027
            legal = [(c, g, e) for c, g, e in data if c <= budget]
            assert len(legal) == 5 and legal[0][0] == budget
            avg = sum(100*g/(100000*(n-1))*exp(-c/budget-0.002*e/1000)
                      for c, g, e in legal)/len(data)
            print(f"  rows (bill,1000G,1000E)={data}")
            print(f"  B={budget}, include invalid as zero, E[points]={avg:.10f}")
            if name == "magic":
                assert gram(C, E) == 0
                assert all(e == 100*r for r, (c, g, e) in enumerate(data) if c <= budget)
                x, _, y = zip(*legal)
                assert gram(x, y) < 0 and gram(x, y)**2 == gram(x, x)*gram(y, y)
        if k == 12:
            samples = []
            for _ in range(2048):
                r = rng.randrange(m)
                observed = original_invoice(path_of(k, matrix, r, rng), S, R)
                assert observed == data[r]
                samples.append(observed)
            x, y, _ = zip(*samples)
            print(f"  physical samples={len(x)} sample corr={gram(x,y)/sqrt(gram(x,x)*gram(y,y)):.8f}")
            if name == "magic":
                u = [m*c-sum(C) for c in C]
                v = [m*g-sum(G) for g in G]
                assert all(a*a == 16*b*b for a, b in zip(u, v))
                se = sqrt(m*sum((a*b)**2 for a, b in zip(u, v)) /
                          (sum(a*a for a in u)*sum(b*b for b in v)*len(samples)))
                print(f"  exact |C-E[C]|=4|1000G-E[1000G]|, known-moments SE={se:.8f}")
    if k == 3:
        # Centered ranks are -4..4, sum of squares = 60.
        total = count = 0
        for t in permutations(range(-4, 5)):
            total += sum((t[i]+t[i+3]+t[i+6])**2 + sum(t[3*i:3*i+3])**2
                         for i in range(3))
            count += 1
        exact = F(total, 180*count)
        print(f"  words={count} exact E[F]={exact}")
        assert exact == F(2, k+1)
    if k == 12:
        values = []
        for _ in range(4096):
            shuffled = lex.copy()
            rng.shuffle(shuffled)
            values.append(float(fit(shuffled, k)))
        print(f"  word samples={len(values)} E[F]={F(2,k+1)} sample mean={mean(values):.8f}"
              f" standard error={stdev(values)/sqrt(len(values)):.8f}")


if __name__ == "__main__":
    square(3, 421007)
    square(12, 421016)
