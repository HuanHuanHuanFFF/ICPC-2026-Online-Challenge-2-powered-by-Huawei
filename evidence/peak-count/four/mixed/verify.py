"""Independent integer replay of the ++-- transports and 4 x 3 strict-sum contradictions."""
from collections import Counter
import gzip
from itertools import product, combinations_with_replacement, permutations
import json
from math import prod
from pathlib import Path


def check_transport(data):
    # Reconstruct the four actual central neighborhoods from base-four cell labels.
    labels = "HEDL"
    words = ["".join(p) for p in product(labels, repeat=4)]
    size = {w: prod(3 if c in "HE" else 1 for c in w) for w in words}
    level = {w: 4+sum(((-1 if c == "H" else 1 if c == "L" else 0)
                       * (1 if i < 2 else -1)) for i, c in enumerate(w)) for w in words}
    assert sum(size[w] for w in words if level[w] == 4) == 1206
    used = set()
    for i in range(4):
        for j in range(4):
            if i//2 == j//2:
                continue
            a = [""]*4
            a[i], a[i ^ 1], a[j], a[j ^ 1] = "D", "E", "L", "H"
            a = "".join(a)
            b = ["E"]*4
            b[i], b[i ^ 1] = "L", "H"
            b = "".join(b)
            assert size[a] == 9 and size[b] == 27
            assert level[a] == level[b] == 4
            used.update([a, b])
    assert len(used) == 12
    # For the general case this certificate erases even the unused DD subcells.
    cost = [{w: size[w] for w in words if level[w] == 4 and w.count("L") == 1},
            {"HEEH": 81, "EHHE": 81, "DELH": 9, "LHEE": 9}]
    assert sum(cost[0].values()) == 192 and used <= cost[0].keys()
    assert sum(cost[1].values()) == 180
    assert len(data) == 4
    for n, rows in enumerate(data):
        start = 3 if n%2 == 0 else 5
        marked = cost[n//2]
        count = Counter()
        for i, j, amount in rows:
            assert 0 <= i < 256 and 0 <= j < 256 and type(amount) == int and amount > 0
            source, dest = words[i], words[j]
            assert level[source] == start and level[dest] == 4
            diffs = [set((a, b)) for a, b in zip(source, dest) if a != b]
            assert len(diffs) == 1 and diffs[0] in (set("HE"), set("HD"), set("EL"))
            count[source] += amount
            count[dest] += amount
        assert all(count[w] == size[w] for w in words if level[w] == start)
        assert all(count[w]+marked.get(w, 0) <= size[w] for w in words)
        assert sum(count.values()) == 2*928
    print("adjacent levels", len(data), "entries", sum(map(len, data)), "incoming each", 928)


def row(indices, omitted=None):
    return [3*indices+j for j in range(3) if j != omitted]


def conditions(pattern, pairing=(0, 1, 2, 3), shift=0):
    # Tuples contain the list of positive variables on each side and the strict flag.
    groups = [pairing[:2], pairing[2:]]
    for high, low in groups:
        yield row(high), row(low), False
    for i, grades in enumerate(pattern):
        if not grades:
            continue
        index = (i, (i+shift) % 3)
        for which, (high, low) in enumerate(groups):
            grade = grades[which]
            other = [3*j+index[1-which] for j in groups[1-which]]
            for j in (high, low):
                yield other, [3*j+index[which]], True
            if grade == 0:
                yield other, row(high), True
            if grade == 2 or grade == 3:
                yield other, row(low), True
            if grade == 2 or grade == 4:
                yield other, row(high, index[which]), True
                yield other, row(low, index[which]), True


def check_proof(proof, extra):
    terms = [([j], [], True) for j in range(12)] + extra
    net = [0]*12
    strict = False
    for j, multiplicity in proof:
        assert 0 <= j < len(terms)
        assert type(multiplicity) == int and multiplicity > 0
        left, right, open_side = terms[j]
        strict |= open_side
        for t in left:
            net[t] += multiplicity
        for t in right:
            net[t] -= multiplicity
    assert strict and net == [0]*12


def value(pattern):
    return sum((v[0]+v[1] if v else 10) for v in pattern)


def check_comparisons(data):
    letters = [(u, v) for u in (0, 2, 3, 4, 5) for v in (0, 2, 3, 4, 5) if u+v < 10]
    letters.append(())
    it = iter(data)
    kept = []
    counts = Counter()
    for p in combinations_with_replacement(letters, 3):
        if value(p) > 16:
            continue
        proof = next(it)
        counts["profiles"] += 1
        if proof is None:
            assert value(p) >= 14
            kept.append(p)
        else:
            check_proof(proof, list(conditions(p)))
    print("classified", counts["profiles"], "kept by cost", sorted(Counter(map(value, kept)).items()))
    for p in kept:
        if value(p) > 15:
            continue
        for q in kept:
            if value(p) == 15 and (value(q) > 15 or p == q and p[0] == p[1] == p[2]):
                continue
            for order in sorted(set(permutations(q))):
                for shift in (1, 2):
                    check_proof(next(it), list(conditions(p))+list(conditions(order, shift=shift)))
                    counts["shifts"] += 1
    for p in kept:
        if value(p) != 15 or not (p[0] == p[1] == p[2]):
            continue
        for q in kept:
            for neighbor in (2, 3):
                for a in ((0, neighbor), (neighbor, 0)):
                    for b in ((1, 5-neighbor), (5-neighbor, 1)):
                        check_proof(next(it), list(conditions(p))+list(conditions(q, a+b)))
                        counts["other pairing"] += 1
    assert next(it, "end") == "end"
    print("shift contradictions", counts["shifts"], "other pairing", counts["other pairing"])
    print("strict integer contradictions", len(data)-len(kept))


def test_prediction():
    # A failed pointwise prediction. Every entry here is a positive integer.
    values = ((13, 21, 2), (30, 2, 2), (19, 20, 2), (19, 18, 2))

    def column(x):
        if max(x[:2]) >= sum(x[2:]) or max(x[2:]) >= sum(x[:2]):
            return 10
        units = 0
        for pair in ((0, 1), (2, 3)):
            target = sum(x)-sum(x[j] for j in pair)
            units += 2*sum(sum(values[j]) >= target for j in pair)
            units += any(sum(values[j])-x[j] >= target for j in pair)
        return units

    first = [column(x) for x in zip(*values)]
    assert sum(first) == 14
    all_draws = [column(x) for x in product(*values)]
    print("counterexample coupled", first, "independent cost numerator", sum(all_draws), "of", len(all_draws))


if __name__ == "__main__":
    payload = Path(__file__).with_name("transport.json.gz")
    flows, proofs = json.loads(gzip.decompress(payload.read_bytes()))
    check_transport(flows)
    check_comparisons(proofs)
    test_prediction()
    assert 14*2 + 2*(17*2-1) >= 3*31
    assert 15*2 + 2*(16*2) >= 3*31
    print("++-- upper", (1206*2 - 31*3)//2)
