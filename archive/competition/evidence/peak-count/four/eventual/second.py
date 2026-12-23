"""Local closure, two-group variance, and non-leading orientation counts."""
from fractions import Fraction as F
from itertools import product, combinations, permutations
from math import comb


z = [(0, -1, 0, 1)[v.bit_count()] for v in range(8)]
f = [(0, -1, 0, 3)[v.bit_count()] for v in range(8)]
edges = {(v, w) for v, w in product(range(8), repeat=2)
         if (v ^ w).bit_count() == 1 and z[v] < z[w]}
reach = edges | {(v, v) for v in range(8)}
for _ in range(8):
    reach |= {(x, z0) for x, y in reach for u, z0 in reach if y == u}
H = {v for v in range(8) if z[v] == -1}
M = {v for v in range(8) if z[v] == 0}
L = {7}
P = H | L


def closures():
    up = [{u for x, u in reach if x == v} for v in range(8)]
    down = [{x for x, u in reach if u == v} for v in range(8)]
    ideals = 0
    for code in range(256):
        U = {i for i in range(8) if code >> i & 1}
        if any(not down[v] <= U for v in U):
            continue
        ideals += 1
        h = len(U & H)
        deficit = -sum(4*z[v]+1 for v in U)
        assert deficit >= 0
        if h >= 2 and 7 not in U:
            assert deficit >= 5
        if 7 in U:
            assert len(U) >= 7
        assert 3*len(M-U) >= 4*len(H-U)
    for a, b in combinations(product(H, H), 2):
        first = set(product(up[a[0]], up[a[1]]))
        second = set(product(up[b[0]], up[b[1]]))
        assert len(first | second) >= 35
    for p in range(1, 5):
        for U in combinations(M, p):
            closure = set.union(*(down[v] for v in U))
            assert len(closure) >= (0, 3, 5, 6, 7)[p]
            assert len(closure & H) >= (2 if p == 1 else 3)
    print("directed edges", len(edges), "one-factor ideals", ideals, "two HH closures >=35")


def marked_counts():
    cases = []
    for t, s, e in product(range(1, 4), range(1, 5), range(5)):
        for h in range(max(t, s), t*s+1):
            p = max(6 if t == 1 else 8, 3*e)
            r = 2 if s == 1 else 3
            cells = h+e+p+s+r+2*t+3*s
            if cells > 32:
                continue
            contribution = p+s+2*r-h-e
            assert contribution >= 8
            cases.append((cells, contribution))
    assert min(t for t, _ in cases) >= 15
    gain = F(1679, 4096)
    assert F(15*49, 4096)+F(16, 64) > gain
    assert F(21*43, 4096)+F(25, 128) > gain
    for m in range(25):
        assert F(8+m, 64)*(1-F(8+m, 64))+F(2, 64)*(10-F(5*m, 28)) >= F(27, 64)
    print("mixed support envelopes", len(cases), "lowest forced Z sum", min(u for _, u in cases))


def equality():
    rank = {}
    for x, y in product(range(8), repeat=2):
        a = z[x]-z[y]+int(x == 7 and y != 7)
        b = F(11*f[x]-9*f[y]+2, 17)
        assert abs(a-b) < F(1, 2)
        rank[x, y] = a
    for x, y in edges:
        for t in range(8):
            assert rank[x, t] < rank[y, t] and rank[t, x] > rank[t, y]
    avg = F(sum(rank.values()), 64)
    energy = F(sum(v*v for v in rank.values()), 64)
    assert energy == F(83, 64) and energy-avg*avg == F(5263, 4096)
    assert F(1, 4)+F(3*143, 8192)-F(19, 64) == F(45, 8192)
    print("mixed mean", avg, "mean square", energy, "centered variance", energy-avg*avg)


def central(n, j):
    return comb(2*n, n+abs(j))


def next_size(g):
    n = g-2
    B, D, E, G = (central(n, i) for i in range(4))
    return 2**g*central(g, 0)-2**n*(2*B+D-2*E-G)


def finite_counts():
    for g in range(2, 84):
        n = g-2
        target = 2**g*central(g, 0)
        total = 2**n*sum(comb(3, i)*central(n, z[j]+i-1)
                         for i, j in product(range(4), range(8)))
        assert total == next_size(g)
        simple = target-2**(g-1)*(central(g-1, 0)-central(g-1, 2))
        assert 2*(g+1)*(target-simple) == target
        assert 4*(g+1)*(target-total) == target
        lower = 2**n*(26*central(n, 0)+28*central(n, 1)+7*central(n, 2)+3*central(n, 3))
        assert (total > lower) == (g >= 16)
        if g in (2, 3, 4, 5, 83):
            print("g", g, "matching", target, "directional next formula", total,
                  "irregular ordinary only", simple, "two-special asymptotic formula", lower)


def shapes():
    extended = set()
    for a, b in permutations(range(8), 2):
        for zeros in combinations([i for i in range(8) if i not in (a, b)], 3):
            row = tuple(-1 if k == a else 2 if k == b else 0 if k in zeros else 1 for k in range(8))
            if any(row[u] == row[v] for u, v in edges):
                continue
            if not any((a ^ i).bit_count() == (i ^ j).bit_count() == (j ^ b).bit_count() == 1
                       for i in zeros for j in range(8) if row[j] == 1):
                continue
            alt = tuple((k ^ a).bit_count()-1 if k != b and k != a else row[k] for k in range(8))
            assert (a ^ b).bit_count() % 2 == 1
            assert all(row[k] == (0 if (k ^ a).bit_count() % 2 else 1)
                       for k in range(8) if k not in (a, b))
            if (a ^ b).bit_count() == 3:
                assert row == alt
            else:
                center = a ^ b
                for k in range(8):
                    t = int(bool((k ^ a) & center))
                    assert row[k] == t+sum(t ^ int(bool((k ^ a) & bit)) for bit in (1, 2, 4)
                                          if bit != center)-1
            extended.add(row)
    assert len(extended) == 32
    normal = []
    for bit, u, v in product((1, 2, 4), range(2), range(2)):
        normal.append(tuple(((x & (7 ^ bit)).bit_count() % 2 ^ u)+(int(bool(x & bit)) ^ v)-1
                            for x in range(8)))
    special = [tuple(z[x ^ shift] for x in range(8)) for shift in range(8)]
    found = set()
    for tables in product(special, extended, normal):
        for i, j, k in permutations(tables):
            masks = {a: sum(1 << n for n, val in enumerate(i) if val == a) for a in (-1, 0, 1, 2)}
            signature = sum(masks.get(-j[b]-k[c], 0) << (8*b+64*c)
                            for b, c in product(range(8), repeat=2))
            assert signature.bit_count() == next_size(3)
            found.add(signature)
    assert len(found) == 256*3*2*12 == 18432
    print("extended tables", len(extended), "distinct g=3 template sets", len(found))


if __name__ == "__main__":
    closures()
    marked_counts()
    equality()
    finite_counts()
    shapes()
