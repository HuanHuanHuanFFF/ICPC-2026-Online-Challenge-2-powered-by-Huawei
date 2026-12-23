"""Check the finite polynomial identities and reparse physical witnesses."""
from decimal import Decimal as D, localcontext
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path
import loading

ROOT = Path(__file__).resolve().parent


def direct(data):
    tokens = iter(data.split())
    n, first, budget = [int(next(tokens)) for _ in range(3)]
    fields = [(D(next(tokens)), int(next(tokens)), int(next(tokens)), int(next(tokens))) for _ in range(n)]
    assert 1 <= n <= 500 and 1 <= first <= 200000 and 1 <= budget <= 10 ** 15
    assert all(0 <= q <= 100 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= s <= 10000
               for q, o, p, s in fields)
    q = sum(item[0] for item in fields)
    gain, risk = [[[D(next(tokens)) for _ in range(n)] for _ in range(n)] for _ in range(2)]
    for matrix, maximum in ((gain, 100), (risk, 1)):
        assert all(0 <= v <= maximum for row in matrix for v in row)
        assert not any(matrix[i][i] for i in range(n))
    assert int(next(tokens)) == 0
    win = [(int(next(tokens)), int(next(tokens))) for _ in range(n)]
    assert next(tokens, None) is None
    switch = [(i, j) for i, j in combinations(range(n), 2) if win[i] == win[j]]
    assert 2 * len(switch) == n
    costs, scores = set(), []
    for x in range(1 << len(switch)):
        order = list(range(n))
        for i, (l, r) in enumerate(switch):
            if x >> i & 1:
                order[l], order[r] = order[r], order[l]
        assert sorted(order) == list(range(n))
        amount, value, error, cost = first, q, 0, 0
        for i, u in enumerate(order):
            l, r = win[u]
            assert l <= i+1 <= r
            _, o, p, z = fields[u]
            cost += amount * p + o * z
            amount += o
            if i:
                value += gain[order[i-1]][u]
                error += risk[order[i-1]][u]
        assert cost <= budget
        costs.add(cost)
        with localcontext() as ctx:
            ctx.prec = 80
            point = 100 * value / (q + 100*(n-1)) * (-D(cost)/budget - error/500).exp()
            scores.append(point.quantize(D("0.0000000001")))
    assert len(costs) == 1
    return sum(all(s > scores[i ^ (1 << j)] for j in range(len(switch))) for i, s in enumerate(scores))


def intersections():
    total = 0
    for a in range(2, 251):
        middle = set([a // 2, (a+1)//2])
        for d in range(a+1):
            for r in middle:
                for q in middle:
                    twice = r + d - q
                    exists = twice % 2 == 0 and 0 <= twice <= 2*d and 0 <= 2*r-twice <= 2*(a-d)
                    assert exists == ((q-r-d) % 2 == 0)
                    total += 1
    return total


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    expected = {"empty1.in": 7, "empty3.in": 22, "path5.in": 88}
    measured = {}
    for name, data in loading.produce().items():
        raw = (ROOT / name).read_text(encoding="utf8")
        assert data == raw
        if name.endswith(".in"):
            measured[name] = direct(raw)
        else:
            print("Physical checks", json.loads(raw)["counts"])
    assert measured == expected
    print("Reparsed peaks", measured)
    print("Central-layer intersection cases", intersections())
    rows = (ROOT / "SHA256SUMS").read_text(encoding="utf8").splitlines()
    for row in rows:
        digest, name = row.split("  ", 1)
        assert sha256((ROOT / name).read_bytes().replace(b"\r\n", b"\n")).hexdigest() == digest
    print(len(rows), "SHA-256 entries verified")


if __name__ == "__main__":
    main()
