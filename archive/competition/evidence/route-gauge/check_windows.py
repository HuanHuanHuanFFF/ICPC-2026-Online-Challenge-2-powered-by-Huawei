"""Direct row ranks of single-window domains and an integer seven-task witness."""
from dataclasses import replace
from itertools import combinations, permutations

from check_cases import base, check_input, direct, shift
from check_spaces import basis, rank


def insert(p, k):
    return p[:k]+(len(p),)+p[k:]


def rows(n, k):
    edges = list(permutations(range(n), 2))
    pairs = list(combinations(range(n), 2))
    for old in permutations(range(n-1)):
        p = insert(old, k)
        arcs = set(zip(p, p[1:]))
        yield ((1,) + tuple(int(e in arcs) for e in edges) +
               tuple(1 if p.index(i) < p.index(j) else -1 for i, j in pairs))


def fixed(N, k):
    pos = [i+int(i >= k) for i in range(N)]
    h = {int(pos[b]-pos[a] == 1)+int(pos[c]-pos[b] == 1)
         for a, b, c in combinations(range(N), 3)}
    cir = (N-1)*(N-2)//2 if len(h) > 1 else 0
    interiors = [i for i in range(N) if i not in {0, k-1, k, N-1}]
    affine = 0
    if len(interiors) > 1:
        affine = 1 + int(len(interiors) >= 3 and min(interiors) < k <= max(interiors))
    return cir + (N-1)*affine


def predicted(n, lo, hi):
    if lo == hi:
        return fixed(n-1, lo)
    if n <= 3:
        return 0
    if (lo, hi) in ((0, 1), (n-2, n-1)):
        return (n-1)*(n-2)//2
    if (n, lo, hi) == (4, 1, 2):
        return 1
    return n*(n-1)//2


def check_position_ranks(n):
    use = list(range(n)) if n < 8 else [3, 4]
    groups = {k: basis(rows(n, k)) for k in use}
    count = 0
    for lo in use:
        line = []
        for hi in use:
            if lo > hi:
                continue
            bs = basis(r for k in range(lo, hi+1) for r in groups[k])
            adj = rank(r[:1+n*(n-1)] for r in bs)
            seen = len(bs)-adj
            assert seen == predicted(n, lo, hi), (n, lo, hi, seen)
            line.append(f"{lo+1}-{hi+1}={adj}+{seen}")
            count += 1
        print(f"n={n}", *line)
    return count


def seven():
    n, a, z = 7, 0, 6
    x = replace(base(n, 1000), p=(4,)*n, O=(1,)+(0,)*6, q=(5,)+(1,)*6)

    def risk(i, j):
        return -int(i == a) + int(j == a) - int((i, j) == (z, a)) + int((i, j) == (a, z))

    y = replace(x, p=(5,)*6+(1,), q=(1,)*7, R=shift(x, risk))
    check_input(x)
    check_input(y)
    for k in (3, 2):
        differences = set()
        moved = count = 0
        for old in permutations(range(6)):
            p = insert(old, k)
            X, T, C = direct(x, p)
            Y, U, E = direct(y, p)
            assert X == Y > 0 and C <= x.B and E <= y.B and p[k] == z
            count += 1
            moved += int(C != E)
            differences.add((U-T)*500000)
        assert (k == 3) == (differences == {0})
        print(f"n=7 slot={k+1} paths={count} changed_cost={moved} scaled_dT={sorted(differences)}")


if __name__ == "__main__":
    assert __debug__
    print("lo-hi=adjacency rank with constant + extra pair rank")
    print("checked intervals", sum(check_position_ranks(n) for n in range(2, 9)))
    seven()
