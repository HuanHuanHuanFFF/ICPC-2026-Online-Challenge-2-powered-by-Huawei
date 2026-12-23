"""Exact integer determinants vs raw ring memberships. No valuation is assigned to a cover."""
from collections import Counter
from itertools import permutations
from math import factorial
import json

from circles import cycles, groups, succ
from verify_fee import directed, expand


def det(matrix):
    a = [row[:] for row in matrix]
    n = len(a)
    if n == 0:
        return 1
    sign = prev = 1
    for i in range(n-1):
        if not a[i][i]:
            swap = next((j for j in range(i+1, n) if a[j][i]), None)
            if swap is None:
                return 0
            sign = -sign
            a[i], a[swap] = a[swap], a[i]
        for j in range(i+1, n):
            for k in range(i+1, n):
                a[j][k], rem = divmod(a[i][i]*a[j][k]-a[j][i]*a[i][k], prev)
                assert not rem
        prev = a[i][i]
    return sign * a[-1][-1]


def evaluate(base, change, z):
    return det([[x+z*y for x, y in zip(row, shift)] for row, shift in zip(base, change)])


def polynomial(base, change):
    # Integer forward differences, represented in the falling-factorial basis.
    vals = [evaluate(base, change, t) for t in range(len(base)+1)]
    result = [0]*len(vals)
    basis = [1]
    for k in range(len(vals)):
        mult, rem = divmod(vals[0], factorial(k))
        assert not rem
        for i, v in enumerate(basis):
            result[i] += mult*v
        basis = [x-k*y for x, y in zip([0]+basis, basis+[0])]
        vals = [y-x for x,y in zip(vals, vals[1:])]
    return result


def judge(route, output, price):
    value, tokens = 0, 3
    for v in route:
        value += price[v]*tokens + output[v]*(1+v%4)
        tokens += output[v]
    return value


def run():
    counts, examples = Counter(), {}
    for n in range(1, 8):
        word = tuple(range(1,n+1))
        old = succ(word)
        weight = {v: 2**v for v in word}
        output = {v: (7*v*v+3*v+n) % 17 for v in word}
        price = {v: 1+(11*v+2*n)%13 for v in word}
        constant = judge(word, output, price)
        for q in permutations(word):
            new = succ(q)
            parts = groups(old, new)
            row, edges, ids = expand(parts, n)
            for mask in range(1 << len(parts)):
                selected = [e for e, i in zip(edges, ids) if mask >> i & 1]
                adj = directed(row, selected)
                indices = [{v for v in row[row.index(a)+1:row.index(b)+1] if v > 0}
                           for a,b in selected]
                marker = [[sum(weight[v] for v in r & s) for s in indices] for r in indices]
                O = [sum(output[v] for v in r) for r in indices]
                P = [sum(price[v] for v in r) for r in indices]
                area = [[p*u-o*w for u,w in zip(O,P)] for o,p in zip(O,P)]
                raw = old[:]
                for i, g in enumerate(parts):
                    if mask >> i & 1:
                        for v in g:
                            raw[v] = new[v]
                loops = list(cycles(raw))
                r = len(loops)
                counts["masks"] += 1
                counts["rings_"+str(r)] += 1
                assert loops[0][0] == 0
                leading = 1
                for c in loops[1:]:
                    leading *= sum(weight[v] for v in c)
                poly = polynomial(adj, marker)
                assert poly[:r] == [0]*(r-1)+[leading]
                if r == 1:
                    route = loops[0][1:]
                    amount = judge(route, output, price)-constant
                    inv = sum(weight[v]*weight[u] for j,v in enumerate(route) for u in route[:j] if u>v)
                    assert (poly+[0,0])[2] == inv
                elif r == 3:
                    (o,p),(u,w) = [(sum(output[v] for v in c), sum(price[v] for v in c))
                                   for c in loops[1:]]
                    amount = o*w-u*p
                    key = "area_nonzero" if amount else "area_zero"
                    counts[key] += 1
                    examples.setdefault(key, {"word": word, "other": q, "mask": mask, "parts": parts,
                                              "rings": loops, "area": amount, "positive_marker": poly,
                                              "output": output, "price": price})
                    if "extra_degenerate" not in examples:
                        # Separate hand-made collision. Both non-root circles have totals (2,2).
                        assert loops[1:] == [(2, 3), (4, 5)]
                        extra = {1: 1, 2: 0, 3: 2, 4: 1, 5: 1}
                        values = [sum(extra[v] for v in r) for r in indices]
                        shift = [[len(r)*u-o*len(s) for u,s in zip(values,indices)]
                                 for o,r in zip(values,indices)]
                        degenerate = polynomial(adj, shift)
                        assert not any(degenerate)
                        examples["extra_degenerate"] = {"word": word, "other": q, "mask": mask,
                            "output": extra, "prices": "all 1", "determinant": degenerate}
                for t in (-2, 0, 1, 3):
                    target = (1+t*amount)**2 if r == 1 else (t*amount)**2 if r == 3 else 0
                    assert evaluate(adj, area, t) == target
    return {"totals": counts, "examples": examples}


if __name__ == "__main__":
    print(json.dumps(run(), indent=2))
