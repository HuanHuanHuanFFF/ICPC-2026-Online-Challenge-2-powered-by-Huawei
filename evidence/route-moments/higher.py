"""Integer checks of the uniform projection, using every physical ordering."""
from fractions import Fraction as F
from itertools import combinations, permutations
from math import factorial


def explained(n, d):
    m = max(n - 2*d, 0)
    return 1 - F(m*(m*m-1), n*(n*n-1))


def uniform(n, flat=False):
    N, k, size = n + 1, n//2, factorial(n)
    labels = range(1, N)
    price = [0] + [1 + i*i % 11 for i in labels]
    out = [0] + [price[i] if flat else ((17*i + 4) % 23) for i in labels]
    W = [[0 if i == j else (i*i + 13*j) % 19 for j in range(N)]
         for i in range(N)]
    D = [[out[i]*price[j] - out[j]*price[i] for j in range(N)]
         for i in range(N)]
    for i in labels:
        D[0][i] = sum(D[i])
        D[i][0] = -D[0][i]
    assert all(sum(row) == 0 for row in D)
    V = sum(x*x for row in D for x in row)//2
    mean2 = 2*(7*sum(price) + 3*sum(out)) + sum(
        out[i]*price[j] for i in labels for j in labels if i != j)
    normal = [{} for _ in range(k)]
    second = [[0]*k for _ in range(k)]
    error = [0]*(k+1)
    weighted = 0
    for word in permutations(labels):
        history, cost = 7, 0
        for i in word:
            cost += history * price[i] + 3*out[i]
            history += out[i]
        c2 = 2*cost - mean2
        weighted += c2*sum(W[i][j] for i, j in zip(word, word[1:]))
        circle = (0,) + word
        z = [sum(D[i][circle[(r+h) % N]] for r, i in enumerate(circle))
             for h in range(1, k+1)]
        resid = N*c2
        error[0] += resid*resid
        for a in range(k):
            for b in range(k):
                second[a][b] += z[a]*z[b]
            resid -= (N-2*a-2)*z[a]
            error[a+1] += resid*resid
        assert resid == 0
        # Independent basis D_12=1, D_21=-1. Relabeling covers all pairs.
        r, s = circle.index(1), circle.index(2)
        raw = (s-r, r, -s)
        residual = N if r < s else -N
        edges = sorted(N*i+j for i, j in zip(word, word[1:]))
        for d in range(k):
            if residual:
                row = normal[d]
                for monomial in combinations(edges, d):
                    row[monomial] = row.get(monomial, 0) + residual
            h = d + 1
            residual -= (N-2*h)*sum((x % N == h) - (x % N == N-h) for x in raw)
        assert residual == 0
    assert all(not any(row.values()) for row in normal)
    assert all(second[a][b]*n*(n-1) == (a == b)*size*2*N*V
               for a in range(k) for b in range(k))
    assert 3*error[0] == size*N*N*V
    assert all(error[d] == error[0]*(1-explained(n, d)) for d in range(k+1))
    assert n*weighted == size*sum(D[i][j]*W[i][j] for i in labels for j in labels)
    print(f"n={n} flat={flat} words={size} ||D+||^2={V} "
          f"nontrivial columns per d={list(map(len, normal))} normal eq=OK")


if __name__ == "__main__":
    for n in range(2, 9):
        uniform(n)
    uniform(6, flat=True)
    for d in [1, 2, 3, 5, 10, 20, 50, 52, 100, 134, 249, 250]:
        value = explained(500, d)
        print(f"n=500 d={d} fraction={value} percent={100*float(value):.8f}")
    for target in [10, 25, 50, 75, 90, 99, 100]:
        print(f"n=500 target={target}% min d=",
              next(d for d in range(251) if 100*explained(500, d) >= target))
