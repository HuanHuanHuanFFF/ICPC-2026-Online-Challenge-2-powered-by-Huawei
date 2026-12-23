"""Local reach of the four fixed contrasts and a sharp parity construction."""
from collections import Counter, defaultdict
from decimal import Decimal, localcontext
from fractions import Fraction as F
from itertools import combinations, permutations
from math import factorial
import csv

from check_panel import HERE, get_cases, log_interval, route_sha
from check_ordinal import read_path, reconstruct, true_order
from check_spaces import rank


def table(filename):
    with (HERE / filename).open(encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def real():
    cases = {(a["case"], a["k"], a["arm"], a["mode"], a["host"]): a for a in table("certificates.tsv")}
    grouped = defaultdict(list)
    for pair in table("opposites.tsv"):
        grouped[pair["case"], pair["remove"], pair["add"]].append(pair)
    assert len(grouped) == 4
    for name, g, routes in get_cases("dev"):
        for (label, removed, added), pairs in grouped.items():
            if label != name:
                continue
            front, flipped, delta, pos, signs = [], [], [], [], []
            for r in pairs:
                k, arm, mode, host, i = r["x_source"].split("/")
                assert r["x_source"].split("/")[:-1] == r["y_source"].split("/")[:-1]
                j = r["y_source"].split("/")[-1]
                rec = cases[name, k, arm, mode, host]
                assert rec["near"] == rec["legal"] == "1"
                paths, _ = reconstruct(g, (routes[k+":1"][0], routes[k+":"+arm][0]), rec)
                p, q = paths[int(i)], paths[int(j)]
                assert route_sha(p) == r["x_sha"] and route_sha(q) == r["y_sha"]
                a, b = read_path(g, p), read_path(g, q)
                signs.append(true_order(b, a))
                assert signs[-1] == int(r["sign"])
                delta.append(tuple(y-x for x, y in zip(a[:3], b[:3])))
                front.append((p, q, a[0]))
                pos.append(tuple((t+1, u, v) for t, (u, v) in enumerate(zip(p, q)) if u != v))
                rank = {v: t for t, v in enumerate(q)}
                flipped.append(sorted((u, v) for u, v in combinations(p, 2) if rank[u] > rank[v]))
                A, B = set(zip(p, p[1:])), set(zip(q, q[1:]))
                fmt = lambda z: ",".join(f"{i}>{j}" for i, j in sorted(z))
                assert fmt(A-B) == removed and fmt(B-A) == added
            assert sorted(signs) == [-1, 1] and pos[0] == pos[1] and flipped[0] == flipped[1]
            assert delta[0] == delta[1]
            (p, q, H0), (u, v, H1) = front
            change = [t for t, a, b in pos[0]]
            outside = [t+1 for t, (a, b) in enumerate(zip(p, u)) if a != b]
            assert outside == [t+1 for t, (a, b) in enumerate(zip(q, v)) if a != b]
            d = min(abs(i-j) for i in change for j in outside)
            assert all(p[i:i+d] == u[i:i+d] or p[i:i+d] == q[i:i+d] for i in range(g.n-d+1))
            dh, dc, dr = delta[0]
            with localcontext() as c:
                c.prec = 60
                tau = Decimal(dc)/g.B + Decimal(dr)/500000
                threshold = Decimal(dh)/(tau.exp()-1)
                assert min(H0, H1) < threshold < max(H0, H1)
                print(name, "change", pos[0], "flipped", flipped[0], "d", d, "delta", delta[0],
                      "H", H0, H1, "threshold", format(threshold, ".6f"))


def parity():
    Z = {(1, 2): 1, (1, 3): 1, (1, 4): 1, (2, 3): -1, (2, 4): 1, (3, 4): -1}
    Z.update({(j, i): -v for (i, j), v in list(Z.items())})
    per = {p: sum(i > j for i, j in combinations(p, 2)) % 2 for p in permutations(range(1, 5))}
    for i, j in combinations(range(4), 2):
        balance = Counter()
        for p, s in per.items():
            balance[p[i], p[j]] += (-1)**s
        assert not any(balance.values())
    # For a fixed middle, a maximal window sees one of the following pairs
    # of outer labels. Test the actual span and each one-path deletion.
    cols = [(u, v, a, b) for u, v in ((0, 1), (1, 2), (2, 3)) for a, b in permutations(range(1, 5), 2)]
    rows = [[int((p[u], p[v]) == (a, b)) for u, v, a, b in cols] for p in per]
    assert rank(rows) == 23 and all(rank(rows[:k]+rows[k+1:]) == 23 for k in range(24))
    B = 10**15
    loss = {}
    for t in range(-3, 4):
        lo, hi = log_interval(2000+t, 2000)
        loss[t] = F(t, 2000) - hi, F(t, 2000) - lo
    maxloss = max(b for a, b in loss.values())
    minimum_gap = F(1)
    total = 0
    for n in range(4, 501):
        r = n-1
        Q = 25000*r
        low, rest = divmod(Q, n)
        quality = [low + int(i < rest) for i in range(n)]
        assert sum(quality) == Q and min(quality) > 0 and max(quality) <= 100000
        O = [0]+([1]*n if n == 4 else list(range(1, n+1)))
        assert 1 <= min(O[1:]) <= max(O) <= 50000
        # p=q=L=1. Ranges for every off-diagonal entry, including unmarked edges.
        for t in (-1, 0, 1):
            assert 0 < 75000+50*r*t <= 100000 and 0 < 251+250*t <= 1000
        Cmax = n + n*(n+1)*(2*n+1)//6
        spread = maxloss + F(Cmax, B)
        assert Cmax <= B and spread < F(117, 10**8)
        exposure = F(251*r, 500000)+spread
        assert 0 < exposure < 1 and 80*(1-exposure+exposure**2/2-exposure**3/6) > 62
        classes = [Counter(), Counter()]
        lower_odd, upper_even = F(1), F(0)
        for p, sign in per.items():
            path = p[:2]+tuple(range(5, n+1))+p[2:]
            assert sorted(path) == list(range(1, n+1))
            cost = gain = risk = total_sign = 0
            length, previous = 1, 0
            for i in path:
                cost += length + O[i]
                length += O[i]
                if previous:
                    t = Z.get((previous, i), 0)
                    gain += 75000 + 50*r*t
                    risk += 251 + 250*t
                    total_sign += t
                previous = i
            assert cost <= Cmax and risk == 251*r + 250*total_sign
            assert F(Q+gain, Q+100000*r) == F(4, 5)*(1+F(total_sign, 2000))
            classes[sign][total_sign] += 1
            if sign:
                lower_odd = min(lower_odd, loss[total_sign][0]+F(cost, B))
            else:
                upper_even = max(upper_even, loss[total_sign][1]+F(cost, B))
            total += 1
        if n == 4:
            assert classes == [Counter({-1: 6, 1: 6}), Counter({-3: 3, -1: 3, 1: 3, 3: 3})]
            assert min(loss[t][0] for t in [-3, 3]) > max(loss[t][1] for t in [-1, 1])
            print("n=4 parity sign counts", classes)
        else:
            assert classes == [Counter({0: 12}), Counter({-2: 6, 2: 6})]
            minimum_gap = min(minimum_gap, lower_odd-upper_even)
    assert total == 497*factorial(4) and minimum_gap > F(45, 10**8)
    print("n=4..500 direct permutations", total, "n>=5 min even-odd log gap", float(minimum_gap))
    print("all n! uniform upper bound on log spread", float(maxloss + F(Cmax, B)))


if __name__ == "__main__":
    assert __debug__
    real()
    parity()
