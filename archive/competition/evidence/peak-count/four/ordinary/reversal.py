"""Independent +++- and ++-0 horizontal-charge verification."""
from collections import Counter
from itertools import product
import gzip
import json
from math import prod
from pathlib import Path


def table(index, data):
    signs = "++-0" if index == 0 else "+++-"
    center = 4 if index == 0 else 3
    words = ["".join(cells) for cells in product(*(list("PMQ") if s == "0" else list("HEDL")
                                                  for s in signs))]
    size = {w: prod(3 if c in "HE" else 1 if c in "DL" else 4 if c == "M" else 2
                    for c in w) for w in words}
    rank = {w: sum(1+(-1 if s == "-" else 1)*(-1 if c in "HP" else 1 if c in "LQ" else 0)
                   for c, s in zip(w, signs)) for w in words}
    assert sum(size[w] for w in words if rank[w] == center) == (1160 if index == 0 else 1144)
    heads, tails = Counter(), Counter()

    def order(i, x, y):
        if signs[i] == "-":
            x, y = y, x
        return x+y in ("HE", "HD", "EL", "PM", "MQ")

    def quality(w, pivot):
        terms = Counter()
        for j, (c, sign) in enumerate(zip(w, signs)):
            if j == pivot:
                continue
            s = -1 if sign == "-" else 1
            if c in "HE":
                terms["v"+str(j)] -= s
            if c == "E":
                terms["u"+str(j)] += s
            if c == "L":
                terms["s"+str(j)] += s
            if c in "MQ":
                terms["d"] += 1
            if c == "Q":
                terms["e"] += 1
        return terms

    def add(a, b, amount, comparisons):
        assert rank[a] == rank[b] == center
        tails[a] += amount
        heads[b] += amount
        for pivot, plus, minus in comparisons:
            assert order(pivot, a[pivot], b[pivot])
            exterior = quality(b, pivot)
            exterior.subtract(quality(a, pivot))
            exterior.subtract(plus)
            exterior.update(minus)
            assert all(v == 0 for v in exterior.values())

    if index == 0:
        for j in range(2):
            high = ("LH" if j == 0 else "HL")+"EM"
            for terminal, amount, pivot, threshold in (("HP", 18, 3, "u2"), ("LQ", 6, 2, "e")):
                low = ("DE" if j == 0 else "ED")+terminal
                add(low, high, amount, [(pivot, [f"s{j}"], [f"u{1-j}", threshold])])
        add("EEEM", "HHHQ", 54, [(2, ["e"], ["u0", "u1"]), (3, ["u2"], ["u0", "u1"])])
    else:
        for i in range(3):
            if index > 1 and index-2 != i:
                continue
            target = "".join("L" if j == i else "H" for j in range(3))+"E"
            source = "".join("D" if j == i else "E" for j in range(3))+"L"
            others = [f"u{j}" for j in range(3) if j != i]
            add(source, target, 9, [(3, [f"s{i}"], others)])
            if index > 1:
                add("EEEL", target, 18, [(3, [f"s{i}", f"v{i}"], others+[f"u{i}"])])
    assert heads.keys().isdisjoint(tails.keys())
    assert all(heads[w]+tails[w] <= size[w] for w in words)
    assert len(data) == 2
    for start, rows, blocked in zip((center-1, center+1), data, (heads, tails)):
        counter = Counter()
        for src, dst, n in rows:
            assert type(n) is int and n > 0
            a, b = ("".join(("HEDL" if s != "0" else "PMQ")[int(x)] for x, s in zip(w, signs))
                    for w in (src, dst))
            assert rank[a] == start and rank[b] == center
            differences = [(i, x, y) for i, (x, y) in enumerate(zip(a, b)) if x != y]
            assert len(differences) == 1
            i, x, y = differences[0]
            assert order(i, x, y) if start < center else order(i, y, x)
            counter[a] += n
            counter[b] += n
        assert all(counter[w]+blocked[w] <= size[w] for w in words)
        assert all(counter[w] == size[w] for w in words if rank[w] == start)
    print(signs, "index", index, "reserved", sum(heads.values()), "entries", sum(map(len, data)))


if __name__ == "__main__":
    tables = json.loads(gzip.decompress(Path(__file__).with_name("reversal.json.gz").read_bytes()))
    assert len(tables) == 5
    for i, t in enumerate(tables):
        table(i, t)
    assert min(8*m+6*r for m, r in enumerate((6, 3, 2, 0, 0, 0, 0))) == 24
    print("++-0 upper", 1160-24, "+++- upper", 1144-4*9//3)
