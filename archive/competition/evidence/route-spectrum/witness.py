"""Fixed-start equal-score examples and counterchecks without using any search code."""
from decimal import Decimal as D, localcontext
from fractions import Fraction as F
from itertools import combinations, permutations, product
import json

from enumerate import columns, local_rows


def data(n):
    return [0, 2, 1]+[3]*(n-3), [1, 1, 2]+[4]*(n-3)


def read(word):
    n = len(word)
    o, p = data(n)
    assert sorted(word) == list(range(n))
    cost, tokens, gain, risk_milli = 0, 1, 0, 0
    for position, label in enumerate(word, 1):
        assert 1 <= position <= n
        cost += tokens*p[label]+o[label]
        tokens += o[label]
    for x, y in zip(word, word[1:]):
        gain += 50+(x+y) % 7
        risk_milli += 100+(x-y)**2 % 9
    assert cost <= 10**7 and cost == (
        sum(p)+sum(o)+sum(o[x]*p[y] for x, y in combinations(word, 2)))
    return cost, gain, risk_milli


def score(n, triplet, budget):
    cost, gain, risk_milli = triplet
    if cost > budget:
        return "invalid"
    with localcontext() as ctx:
        ctx.prec = 60
        quality = D(50*n+gain)/(50*n+100*(n-1))
        raw = 100*quality*(-D(cost)/budget-D(risk_milli)/500000).exp()
        return f"{raw:.10f}"


def transforms(w, k):
    n = len(w)
    if k in ("swap", "insert"):
        for x, y in product(range(n), repeat=2) if k == "insert" else combinations(range(n), 2):
            q = list(w)
            if k == "insert":
                q.insert(y, q.pop(x))
            else:
                q[x], q[y] = q[y], q[x]
            yield tuple(q)
    else:
        for cuts in combinations(range(1, n), k-1):
            bounds = (0, *cuts, n)
            blocks = [w[x:y] for x, y in zip(bounds, bounds[1:])]
            for order in permutations(blocks):
                yield tuple(x for block in order for x in block)


def predict(n, k):
    if k == 1:
        return F()
    if k == "insert":
        return -F(n-2, n*n)
    if k == "swap":
        return -F(2*(n-2), n*(n-1))
    if k == 2:
        return F(n-2, 2*(n-1))
    return F((n-k)*(n-2*k), 2*(n-1)*(n-2))


def reversal(n):
    word = tuple(range(n))
    start = read(word)
    assert start == read(word[::-1])
    budget = start[0]
    o, p = data(n)
    assert (1+sum(o))*sum(p)+sum(o) <= 10**7
    out = dict(n=n, same_C_G_Rmilli=start, score_loose=score(n, start, 10**7),
               score_tight=score(n, start, budget))
    if n <= 7:
        results = {}
        for k in ("swap", "insert", *range(1, n+1)):
            for sign in (+1, -1):
                diff = [read(row)[0]-budget for row in transforms(word[::sign], k)]
                mean = F(sum(diff), len(diff))
                assert mean == sign*predict(n, k)
                if sign == 1:
                    results[k] = dict(proposals=len(diff), delta=str(mean),
                                      after_reject=str(F(sum(min(0, x) for x in diff), len(diff))))
        out["forward"] = results
        if n == 3:
            assert results[2]["after_reject"] != results[2]["delta"]
            out["all_words_at_tight_budget"] = [
                dict(order=[x+1 for x in w], triple=read(w), points=score(n, read(w), budget))
                for w in permutations(word)]
    else:
        out["formula_only"] = {k: str(predict(n, k)) for k in ("swap", "insert", 2, 20, 249, 250, 251)}
    return out


def hankel(n):
    words = list(permutations(range(n)))
    ids = {word: i for i, word in enumerate(words)}
    rows = local_rows(n, words, ids, True)
    v = columns(n, words)[0][7]
    power = v
    moments = []
    for t in range(6):
        moments.append(F(sum(x*y for x, y in zip(v, power)), n**(2*t)*sum(x*x for x in v)))
        power = [sum(power[i] for i in row) for row in rows]
    determinants = []
    for t in (0, 1):
        a, b, c, d, e = moments[t:t+5]
        determinants.append(a*(c*e-d*d)-b*(b*e-c*d)+c*(b*d-c*c))
    assert determinants[0] > 0 and (n == 3 or determinants[1] > 0)
    return dict(n=n, rho=list(map(str, moments)), hankel=list(map(str, determinants)))


if __name__ == "__main__":
    print(json.dumps(dict(equal_score=[reversal(n) for n in (3, 4, 5, 6, 7, 500)],
                          beyond_two=[hankel(n) for n in (3, 4)]), indent=2))
