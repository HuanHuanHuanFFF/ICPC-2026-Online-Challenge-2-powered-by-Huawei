"""Independent integer-coefficient tests of order-based risk formulas."""
from decimal import Decimal as D, localcontext
from itertools import permutations
from math import factorial


def refined(limit):
    tables = [None, {1: [1]}]
    euler = [[1], [1]]
    for n in range(2, limit+1):
        rows = {}
        for i in range(1, n+1):
            p = [0]*n
            for j, prev in tables[-1].items():
                for k, value in enumerate(prev):
                    p[k+int(j < i)] += value
            rows[i] = p
        tables.append(rows)
        euler.append([sum(col) for col in zip(*rows.values())])
    return tables, euler


def extended(out, price):
    p, o = [-sum(price)]+price, [-sum(out)]+out
    return [[a*d-b*c for c, d in zip(o, p)] for a, b in zip(o, p)]


def invoice(path, out, price):
    total, length = 0, 7
    for i in path:
        total += price[i-1]*length + 3*out[i-1]
        length += out[i-1]
    assert 0 < total <= 10**15
    return total


def difference(x):
    return [a-b for a, b in zip(x+[0], [0]+x)]


def check(n, tables, euler):
    N = n+1
    ids = range(1, N)
    p = [(i*17+1) % 13 + 1 for i in ids]
    o = [(i*i*3+1) % 41 for i in ids]
    u, v = [i*i for i in ids], [1]*n
    d = extended(o, p)
    mean2 = invoice(ids, o, p) + invoice(ids[::-1], o, p)
    mean2b = invoice(ids, u, v) + invoice(ids[::-1], u, v)
    delta = 2*invoice(ids, o, p)-mean2
    delta_b = 2*invoice(ids, u, v)-mean2b
    edges = {(i, j): ([0]*n, [0]*n) for i, j in permutations(range(N), 2)}
    count, first, second, mixed = [[0]*n for _ in range(4)]
    for path in permutations(ids):
        k = sum(a > b for a, b in zip(path, path[1:]))
        t = 2*invoice(path, o, p)-mean2
        b = 2*invoice(path, u, v)-mean2b
        count[k] += 1
        first[k] += t
        second[k] += t*t
        mixed[k] += t*b
        for key in zip((0,)+path, path+(0,)):
            counts, sums = edges[key]
            counts[k] += 1
            sums[k] += t
    assert count == euler[n]
    assert first == [delta*x for x in difference(euler[n-1])]
    size = factorial(n)
    for observed, ref in [(second, delta**2), (mixed, delta*delta_b)]:
        # At n=2 the quadratic factor has an extra formal degree; its multiplier is zero.
        for obs, num, x in zip(observed+[0], count+[0], difference(difference(euler[n-2]))):
            assert size*obs == sum(observed)*(num-x) + size*ref*x
    def arc(i, j):
        inner = [(i+r) % N for r in range(1, (j-i) % N)]
        return sum(d[a][b] for t, a in enumerate(inner) for b in inner[t+1:])
    for (i, j), (counts, sums) in edges.items():
        h = (j-i) % N
        row = tables[n][h]
        assert counts == row
        left = difference(tables[n-1].get(h-1, [0]*(n-1)))
        right = difference(tables[n-1].get(h, [0]*(n-1)))
        assert sums == [d[i][j]*row[k] + arc(i,j)*left[k] + arc(j,i)*right[k]
                        for k in range(n)]
    print(f"n={n} words={size} count={count} T={first} "
          f"two invoices and {len(edges)*n} directed edge coefficients OK")


def ratio(n):
    # Integer Eulerian recursion, high-precision substitution at the end.
    a = [1]
    for m in range(2, n+1):
        old = a
        a = [(j+1)*x + (m-j)*y
             for j, (x, y) in enumerate(zip(old+[0], [0]+old))]
    with localcontext() as ctx:
        ctx.prec = 4*n+25
        lam = D(1)/500
        x = (-lam).exp()
        def evaluate(poly):
            value = D(0)
            for c in reversed(poly):
                value = value*x+c
            return value
        relative = (1-x)*evaluate(old)*n/(lam*evaluate(a))-1
        # Conservative pi > 3 bound, using zeta(t) < 2 for t >= 2.
        bound = 5*(lam/6)**n
        assert abs(relative) <= bound
        print(f"n={n} digits={ctx.prec} a1/(lambda/n)-1={relative:.12E} "
              f"conservative_bound={bound:.12E}")


if __name__ == "__main__":
    tables, euler = refined(8)
    for n in range(2, 9):
        check(n, tables, euler)
    for n in [2, 3, 5, 6, 50, 500]:
        ratio(n)
