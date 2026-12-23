"""Read integer certificates of the two-L refinement. No solver or numerical dependencies."""
from collections import Counter
import gzip
from itertools import combinations, combinations_with_replacement, product
import json
from pathlib import Path
from pair import atoms, sums, total, subtract, orders, initial, pair_forms, contradiction


def load(mode):
    return json.loads(gzip.decompress(Path(__file__).with_name(f"delta-{mode}.json.gz").read_bytes()))


def routes():
    words = ["".join(row) for row in product("HEDL", repeat=4)]
    weight = {v: 3**sum(c in "HE" for c in v) for v in words}
    rank = {v: 4+sum(((-1 if c == "H" else 1 if c == "L" else 0)*(1 if i < 2 else -1))
                     for i, c in enumerate(v)) for v in words}
    cores = [("HHHH", "EEEE"), ("HEEH", "EHHE"), ("HEHE", "EHEH")]
    directions = [[(x, y, 81)] for pair in cores for x, y in (pair, pair[::-1])]
    directions += [[(x, y, 63), (a, b, 63)] for x, y in (cores[1], cores[1][::-1])
                   for a, b in (cores[2], cores[2][::-1])]
    payload = iter(load("routes"))
    records = pivots = 0
    for mask in range(16):
        marked = Counter()
        for i in (0, 1):
            for j in (2, 3):
                positive = not mask >> (3-2*i-(j-2)) & 1
                for high in (True, False):
                    first = ["H" if high else "E"]*4
                    second = ["E" if high else "H"]*4
                    first[i] = first[j] = "D"
                    second[i] = second[j] = "L"
                    start, end = "".join(first), "".join(second)
                    if not positive:
                        start, end = end, start
                    assert rank[start] == rank[end] == 4
                    # Signs of the short moves in the two complementary slots.
                    inc, dec = (i ^ 1, j ^ 1) if positive == high else (j ^ 1, i ^ 1)
                    assert (start[inc]+end[inc]) == ("HE" if inc < 2 else "EH")
                    assert (start[dec]+end[dec]) == ("EH" if dec < 2 else "HE")
                    marked[0, end] += 5
                    marked[1, start] += 5
                    pivots += 1
        for v in words:
            if rank[v] == 4 and v.count("L") == 1:
                marked[v.index("L")//2, v] += weight[v]
        for reserved in directions:
            used = marked.copy()
            for lower, upper, n in reserved:
                used[0, upper] += n
                used[1, lower] += n
            assert all(used[0, v]+used[1, v] <= weight[v] for v in words)
            tables = next(payload)
            assert len(tables) == 2
            for side, inward in enumerate((3, 5)):
                for u, v, n in tables[side]:
                    assert type(n) is int and n > 0
                    a, b = ("".join("HEDL"[int(t)] for t in word) for word in (u, v))
                    assert rank[a] == inward and rank[b] == 4
                    ds = [{x, y} for x, y in zip(a, b) if x != y]
                    assert len(ds) == 1 and ds[0] in (set("HE"), set("HD"), set("EL"))
                    used[side, a] += n
                    used[side, b] += n
                    records += 1
                assert all(used[side, v] == weight[v] for v in words if rank[v] == inward)
                assert all(used[side, v] <= weight[v] for v in words)
    assert next(payload, None) is None
    print("two-L pivot directions", pivots, "transport profiles", 16*len(directions), "entries", records)


def score(t):
    n, k, h = t
    return 6*sum(n)+14*k+3*sum(h)


def singles():
    kept, rows = load("stage")
    it = iter(rows)
    checks = 0
    for pos, order in enumerate(orders):
        two = list(combinations_with_replacement(range(4), 2))
        expected = []
        for k, a, b in product(range(6), two, two):
            n = list(a[::-1]+b[::-1])
            if 6*sum(n)+14*k > 71:
                continue
            proof = next(it)
            if proof is not None:
                contradiction(proof, [(order, (n, k, None))])
                checks += 1
                continue
            for u in (1, 2, 3):
                for v in range(4):
                    info = [n, k, [u, v]]
                    if score(info) > 74:
                        continue
                    proof = next(it)
                    if proof is not None:
                        contradiction(proof, [(order, info)])
                        checks += 1
                    else:
                        assert score(info) >= 45
                        expected.append(info)
        assert kept[pos] == expected
        print("row pairing", pos, "kept", len(expected), "minimum", min(map(score, expected)))
    assert next(it, "end") == "end"
    print("single contradictions", checks)
    return kept


def verify_counting_proof(orders_used, first, second, nodes):
    threshold = 120-score(first)-score(second)
    normal = list(initial())
    for pos, pair in enumerate(zip(orders_used, (first, second))):
        normal.extend(pair_forms(pair[0], pair[1], pos))
    extra = []
    for order in orders_used:
        for i in range(4):
            j, k = (2, 3) if i < 2 else (0, 1)
            extra.append([(subtract(total(v, sums[order[k]]), sums[order[j]]), True)
                          for v in reversed(atoms[order[i]])])
    data = dict(nodes)
    assert len(data) == len(nodes)
    done = set()
    active = [0]
    while active:
        word = active.pop()
        if word in done:
            continue
        count = [(word >> (2*i)) % 4 for i in range(8)]
        if 3*sum(count) >= threshold:
            continue
        candidates = [i for i, c in enumerate(count) if c < 3]
        strict = False
        net = Counter()
        for j, weight in data[word]:
            assert type(weight) is int and weight > 0 and 0 <= j < len(normal)+len(candidates)
            if j < len(normal):
                expr, flag = normal[j]
            else:
                t = candidates[j-len(normal)]
                expr, flag = extra[t][count[t]]
                # If this strict upper-count condition fails, one more comparison holds.
                active.append(word + (1 << (2*t)))
            strict |= flag
            net.update({v: coeff*weight for v, coeff in expr.items()})
        assert strict and all(q == 0 for q in net.values())
        done.add(word)
    assert done == data.keys()
    return len(done)


def coupled(kept):
    for i, j in combinations(range(3), 2):
        it = iter(load(f"{i}{j}"))
        checks = pairs = 0
        for u, v in product(kept[i], kept[j]):
            if score(u)+score(v) >= 120:
                continue
            checks += verify_counting_proof((orders[i], orders[j]), u, v, next(it))
            pairs += 1
        assert next(it, None) is None
        print("combined pairings", i, j, "states", pairs, "contradictions", checks)


if __name__ == "__main__":
    routes()
    coupled(singles())
    print("++-- upper", 1206 - 120//2)
