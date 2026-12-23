"""Independent arithmetic checks for chord-inertia. No imports from the other audit."""
from collections import Counter
from itertools import combinations, permutations, product
from math import gcd
import json


def cap(w, first_num, first_den, bound):
    # q -> ((4H²-2H)q + 4H³-H²) / (-4q + 4H²-2H), scaled by denominator³.
    a, b = w+9999, w
    u = 4*a*a*b - 2*a*b*b
    t = (u, a*a*(4*a-b), -4*b**3, u)
    v = (first_num, first_den)
    assert 2*first_num**2*b**3 >= a**3*first_den**2
    def combine(x, y):
        return tuple(x[i]*y[j]+x[i+1]*y[j+2] for i in (0, 2) for j in (0, 1))
    def apply(x):
        return (x[0]*v[0]+x[1]*v[1], x[2]*v[0]+x[3]*v[1])
    power = (1, 0, 0, 1)
    for _ in range(11):
        p, q = apply(power)
        assert p > 0 and q > 0
        power = combine(t, power)
        y, z = apply(power)
        assert z > 0 and y*q > p*z
    t2 = combine(t, t)
    t4 = combine(t2, t2)
    assert power == combine(combine(t4, t4), combine(t, t2))
    actual = (1000*y*b*b)//(z*a*a)
    assert actual == bound and actual > 2000
    return {"lower_price": w, "floor_ratio_times_1000": actual, "numerator": y, "denominator": z}


def nearest_even(top):
    base, r = divmod(top, 200)
    return base + int(r > 100 or (r == 100 and base%2))


def fixture(m):
    gaps = [max(1, min(9999, nearest_even(m*((10*min(i, m+1-i)+3)**2-200))))
            for i in range(1, m+1)]
    slack = [0]*(m+1)
    slack[1] = 3*m
    for i in range(1, m//2):
        # Largest integral next value leaving a strictly positive neighboring inversion gap.
        slack[i+1] = slack[i] + ((slack[i]-slack[i-1])*(m+gaps[i])-m*slack[i]-1)//(m+gaps[i-1])
    for i in range(m//2+1, m+1):
        slack[i] = slack[m-i]
    left = [(4*m if i == 0 else 0, 1) for i in range(m)]
    right = [(o + 4*gaps[i] + slack[i]-slack[i+1], p+gaps[i])
             for i, (o,p) in enumerate(left)]
    assert 2*m <= 500
    assert all(0 <= o <= 50000 and 1 <= p <= 10000 for o,p in left+right)
    return left, right


def segments(side):
    # (sum output, sum input price, standalone cost including request 1 and output price 1).
    result = {}
    for a in range(len(side)+1):
        out = prices = cost = 0
        result[a,a] = 0, 0, 0
        for i in range(a, len(side)):
            o, p = side[i]
            cost += (out+1)*p+o
            out += o
            prices += p
            result[a,i+1] = out, prices, cost
    return result


def certificate(m, count):
    x, y = fixture(m)
    a, b = segments(x), segments(y)
    def fee(i, j, k):
        value = output = 0
        for o, p, c in (b[0,i], a[i,j], b[j,k], a[k,m], a[0,i], b[i,j], a[j,k], b[k,m]):
            value += c + output*p
            output += o
        return value
    budget = fee(0, 0, 0)
    assert 1 <= budget <= 10**15
    assert all(fee(i,i,i) <= budget for i in range(m+1))
    neighbors = [fee(j-1, j, j+1)-budget for j in range(1,m)]
    if m <= 59:
        d = [(o-u,p-v) for (u,v),(o,p) in zip(x,y)]
        assert all(o*v < p*u for (o,p),(u,v) in combinations(d, 2))
        minimum = min(fee(i,j,k)-budget for i,j,k in combinations(range(m+1), 3))
        assert minimum == min(neighbors) and minimum > 0
        count["one_gap_intervals"] += (m+1)*m*(m-1)//6
    if m == 59:
        assert budget == 241929487150 and min(neighbors) == 9
    if m == 60:
        assert neighbors[29] == -584526
    return {"size": m, "budget": budget, "minimum_gap": min(neighbors), "central": neighbors[m//2-1]}


def determinant(rows):
    if len(rows) == 2:
        (a,b),(c,d) = rows
        return a*d-b*c
    (a,b,c),(d,e,f),(g,h,i) = rows
    return a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g)


def reduce_rows(j):
    representatives = {}
    for i, row in enumerate(j):
        value = gcd(*row)
        if not value:
            continue
        if next(x for x in row if x) < 0:
            value = -value
        representatives.setdefault(tuple(x//value for x in row), i)
    keep = list(representatives.values())
    return [[j[u][v] for v in keep] for u in keep]


def criterion(j):
    n = len(j)
    assert n in (0,2,3,4)
    if n <= 2:
        return True, True
    cof = [[(-1)**(u+v)*determinant([[x for k,x in enumerate(row) if k != v]
                                     for i,row in enumerate(j) if i != u]) for v in range(n)]
           for u in range(n)]
    det = sum(x*y for x,y in zip(j[0],cof[0]))
    cycle = det != 0 and all(sum(i != k and val != 0 for k,val in enumerate(row)) == 2
                             for i,row in enumerate(cof))
    if not cycle:
        return False, False
    checks = {2*cof[i][k]*j[i][k] == det for i,k in combinations(range(n),2) if cof[i][k]}
    assert len(checks) == 1
    return checks.pop(), True


def test_inverse():
    counts, examples = Counter(), {}
    for weights in product(range(-2,3), repeat=6):
        j = [[0]*4 for _ in range(4)]
        for (x,y), value in zip(combinations(range(4),2), weights):
            j[x][y] = j[y][x] = value
        geometric = any(j[0][b]*j[a][c] == j[0][a]*j[b][c] + j[0][c]*j[a][b]
                        for a,b,c in permutations((1,2,3)))
        small = reduce_rows(j)
        valid, simple_cycle = criterion(small)
        assert valid == geometric
        counts["all"] += 1
        counts["admissible"] += valid
        if not valid and simple_cycle:
            counts["wrong_without_edge_product"] += 1
            examples.setdefault("edge_product", j)
        if len(small) < 4 and valid and not criterion(j)[0]:
            counts["wrong_without_row_reduction"] += 1
            if len(small) >= 2 and all(any(row) for row in j):
                examples.setdefault("row_reduction", j)
    return {"counts": counts, "examples": examples}


def run():
    assert 5**3 * 61 <= 120*4**3 and 64 <= 120
    tables = [cap(60,456533,256,2342), cap(62,6859,4,5523), cap(65,1458,1,2094)]
    count = Counter()
    tests = [certificate(m, count) for m in range(2,61)]
    return {"upper": tables, "count": count, "construct": tests, "inverse": test_inverse()}


if __name__ == "__main__":
    print(json.dumps(run(), indent=2))
