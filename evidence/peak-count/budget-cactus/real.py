"""The two nested six-switch witnesses, reparsed and scored without cached orders."""
from decimal import Decimal as D, localcontext
from itertools import combinations
import json

# Bits are i, l, y, D, E, F, in that order.
WORDS = ("DDyiillyEEyFF", "yiillyDDyEEyFFy")
KEY = "ilyDEF"


def token(value):
    return f"{value//1000}.{value%1000:03d}"


def rows(word):
    n = len(word)
    start = list(range(n))
    other, price = start[:], [0]*n
    windows = [(1, n)]*n
    for c in KEY:
        places = [j for j, tag in enumerate(word) if tag == c]
        prices = ([9997, 10000] + [9998]*(len(places)-2)) if c == "y" else [10000, 9999]
        for i, j, p in zip(places, places[1:]+places[:1], prices):
            other[j] = i
            price[i] = p
            windows[i] = (places[0]+1, places[-1]+1)
    assert sorted(other) == start
    budget = sum((200000+i)*p + 1 for i, p in enumerate(price)) + 4

    def readout(k, a, b):
        left, right = word[k], word[k+1]
        if left == right:
            if left in "il":
                return 1000*(1-a), 994*(1-a)
            return 1000*a, 998*a
        if left in "ily" and right in "ily":
            return 1000*(a ^ b), (994 if "y" in (left, right) else 998)*(a ^ b)
        if left == "y" and right in "DEF":
            return 1000*a, (998-8*b)*a
        if left == "D" and right == "y" and k == 1:
            return 1000*b, (998-8*a)*b
        return 0, 0

    table = {}
    for mask in range(64):
        x = [mask >> j & 1 for j in range(6)]
        order = [other[k] if x[KEY.index(c)] else k for k, c in enumerate(word)]
        for k, edge in enumerate(zip(order, order[1:])):
            value = readout(k, x[KEY.index(word[k])], x[KEY.index(word[k+1])])
            assert table.setdefault(edge, value) == value
    data = [f"{n} 200000 {budget}"]
    data.extend(f"{min(100,max(0,497-100*j))} 1 {p} 1" for j, p in enumerate(price))
    for obs in (0, 1):
        data.extend(" ".join(token(table.get((i, j), (0, 0))[obs]) for j in start) for i in start)
    data += ["0"] + [f"{l} {r}" for l, r in windows]
    return "\n".join(data) + "\n"


def score(word, raw):
    items = iter(raw.split())
    n, first, limit = (int(next(items)) for _ in range(3))
    assert 1 <= n <= 500 and 1 <= first <= 200000 and 1 <= limit <= 10 ** 15
    agents = [(int(next(items)), int(next(items)), int(next(items)), int(next(items))) for _ in range(n)]
    assert all(0 <= q <= 100 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= v <= 10000
               for q, o, p, v in agents)
    gain, risk = [[[int(D(next(items))*1000) for _ in range(n)] for _ in range(n)] for _ in range(2)]
    for mat, top in ((gain, 100000), (risk, 1000)):
        assert all(not mat[i][i] for i in range(n))
        assert all(0 <= val <= top for row in mat for val in row)
    assert int(next(items)) == 0
    win = [(int(next(items)), int(next(items))) for _ in range(n)]
    assert next(items, None) is None
    base = sum(q for q, _, _, _ in agents)
    table = []
    for mask in range(64):
        order = list(range(n))
        for bit, label in enumerate(KEY):
            if mask >> bit & 1:
                group = [j for j in range(n) if word[j] == label]
                for h, slot in enumerate(group):
                    order[slot] = group[h-1]
        assert sorted(order) == list(range(n))
        value, error, cost, tokens = base*1000, 0, 0, first
        for k, task in enumerate(order):
            q, o, p, v = agents[task]
            assert win[task][0] <= k+1 <= win[task][1]
            cost += p*tokens + o*v
            tokens += o
            if k:
                value += gain[order[k-1]][task]
                error += risk[order[k-1]][task]
        i, l, y, a, b, c = [mask >> j & 1 for j in range(6)]
        s, u = a+b+c-1, i+l
        assert cost == limit - 4 + mask.bit_count()
        assert value == 1000 * (500 + s + (i ^ l) + y*(5-2*u))
        assert error == 998*(s+1 + (i ^ l)) + 1988 + y*(4982-1988*u-8*(s+1))
        with localcontext() as ctx:
            ctx.prec = 80
            point = D(100)*value / (1000 * (base+100*(n-1)))
            point *= (-D(cost)/limit - D(error)/500000).exp()
            rounded = point.quantize(D("0.0000000001"))
        table.append(dict(mask=mask, value=value, risk=error, cost=cost, rounded=str(rounded),
                          score=str(point), target=(i ^ l ^ y)+a+b+c == 2))
    active = []
    for i, j in combinations(range(6), 2):
        if any(table[0][q] - table[1<<i][q] - table[1<<j][q] + table[(1<<i)|(1<<j)][q]
               for q in ("value", "risk")):
            active.append(KEY[i] + KEY[j])
    assert set(active) == {"il", "iy", "ly", "yD", "yE", "yF"}
    summary = {}
    for trunc in (True, False):
        legal = [t["mask"] for t in table if not trunc or t["cost"] <= limit]
        for key in ("score", "rounded"):
            values = [D(t[key]) for t in table]
            neighbors = {u: [v for v in legal if (u ^ v).bit_count() == 1] for u in legal}
            peaks = [u for u in legal if all(values[u] > values[v] for v in neighbors[u])]
            if trunc:
                assert peaks == [t["mask"] for t in table if t["target"]]
                assert len(peaks) == 24
            else:
                assert len(peaks) == 13
            if key == "rounded":
                margin = min(values[u]-values[v] for u in peaks for v in neighbors[u])
                summary["budget" if trunc else "unfiltered"] = dict(peaks=peaks, legal=len(legal),
                                                                      minimum_gap=str(margin))
    return dict(word=word, upper=limit, active=active, summary=summary, table=table)


def produce():
    files, results = {}, []
    for w in WORDS:
        raw = rows(w)
        files[f"nested{len(w)}.in"] = raw
        results.append(score(w, raw))
    files["real.json"] = json.dumps(results, sort_keys=True, indent=2) + "\n"
    return files


if __name__ == "__main__":
    for record in json.loads(produce()["real.json"]):
        print(record["word"], record["upper"], record["summary"])
