"""Evaluate integer witnesses on four fixed physical routes, with no choice of routes."""
from collections import Counter
from itertools import combinations, permutations, product
import json

from circles import groups, succ
from verify_fee import expand, profile


def projection(row, edges, indices, n):
    selected = [edges[i] for i in indices]
    order, k, ki = profile(row, selected)
    if order is None:
        return None
    occupied = [{v for v in row[row.index(a)+1:row.index(b)+1] if v > 0}
                for a,b in selected]
    columns = [[sum(z for z, support in zip(vec, occupied) if t in support)
                for t in range(1, n+1)] for vec in ki]
    return tuple(x for x in order if x>0), k, columns


def vector(matrix, prices):
    return [sum(x*y for x,y in zip(row,prices)) for row in matrix]


def minor(x, y):
    for a,b in combinations(range(len(x)), 2):
        det = x[a]*y[b] - x[b]*y[a]
        if det:
            return a, b, 1 if det > 0 else -1
    return None


def exact_cost(word, prices, outputs):
    n = len(prices)
    assert sorted(word) == list(range(1,n+1)) and n <= 500
    assert all(1 <= p <= 10000 for p in prices)
    assert all(0 <= v <= 50000 for v in outputs)
    tokens, total = 1, 0
    for j,v in enumerate(word, 1):
        assert 1 <= j <= n
        total += prices[v-1]*tokens + outputs[v-1]
        tokens += outputs[v-1]
    assert 1 <= total <= 10**15
    return total


def witnesses(n):
    for r in range(5):
        for indices in combinations(range(n), r):
            for delta in product(range(2,6), repeat=r):
                p = [1]*n
                for i,x in zip(indices,delta):
                    p[i] = x
                yield p


def check(q, counts, examples):
    n = len(q)
    p = tuple(range(1,n+1))
    old, new = succ(p), succ(q)
    parts = groups(old,new)
    if len(parts) < 2:
        return
    row, edges, ids = expand(parts,n)
    all_ids = list(range(len(edges)))
    end, k, union = projection(row, edges, all_ids, n)
    assert end == q
    for mask in range(1, 1 << (len(parts)-1)):
        sets = [[i for i, label in enumerate(ids) if mask >> label & 1 == bit] for bit in (1,0)]
        projects = [projection(row,edges,indices,n) for indices in sets]
        if None in projects:
            continue
        a, b = (c[0] for c in projects)
        words = (p, q, a, b)
        for word, indices in zip((a,b), sets):
            expected = old.copy()
            for i in indices:
                for v in parts[ids[i]]:
                    expected[v] = new[v]
            assert succ(word) == expected
        counts["rectangles"] += 1
        pp, qq, aa, bb = [dict(zip(word,range(n))) for word in words]
        additive = all((pp[i]<pp[j])+(qq[i]<qq[j]) == (aa[i]<aa[j])+(bb[i]<bb[j])
                       for i,j in permutations(p, 2))
        crosses = any(k[i][j] for i in sets[0] for j in sets[1])
        assert additive == (not crosses)
        if not crosses:
            counts["universal"] += 1
            continue
        counts["crosses"] += 1
        if all(pp[v]+qq[v] == aa[v]+bb[v] for v in p):
            counts["constant_price_additive"] += 1
            examples.setdefault("unit_price_obstruction",
                                {"words":words, "parts":parts, "mask":mask})
        for prices in witnesses(n):
            z = vector(union, prices)
            assert max(map(abs, z)) <= sum(prices)
            potentials = [0]*(n+1)
            for indices, (_, _, screen) in zip(sets, projects):
                x = vector(screen, prices)
                two = minor(x, [z[i] for i in indices])
                if two is None:
                    break
                i,j,sign = two
                u,v = indices[i],indices[j]
                for chord, value in ((u, sign*z[v]), (v, -sign*z[u])):
                    leaf = next(t for t in edges[chord] if t in parts[ids[chord]][1:])
                    assert leaf > 0 and not potentials[leaf]
                    potentials[leaf] = value if edges[chord][1] == leaf else -value
            else:
                break
        else:
            raise AssertionError((words, mask))
        nonunit = sum(x != 1 for x in prices)
        counts[f"changed_prices_{nonunit}"] += 1
        S = sum(prices)
        assert nonunit <= 4 and S <= n+16
        residual = [potentials[v]-potentials[v-1] for v in p]
        assert sum(x!=0 for x in residual) <= 8
        data = {"words":words, "groups":parts, "mask":mask, "input_prices":prices}
        for sign, key in ((1,"over"),(-1,"under")):
            outputs = [2*S*x+sign*d for x,d in zip(prices,residual)]
            assert max(outputs) <= 12*S <= 6192
            cp,cq,ca,cb = (exact_cost(w,prices,outputs) for w in words)
            assert cp == cq and sign*(ca-cp) > 0 and sign*(cb-cp) > 0
            data[key] = {"outputs":outputs,"B":cp,"costs":[cp,cq,ca,cb]}
            counts["raw_costs"] += 4
        examples.setdefault("first_four",data)
        if nonunit:
            examples.setdefault("nonunit",data)
        if examples.get("unit_price_obstruction",{}).get("words") == words:
            examples["unit_price_obstruction"] = data


def run():
    counts, sizes, examples = Counter(), [], {}
    for n in range(1,8):
        current = Counter()
        for q in permutations(range(1,n+1)):
            check(q, current, examples)
        sizes.append({"tasks":n, **current})
        counts.update(current)
    assert (counts["rectangles"],counts["crosses"]) == (967,728)
    return {"summary":counts, "by_tasks":sizes, "examples":examples,
            "other_attributes":"L0=1, all output prices and capabilities 1, all S,R 0, full windows, empty DAG"}


if __name__ == "__main__":
    print(json.dumps(run(), indent=2))
