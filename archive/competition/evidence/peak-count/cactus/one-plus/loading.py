"""Load prescribed features at physical task boundaries. No selection of a route."""
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import combinations, product
from math import comb
import json


def slots(words):
    counts = Counter(words)
    active = sorted(i for i, n in counts.items() if n > 1)
    relabel = {v: i for i, v in enumerate(active)}
    labels = [relabel.get(w, -i-1) for i, w in enumerate(words)]
    seq = list(range(len(labels)))
    alt = seq[:]
    for i in range(len(active)):
        members = [p for p, k in enumerate(labels) if k == i]
        for a, b in zip(members, members[1:] + members[:1]):
            alt[a] = b
    edges = set()
    boundary = {}
    for j, (x, y) in enumerate(zip(labels, labels[1:])):
        if x != y:
            assert (x, y) not in boundary
            boundary[x, y] = j
            if min(x, y) >= 0:
                edges.add(tuple(sorted((x, y))))
    return labels, seq, alt, len(active), boundary, edges


def build(words, prescribed, matching, tri, counts):
    labels, seq, alt, k, boundary, edges = slots(words)
    assert prescribed <= edges and set(matching) <= prescribed
    n = len(labels)
    assert 2 <= k <= 250 and n <= 500
    nontrivial = {(0, 1), (0, 2), (1, 2)} if tri else set()
    assert nontrivial <= prescribed
    unaries = set(range(k)) - {v for pair in matching for v in pair} - ({0, 1, 2} if tri else set())
    table = {}
    used = {}

    def insert(pos, fun, secondary=False):
        x, y = labels[pos:pos+2]
        assert x != y
        for i, j in product(range(2 if x >= 0 else 1), range(2 if y >= 0 else 1)):
            key = (alt[pos] if i else seq[pos], alt[pos+1] if j else seq[pos+1])
            assert used.setdefault(key, pos) == pos
            if secondary and table.get(key, 0):
                counts["overlays"] += 1
            table[key] = table.get(key, 0) + fun(i, j)

    for x in sorted(unaries):
        places = [pos for (l, _), pos in boundary.items() if l == x]
        if places:
            insert(min(places), lambda i, j: i * (496 if tri else 400))
        else:
            ids = [pos for pos, v in enumerate(labels) if v == x]
            assert ids == list(range(ids[0], n))
            before = set(zip(ids, ids[1:]))
            other = [alt[j] for j in ids]
            edge = min(set(zip(other, other[1:])) - before)
            assert edge not in table
            table[edge] = 496 if tri else 400
            counts["inside_terminal"] += 1
    for a, b in sorted(prescribed):
        pos = boundary.get((a, b), boundary.get((b, a)))
        if (a, b) in nontrivial:
            insert(pos, lambda i, j: 124 if not (i or j) else 372 if i and j else 0)
        elif (a, b) in matching:
            insert(pos, lambda i, j: (i ^ j) * (496 if tri else 400))
        else:
            insert(pos, lambda i, j: i ^ j, True)
    assert all(i != j and 0 <= value <= 500 for (i, j), value in table.items())
    extras = len(prescribed) - len(matching) - len(nontrivial)
    dim = k - len(matching) - (3 if tri else 0)
    if tri:
        assert dim % 2 and extras <= 246
        base = 250000 - 248 * (dim + 1) - extras // 2
    else:
        base = 250000 - 400 * (dim // 2) - extras // 2
    scores, readings, target = [], [], []
    cache = {}
    for mask in range(1 << k):
        bit = [mask >> i & 1 for i in range(k)]
        order = [alt[j] if x >= 0 and bit[x] else j for j, x in enumerate(labels)]
        assert sorted(order) == seq
        gain = sum(table.get(e, 0) for e in zip(order, order[1:]))
        expected = sum(bit[i] ^ bit[j] for i, j in matching) + sum(bit[i] for i in unaries)
        weak = sum(bit[i] ^ bit[j] for i, j in prescribed - set(matching) - nontrivial)
        if tri:
            d = sum(bit[:3])
            f = d * (d - 2)
            assert gain == 496 * expected + 248 * f + 372 + weak
            selected = 2 * expected + f in (dim-1, dim)
        else:
            assert gain == 400 * expected + weak
            selected = expected == dim // 2
        if gain not in cache:
            with localcontext() as ctx:
                ctx.prec = 70
                score = 100 * D(base + gain) / (base + 100000*(n-1))
                score *= (-D(1) - D(gain) / 250000).exp()
                cache[gain] = score.quantize(D("0.0000000001"))
        scores.append(cache[gain])
        readings.append(gain)
        if selected:
            target.append(mask)
    for i, j in combinations(range(k), 2):
        delta = readings[0] - readings[1 << i] - readings[1 << j] + readings[(1 << i) + (1 << j)]
        assert bool(delta) == ((i, j) in prescribed)
    peaks = [x for x, val in enumerate(scores) if all(val > scores[x ^ (1 << i)] for i in range(k))]
    assert peaks == target
    counts["physical_assignments"] += 1
    counts["orders"] += len(scores)
    counts["multislot_words"] += any(labels.count(i) >= 3 for i in range(k))
    counts["fixed_slot_words"] += min(labels) < 0
    counts["parallel_words"] += any((j, i) in boundary for i, j in boundary)
    return len(peaks), base, table


def restricted_words(n, w=()):
    if len(w) == n:
        yield w
    else:
        for x in range(max(w, default=-1)+2):
            if x in w and any(v in w[:w.index(x)] for v in w[w.index(x)+1:]):
                continue
            yield from restricted_words(n, w + (x,))


def token(x):
    return f"{x//1000}.{x%1000:03d}"


def raw(words, base, table):
    labels, seq, _, _, _, _ = slots(words)
    n = len(labels)
    rows = [f"{n} 1 {n}"]
    for i in seq:
        rows.append(f"{token(min(100000, max(0, base - 100000*i)))} 0 1 1")
    for scale in (1, 2):
        for i in seq:
            rows.append(" ".join(token(scale * table.get((i, j), 0)) for j in seq))
    rows.append("0")
    rows.extend(f"{labels.index(i)+1} {n-labels[::-1].index(i)}" for i in labels)
    return "\n".join(rows) + "\n"


def rank_checks():
    for b in range(1, 248, 2):
        s = b // 2
        def c(i):
            return comb(b, i) if 0 <= i <= b else 0
        poly = [3*c(i) + 3*c(i-1) + c(i-2) for i in range(b+3)]
        assert max(poly) == 6*c(s) + c(s-1)
        assert [i for i, v in enumerate(poly) if v == max(poly)] == [s+1]
        assert 2*comb(b+2, s+1) < 7*c(s)+c(s-1)
    with localcontext() as ctx:
        ctx.prec = 60
        gap = D(".249")**2/(2*D("250.249")**2) - D(".247")**2/(2*D("249.753")**2)
        minimum = 100 * D(249) * (-D(2)).exp() / 50150 * (1-(-gap).exp())
        assert minimum > D("0.0000000001")
        return str(minimum)


def produce():
    counts, samples, files = Counter(), [], {}
    for n in range(4, 9):
        for word in restricted_words(n):
            labels, _, _, k, _, edges = slots(word)
            if k < 2:
                continue
            counts["different_words"] += 1
            pairs = [(i, j) for i, j in sorted(edges) if i % 2 == 0 and j == i+1]
            for selected in [()] + ([tuple(pairs)] if pairs else []):
                build(word, edges, selected, False, counts)
    triangle = {(0, 1), (0, 2), (1, 2)}
    for n in range(1, 9):
        for link in ("empty", "path", "pairs"):
            matching = [] if link == "empty" else [(3+i, 4+i) for i in range(0, n-1, 2)]
            b = n - len(matching)
            if b % 2 == 0:
                continue
            graph = triangle | (set(matching) if link != "path"
                                else {(3+i, 4+i) for i in range(n-1)})
            word = (0, 1, 1, 2, 2, 0) + tuple(3+i//2 for i in range(2*n))
            p, base, table = build(word, graph, matching, True, counts)
            assert p == (1 << len(matching)) * (7 * comb(b, b//2) + (comb(b, b//2-1) if b > 1 else 0))
            samples.append(dict(n=n, b=b, rest=link, peaks=p))
            if (n, link) in ((1, "empty"), (3, "empty"), (5, "path")):
                files[f"{link}{n}.in"] = raw(word, base, table)
    files["physical.json"] = json.dumps(dict(counts=counts, examples=samples, minimum=rank_checks()),
                                        sort_keys=True, indent=2) + "\n"
    return files


if __name__ == "__main__":
    print(produce()["physical.json"], end="")
