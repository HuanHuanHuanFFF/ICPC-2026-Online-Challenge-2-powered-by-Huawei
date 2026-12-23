"""Independent integer checks for horizontal chains in the two indicated four-block profiles."""
from collections import Counter
import gzip
from itertools import product, combinations_with_replacement
import json
from math import prod
from pathlib import Path


def triples():
    # A Ferrers row length gives the number of strict failures for that choice of short step.
    shapes = [r[::-1] for r in combinations_with_replacement(range(4), 3) if sum(r) != 0]
    counts = Counter()
    for shape in product(shapes, repeat=3):
        if sum(map(sum, shape)) < 15:
            continue
        failed = [[{((i+1) % 3, a), ((i+2) % 3, b)}
                   for a in range(3) for b in range(r[a])] for i, r in enumerate(shape)]
        if any(len(x | y | z) == 6 for x, y, z in product(*failed)):
            counts[3] += 1
            continue
        proved = False
        for i in range(3):
            for edges in product(*failed, failed[i]):
                left = Counter(v for e in edges for v in e)
                if all(left[j, t] <= 1+(i == j) for j, t in product(range(3), repeat=2)):
                    proved = True
                    break
            if proved:
                break
        assert proved
        counts[4] += 1
    print("three nonempty excessive failure tables", dict(sorted(counts.items())))


def two_rows():
    # p,q count successes of the two single-row tests. r counts successes of x+y<=d.
    seen = 0
    for lengths in combinations_with_replacement(range(4), 3):
        r = 9-sum(lengths)
        for p, q in product(range(4), repeat=2):
            m = p+q
            if m == 0 and r < 6 or m == 1 and r < 3 or m == 2 and r < 2:
                continue
            seen += 1
            assert r+m >= 3 and 2*r+3*m >= 9 and r+3*m >= 6
    print("two-row numerical consequences", seen)


def horizontal(typ, exceptional):
    if typ == "+++0":
        for i in range(3):
            def word(first, other, ordinary):
                return "".join(first if t == i else other for t in range(3))+ordinary
            j, k = [a for a in range(3) if a != i]
            yield word("D", "E", "P"), word("L", "H", "M"), 18, [(3, [f"s{i}"], [f"u{j}", f"u{k}"])]
            yield word("E", "E", "P"), word("L", "H", "M"), (18 if exceptional < 0 else 6), [
                (i, ["d3"], [f"u{j}", f"u{k}"])]
            if exceptional == i:
                yield word("H", "E", "M"), word("E", "H", "Q"), 54, [
                    (3, [f"u{i}"], [f"u{j}", f"u{k}"])]
            for pivot, third in ((j, k), (k, j)):
                a, b = list("EEEM"), list("HHHP")
                a[i], b[i] = "D", "L"
                a[pivot], b[pivot] = "H", "E"
                yield "".join(a), "".join(b), (9 if exceptional < 0 else 6), [
                    (pivot, [f"s{i}"], [f"u{third}", "d3"])]
    else:
        for i, j in ((2, 3), (3, 2)):
            def cells(pair, x, y):
                return pair+(x+y if i == 2 else y+x)
            yield cells("EH", "M", "P"), cells("HE", "Q", "M"), 72, [
                (j, [f"e{i}"], ["u0", "u1"]), (i, [f"d{j}"], ["u0", "u1"])]
            yield cells("EL", "Q", "M"), cells("HD", "M", "Q"), 24, [
                (j, ["s1"], ["u0", f"e{i}"])]
            yield cells("DH", "P", "M"), cells("LE", "M", "P"), 24, [
                (i, ["s0"], ["u1", f"d{j}"])]


def check(typ, exceptional, transport):
    alphabet = ["PMQ" if t == "0" else "HEDL" for t in typ]
    states = ["".join(row) for row in product(*alphabet)]
    rank, weight = {}, {}
    relation = []
    for letters, sign in zip(alphabet, typ):
        moves = ("PM", "MQ", "PQ") if sign == "0" else ("HE", "HD", "EL", "HL")
        relation.append(set((x, y) if sign != "-" else (y, x) for x, y in moves))
    for w in states:
        rank[w] = sum(((-1 if t == "-" else 1) *
                       (-1 if x in "HP" else 1 if x in "LQ" else 0))+1 for x, t in zip(w, typ))
        weight[w] = prod(3 if x in "HE" else 1 if x in "DL" else 4 if x == "M" else 2 for x in w)
    peak = 3 if typ == "+++0" else 4
    assert sum(weight[w] for w in states if rank[w] == peak) == (1172 if peak == 3 else 1160)

    def compare(a, b):
        return all(x == y or (x, y) in r for x, y, r in zip(a, b, relation))

    def coefficients(w, pivot):
        ans = Counter()
        for i, (letter, sign) in enumerate(zip(w, typ)):
            if i == pivot:
                continue
            p = -1 if sign == "-" else 1
            if letter in "HE":
                ans[f"v{i}"] -= p
            for cells, symbol in [("E", "u"), ("L", "s"), ("MQ", "d"), ("Q", "e")]:
                if letter in cells:
                    ans[symbol+str(i)] += p
        return ans

    heads, tails = Counter(), Counter()
    extensions = 0
    for a, b, units, pivots in horizontal(typ, exceptional):
        assert rank[a] == rank[b] == peak
        heads[b] += units
        tails[a] += units
        for pivot, plus, minus in pivots:
            assert (a[pivot], b[pivot]) in relation[pivot]
            outer = coefficients(b, pivot)
            outer.subtract(coefficients(a, pivot))
            outer.subtract(plus)
            outer.update(minus)
            assert all(v == 0 for v in outer.values())
            preds = [w for w in states if compare(w, a)]
            after = [w for w in states if compare(b, w)]
            for left, right in product(preds, after):
                assert (left[pivot], right[pivot]) in relation[pivot]
                extensions += 1
    assert heads.keys().isdisjoint(tails.keys())
    assert all(heads[w]+tails[w] <= weight[w] for w in states)
    assert len(transport) == 2
    for start, blocked, rows in zip((peak-1, peak+1), (heads, tails), transport):
        count = Counter()
        for x, y, n in rows:
            assert type(n) is int and n > 0
            x, y = ["".join(alphabet[i][int(c)] for i, c in enumerate(key)) for key in (x, y)]
            assert rank[x] == start and rank[y] == peak
            assert compare(x, y) if start < peak else compare(y, x)
            count[x] += n
            count[y] += n
        assert all(count[w] == weight[w] for w in states if rank[w] == start)
        assert all(count[w]+blocked[w] <= weight[w] for w in states)
    print(typ, exceptional, "reserved", sum(heads.values()), "ordered pivot extensions", extensions,
          "transport entries", sum(map(len, transport)))


if __name__ == "__main__":
    tables = json.loads(gzip.decompress(Path(__file__).with_name("transfers.json.gz").read_bytes()))
    assert len(tables) == 5
    for h in range(4):
        check("+++0", h-1, tables[h])
    check("+-00", -1, tables[-1])
    two_rows()
    triples()
    print("+++0 upper", 1172 - min(2*13+27, 54))
    print("+-00 upper", 1160 - 2*24)
