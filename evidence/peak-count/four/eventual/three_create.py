"""Optional exact transports for the fixed three-special-block profiles."""
from itertools import product, permutations
from math import comb
from pathlib import Path
import gzip
import json
import sys
import networkx as nx
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from ranks import cover


def poly(factors):
    v = [1]
    for a, b in factors:
        v = [a*x+b*y for x, y in zip(v+[0], [0]+v)]
    return v


def coefficients(mixed):
    n = 4 if mixed else 5
    degree = 5 if mixed else 6
    steps = [[(n-i, 1) for i in range(j)]+[(n+i, 1) for i in range(j+1, degree+1)]
             for j in range(degree+1)]
    if mixed:
        mass = []
        for p in steps:
            values = [poly(p+[(n+1, 1), (n+2, 1)]), poly(p+[(n, 1), (n+2, 1)]),
                      poly(p+[(n, 1), (n-1, 1)])]
            mass.append([100*(8*a+52*b+18*c) for a, b, c in zip(*values)])
        extra = [40, 32, -32, -32, -8]
        factors = [[(n+1, 1), (n+2, 1)], [(n, 1), (n+2, 1)], [(n, 1), (n-1, 1)]]
        ratio = 101
    else:
        mass = [poly(p+[(70*(84*n+58), 70*84)]) for p in steps]
        extra = [52, 36, -48, -38, -4, 2]
        factors = [[(n+1, 1)], [(n, 1)]]
        ratio = 71
    for extra_terms in factors:
        q = [poly(p+extra_terms) for p in steps]
        mass.append([ratio*sum(x*y for x, y in zip(row, extra)) for row in zip(*q)])
    return list(zip(*mass))


def arrays(mixed):
    if mixed:
        seq = [comb(6, 3+j) for j in range(6)]
        yield seq+seq[:3]
    else:
        for r in range(1, 5):
            seq = [comb(2*r, r+j) for j in range(7)]
            gap = sum(u*v for u, v in zip(seq, [52, 36, -48, -38, -4, 2]))
            scale = 70*(58*seq[0]+26*seq[1])
            yield [v*scale for v in seq]+[71*gap*x for x in seq[:2]]
    yield from coefficients(mixed)


def marked(mixed, witness):
    first = witness < 0
    for h in (0, 1):
        for i, j, k in permutations(range(3)):
            def term(key):
                word = [0, 0, 0, h+int(key[-1])]
                for pos, a in zip((i, j, k), key):
                    word[pos] = int(a)
                if mixed:
                    word[2] ^= 1
                return "".join(map(str, word))
            neg = mixed and i == 2
            if mixed:
                b = (9 if first else 6) if h == 1 else 0
                c = (18 if first else 6) if h == 1 else 0
            else:
                b = (14 if first else 9) if h == 0 else 0
                c = (18 if first else 9) if h == 0 else 0
            if b:
                yield term("2011"), term("3100"), b
            if j > k:
                continue
            yield term("2110"), term("3001"), 18
            if mixed and not neg:
                # The two-row lemma uses the UPPER ordinary step throughout.
                # If this C comparison shares the exceptional D arc, reserve
                # another six in the lower-step copy of D instead.
                if i == witness and h == 0:
                    yield term("0110"), term("1001"), 6
                if i != witness and h == 1:
                    yield term("0110"), term("1001"), c
            elif c:
                if neg:
                    yield term("2110"), term("0001"), c
                else:
                    yield term("1110"), term("3001"), c
            if i == witness and h == 1:
                yield term("0110"), term("1001"), 54


def shipment(profile, center, masses, amounts, horizontal, side):
    w, level, arcs = profile
    words = sorted(w)
    n = len(words)
    index = {word: j for j, word in enumerate(words)}
    left = [w[v]*masses[abs(center+side-level[v])] for v in words]
    right = [w[v]*masses[abs(center-level[v])] for v in words]
    for a, b, value in horizontal:
        pos = b if side < 0 else a
        assert level[a] == level[b]
        right[index[pos]] -= value*amounts[abs(center-level[pos])]
    assert min(left+right) >= 0
    net = nx.DiGraph()
    target = sum(left)
    for j, (a, b) in enumerate(zip(left, right)):
        net.add_edge(2*n, j, capacity=a)
        net.add_edge(n+j, 2*n+1, capacity=b)
        net.add_edge(j, n+j, capacity=target)
    for x, y in arcs:
        if side > 0:
            x, y = y, x
        net.add_edge(index[x], n+index[y], capacity=target)
    total, table = nx.maximum_flow(net, 2*n, 2*n+1)
    assert total == target
    return [[i, j-n, t] for i in range(n) for j, t in table[i].items() if n <= j < 2*n and t]


def lift(g, mask):
    for index, (s, t, reverse) in enumerate(((1, 0, False), (1, 0, True), (0, 0, False), (1, 1, False))):
        def word(first, u, v):
            return first+(f"{v}{u}" if reverse else f"{u}{v}")
        p, q = 1-t, 1-s
        edges = [(word("10", s, t), word("01", s+1, t+1)),
                 (word("13", s+1, p), word("02", s, p+1)),
                 (word("20", q, t+1), word("31", q+1, t))]
        for kind, (u, v) in enumerate(edges):
            if (kind == 0) != bool(mask >> index & 1):
                continue
            if g == 5 and index >= 2:
                suffix = "3" if kind == 1 or kind == 0 and index == 2 else "0"
                if index == 3 and kind == 1:
                    yield u+suffix, v+suffix, 12
                    yield u[:2]+u[:1:-1]+suffix, v[:2]+v[:1:-1]+suffix, 12
                else:
                    yield u+suffix, v+suffix, (3 if kind == 0 else 1)*(12 if index == 2 else 24)
            else:
                value = (3 if kind == 0 else 1)*(24 if index < 2 else 12)
                low_mass = index >= 2 and (kind == 2 or index == 3 and kind == 0)
                for j, wt in enumerate([1 if low_mass else 3, 3, 1, 1]):
                    yield u+str(j), v+str(j), value*wt


if __name__ == "__main__":
    path = Path(__file__).with_name("three.json.gz")
    if path.exists():
        raise SystemExit("certificate already present")
    out = []
    for mixed in (False, True):
        p = cover("++-0" if mixed else "+++0")
        d = 6 if mixed else 7
        for v, witness, side in product(arrays(mixed), range(-1, 3), (-1, 1)):
            out.append(shipment(p, 4 if mixed else 3, v[:d], v[d:], marked(mixed, witness), side))
    p = cover("+-00+")
    for g, mask, side in product((5, 6), range(16), (-1, 1)):
        masses = [comb(2*g-10, g-5+j) for j in range(7)]
        out.append(shipment(p, 5, masses, masses, lift(g, mask), side))
    print("tables", len(out), "entries", sum(map(len, out)))
    path.write_bytes(gzip.compress(json.dumps(out, separators=(",", ":")).encode("ascii"),
                                   compresslevel=9, mtime=0))
