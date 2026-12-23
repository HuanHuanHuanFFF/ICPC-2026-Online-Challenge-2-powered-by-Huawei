"""Exact mixed four-block checks in the original 12 short lengths and paired sums."""
from collections import Counter
import gzip
from itertools import combinations, combinations_with_replacement, product
import json
from math import prod
from pathlib import Path


def check_routes(data):
    symbols = "HEDL"
    cells = ["".join(v) for v in product(symbols, repeat=4)]
    weight = {v: prod(3 if c in "HE" else 1 for c in v) for v in cells}
    rank = {v: sum((1+((-1 if c == "H" else 1 if c == "L" else 0)*(1 if i < 2 else -1)))
                   for i, c in enumerate(v)) for v in cells}
    horizontal = [("HHHH", "EEEE"), ("HEEH", "EHHE"), ("HEHE", "EHEH")]
    mismatch = [v for v in cells if v.count("L") == 1 and rank[v] == 4]
    assert len(mismatch) == 16 and sum(weight[v] for v in mismatch) == 192
    assert sum(weight[v] for v in cells if rank[v] == 4) == 1206
    for v in mismatch:
        assert (v[0] in "HL" and v[1] in "HL" and v[2] in "ED" and v[3] in "ED") or (
            v[2] in "HL" and v[3] in "HL" and v[0] in "ED" and v[1] in "ED")
    shares = Counter()
    # Multiplying all marker units by two avoids 9/2.
    for i, j in product(range(4), repeat=2):
        if i//2 == j//2:
            continue
        tail = [""]*4
        tail[i], tail[j], tail[i^1], tail[j^1] = "D", "L", "E", "H"
        top = ["E"]*4
        top[i], top[i^1] = "L", "H"
        shares["".join(tail)] += 18
        shares["".join(top)] += 18+9
    assert all(v in mismatch and units <= 2*weight[v] for v, units in shares.items())
    count = entries = 0
    for x, y in combinations(horizontal, 2):
        for a, b in product((x, x[::-1]), (y, y[::-1])):
            pair = data[count]
            count += 1
            assert len(pair) == 2
            for side, starts in enumerate((3, 5)):
                block = {a[1-side], b[1-side]}
                block.update(v for v in mismatch if v.index("L")//2 == side)
                used = Counter()
                for u, v, n in pair[side]:
                    assert type(n) is int and n > 0
                    low, high = ("".join(symbols[int(t)] for t in word) for word in (u, v))
                    assert rank[low] == starts and rank[high] == 4
                    diff = [{s, t} for s, t in zip(low, high) if s != t]
                    assert len(diff) == 1 and diff[0] in (set("HE"), set("HD"), set("EL"))
                    used[low] += n
                    used[high] += n
                    entries += 1
                assert all(used[v] == weight[v] for v in cells if rank[v] == starts)
                assert all(used[v] == 0 if v in block else used[v] <= weight[v] for v in cells)
    assert count == len(data) == 12
    print("core orientations", count, "transport entries", entries)


# A linear expression is a Counter on named variables. No floating point coefficients.
def total(*args):
    result = Counter()
    for arg in args:
        result.update(arg)
    return result


def subtract(a, *args):
    result = a.copy()
    for arg in args:
        result.subtract(arg)
    return result


def vector(name):
    return Counter({name: 1})


atoms = [[vector(f"short{i}:{j}") for j in range(3)] for i in range(4)]
sums = [total(*row) for row in atoms]
orders = [(0, 1, 2, 3), (0, 2, 1, 3), (0, 3, 1, 2)]


def decreasing(values):
    for i in range(len(values)-1):
        yield subtract(values[i], values[i+1]), False
    yield values[-1], True


def initial():
    yield from decreasing(sums)
    yield subtract(total(sums[2], sums[3]), sums[0]), False
    for row in atoms:
        yield from decreasing(row)


def pair_forms(order, profile, label):
    cnt, k, h = profile
    sides = (order[:2], order[2:])
    columns = []
    for pos, group in enumerate(sides):
        u, v = [vector(f"{label}:{pos}:{j}") for j in range(2)]
        w = subtract(total(*(sums[i] for i in group)), u, v)
        columns.append([u, v, w])
        yield from decreasing(columns[-1])
    for j, i in enumerate(order):
        if cnt[j] < 3:
            opposite = columns[1-j//2]
            yield subtract(opposite[2-cnt[j]], sums[i]), True
    for side, (first, second) in enumerate(sides):
        ours, other = columns[side], columns[1-side]
        for index in (first, second):
            for a, b in product(range(3), repeat=2):
                if (a+1)*(3-b) > k:
                    yield subtract(other[b], atoms[index][a]), True
        for a, b in product(range(3), repeat=2):
            bound = total(atoms[first][a], atoms[second][b])
            if a+b < 3:
                yield subtract(bound, ours[a+b]), False
            if a+b >= 2:
                yield subtract(ours[a+b-2], bound), False
        if h is None:
            continue
        count = h[side]
        if count == 0:
            yield subtract(total(*other), sums[first], sums[first]), True
        if count < 2:
            yield subtract(total(*other), sums[first]), True
        if count < 3 and k == 0:
            yield subtract(total(other[-1], other[2-count]), sums[first]), True
        for index in (first, second):
            for a, b in product(range(3), repeat=2):
                if (3-a)*(3-b) >= 3*(count+1):
                    yield subtract(total(atoms[index][a], other[b]), sums[index]), True


def contradiction(record, cases):
    rules = list(initial())
    for j, (order, profile) in enumerate(cases):
        rules.extend(pair_forms(order, profile, j))
    net = Counter()
    open_term = False
    for row, factor in record:
        assert 0 <= row < len(rules) and type(factor) is int and factor > 0
        expr, strict = rules[row]
        net.update({p: factor*w for p, w in expr.items()})
        open_term |= strict
    assert open_term and all(t == 0 for t in net.values())


def cost(profile):
    n, k, h = profile
    return 6*sum(n)+18*k+3*sum(h)


def check_orders(records):
    it = iter(records)
    profiles = [[] for _ in orders]
    first = second = joined = 0
    count_pairs = list(combinations_with_replacement(range(4), 2))
    for index, order in enumerate(orders):
        for k, a, b in product(range(4), count_pairs, count_pairs):
            ns = a[::-1]+b[::-1]
            if 6*sum(ns)+18*k > 60:
                continue
            witness = next(it)
            if witness is not None:
                contradiction(witness, [(order, (ns, k, None))])
                first += 1
                continue
            for h in product((1, 2, 3), (0, 1, 2, 3)):
                data = ns, k, h
                if cost(data) > 63:
                    continue
                witness = next(it)
                if witness is not None:
                    contradiction(witness, [(order, data)])
                    second += 1
                else:
                    assert cost(data) >= 45
                    profiles[index].append(data)
        print("row positions", order, "retained", len(profiles[index]), "minimum", min(map(cost, profiles[index])))
    for i, j in combinations(range(3), 2):
        for x, y in product(profiles[i], profiles[j]):
            if cost(x)+cost(y) < 108:
                contradiction(next(it), [(orders[i], x), (orders[j], y)])
                joined += 1
    assert next(it, "end") == "end"
    print("strict contradictions", first, second, joined, "total", first+second+joined)


if __name__ == "__main__":
    flows, tables = json.loads(gzip.decompress(Path(__file__).with_name("pair.json.gz").read_bytes()))
    check_routes(flows)
    check_orders(tables)
    print("++-- upper", 1206-108//2)
