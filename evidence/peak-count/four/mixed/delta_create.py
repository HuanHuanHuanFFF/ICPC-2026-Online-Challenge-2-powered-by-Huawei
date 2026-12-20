"""Optional fixed-table construction for DELTA.md. Each mode writes a new local file once."""
import gzip
from itertools import product, combinations_with_replacement
import json
from pathlib import Path
import sys
from pair_create import atom, base, basis, orders, proof, shipment, strict, tests


start = Path(__file__).parent


def path(mode):
    return start / f"delta-{mode}.json.gz"


def score(profile):
    n, k, h = profile
    return 6*sum(n)+14*k+3*sum(h)


def stage():
    cases = []
    retained = [[] for _ in orders]
    limits = list(combinations_with_replacement(range(4), 2))
    for i, order in enumerate(orders):
        for k, (b, a), (d, c) in product(range(6), limits, limits):
            n = a, b, c, d
            if 6*sum(n)+14*k > 71:
                continue
            record = proof(base+tests(order, (n, k, None)))
            cases.append(record)
            if record:
                continue
            for h in product(range(1, 4), range(4)):
                profile = n, k, h
                if score(profile) > 74:
                    continue
                record = proof(base+tests(order, profile))
                cases.append(record)
                if record is None:
                    assert score(profile) >= 45
                    retained[i].append(profile)
        print(i, "profiles", len(retained[i]), "minimum", min(map(score, retained[i])))
    return [retained, cases]


def cut(t, a, b, g):
    if t < 4:
        order = a
    else:
        t -= 4
        order = b
    pair = 2 if t < 2 else 0
    return atom(order[t])[2-g] - basis[order[pair]] + basis[order[pair+1]] + strict


def joint(i, j):
    retained, _ = json.loads(gzip.decompress(path("stage").read_bytes()))
    tables = []
    for p, q in product(retained[i], retained[j]):
        total = score(p)+score(q)
        if total >= 120:
            continue
        order1, order2 = orders[i], orders[j]
        laws = base+tests(order1, p)+tests(order2, q, 8)
        checked = {}

        def verify(g):
            if total+3*sum(g) >= 120:
                return
            idx = sum(x << (2*t) for t, x in enumerate(g))
            if idx in checked:
                return
            active = [t for t in range(8) if g[t] < 3]
            certificate = proof(laws+[cut(t, order1, order2, g[t]) for t in active])
            assert certificate, (p, q, g)
            checked[idx] = certificate
            for position, _ in certificate:
                if position >= len(laws):
                    new = list(g)
                    new[active[position-len(laws)]] += 1
                    verify(tuple(new))

        verify((0,)*8)
        tables.append(list(checked.items()))
    print(i, j, "comparisons", len(tables), "contradictions", sum(map(len, tables)))
    return tables


def routes():
    standard = []
    for word in product("0123", repeat=4):
        if word.count("3") != 1 or word.index("3") < 2:
            continue
        if sum((0, 1, 1, 2)[int(x)] for x in word[:2]) != sum((0, 1, 1, 2)[int(x)] for x in word[2:]):
            continue
        standard.append(("".join(word), "".join(word[2:]+word[:2]), 3**sum(x in "01" for x in word)))
    core = [("0000", "1111"), ("0110", "1001"), ("0101", "1010")]
    choices = [[(*order, 81)] for pair in core for order in (pair, pair[::-1])]
    choices += [[(*p, 63), (*q, 63)] for p in (core[1], core[1][::-1]) for q in (core[2], core[2][::-1])]
    result = []
    for signs in product((1, -1), repeat=4):
        added = []
        for (i, j), sign in zip(product((0, 1), (2, 3)), signs):
            for x, y in (("0", "1"), ("1", "0")):
                left = "".join("2" if t in (i, j) else x for t in range(4))
                right = "".join("3" if t in (i, j) else y for t in range(4))
                if sign < 0:
                    left, right = right, left
                added.append((left, right, 5))
        for take in choices:
            result.append(shipment("++--", 4, standard+added+take))
    print("transport profiles", len(result))
    return result


if __name__ == "__main__":
    key = sys.argv[1]
    assert key in ("stage", "01", "02", "12", "routes")
    if path(key).exists():
        raise SystemExit("file already exists")
    if key == "stage":
        data = stage()
    elif key == "routes":
        data = routes()
    else:
        data = joint(int(key[0]), int(key[1]))
    path(key).write_bytes(gzip.compress(json.dumps(data, separators=(",", ":")).encode("ascii"),
                                        compresslevel=9, mtime=0))
