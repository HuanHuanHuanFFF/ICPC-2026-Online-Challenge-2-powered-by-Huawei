"""Fixed complementary support rectangles. Direct price-load geometry vs a quadratic marker."""
from collections import Counter
from fractions import Fraction as F
from itertools import combinations, permutations
import json

from circles import groups, succ
from verify_budget import exact_cost, minor, projection, vector
from verify_fee import expand, rank


def prices(n):
    for k in range(3):
        for special in combinations(range(n),k):
            yield [1 + int(v in special) for v in range(n)]


def load(word, p):
    out = [0]*len(p)
    suffix = 0
    for x in reversed(word):
        out[x-1] = suffix
        suffix += p[x-1]
    return out


def segment_test(words,p):
    loads = [load(w,p) for w in words]
    # Is (B-P) = t(Q-P) + s(B-A) with t,s in [0,1]?
    data = [(q-r,b-a,b-r) for r,q,a,b in zip(*loads)]
    for (x,y,z),(u,v,w) in combinations(data,2):
        det = x*v-y*u
        if det:
            t,s = F(z*v-y*w,det), F(x*w-z*u,det)
            return 0 <= s <= 1 and 0 <= t <= 1 and all(h*t+k*s == l for h,k,l in data)
    # Both segments are parallel. The test uses just one coordinate after a collinearity check.
    x,y,z = next((h,k,l) for h,k,l in data if h)
    return all(x*l == h*z for h,k,l in data) and min(0,x)+min(0,y) <= z <= max(0,x)+max(0,y)


def audit(q, counts, examples):
    n = len(q)
    p = tuple(range(1,n+1))
    groups0 = groups(succ(p),succ(q))
    if len(groups0) < 2:
        return
    row, edges, ids = expand(groups0, n)
    end, full, union = projection(row, edges, range(len(edges)), n)
    assert q == end
    support = [{x for x in row[row.index(a)+1:row.index(b)+1] if x > 0} for a,b in edges]
    for mask in range(1, 1 << (len(groups0)-1)):
        sets = [[j for j,c in enumerate(ids) if (mask >> c & 1) == b] for b in (1,0)]
        small = [projection(row, edges, indices, n) for indices in sets]
        if None in small:
            continue
        words = [p,q,small[0][0],small[1][0]]
        crossing_rank = rank([[full[i][j] for j in sets[1]] for i in sets[0]])
        counts["rectangles"] += 1
        found = False
        # Matrix of twice the quadratic form after symmetrization.
        sym = [[sum((v in support[j])*union[j][w-1] + (w in support[j])*union[j][v-1]
                    for j in sets[0]) for v in p] for w in p]
        assert rank(sym) == 2*crossing_rank
        for price in prices(n):
            z = vector(union, price)
            h = [sum(price[v-1] for v in u) for u in support]
            t, opposite = [sum(h[i]*z[i] for i in indices) for indices in sets]
            assert t == -opposite and 2*t == sum(x*y for x,y in zip(price,vector(sym,price)))
            intersects = segment_test(words, price)
            assert not (intersects and t)
            counts["binary_prices_checked"] += 1
            if not t:
                if not intersects:
                    counts["zero_marker_disjoint"] += 1
                    examples.setdefault("zero_marker_disjoint", {"words":words,"price":price})
                if sum(price)==n and intersects and crossing_rank:
                    counts["unit_price_intersects"] += 1
                    examples.setdefault("unit_price_intersects", {"words":words})
                continue
            if found:
                continue
            found = True
            assert crossing_rank and max(map(abs, z)) <= sum(price)
            potential = [0]*(n+1)
            for indices, (_, _, matrix) in zip(sets, small):
                a,b,sign = minor(vector(matrix,price), [z[i] for i in indices])
                i,j = indices[a],indices[b]
                for chord, value in ((i,sign*z[j]),(j,-sign*z[i])):
                    u,v = edges[chord]
                    star = groups0[ids[chord]]
                    leaf = u if u in star[1:] else v
                    assert leaf in star[1:] and leaf > 0
                    potential[leaf] = value if v == leaf else -value
            result = {"words":words, "price":price, "marker":t, "mask":mask}
            s = sum(price)
            counts["special_"+str(s-n)] += 1
            for sign, name in ((1,"over"),(-1,"under")):
                output = [2*s*price[v-1]+sign*(potential[v]-potential[v-1]) for v in p]
                assert max(output) <= 6*s <= 6*(n+2) <= 3012
                assert sum(u != 2*s*v for u,v in zip(output,price)) <= 8
                cp,cq,ca,cb = [exact_cost(w,price,output) for w in words]
                assert cp == cq and sign*(ca-cp)>0 and sign*(cb-cp)>0
                result[name] = {"output":output,"costs":[cp,cq,ca,cb]}
                counts["raw_costs"] += 4
            examples.setdefault("changes_"+str(s-n), result)
        assert found == bool(crossing_rank)
        counts["with_witness"] += found


def run():
    counts, examples = Counter(), {}
    for n in range(1,8):
        for q in permutations(range(1,n+1)):
            audit(q, counts, examples)
    assert counts["rectangles"] == 967 and counts["with_witness"] == 728
    return {"summary":counts,"examples":examples}


if __name__ == "__main__":
    print(json.dumps(run(),indent=2))
