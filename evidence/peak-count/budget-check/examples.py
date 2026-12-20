"""Five-switch physical witnesses and a complete angle-by-angle readback."""
from decimal import Decimal as D, getcontext
from hashlib import sha256
from itertools import product
from pathlib import Path
import json
import sys

ROOT = Path(__file__).resolve().parent
getcontext().prec = 70


def encode(case):
    cap = {"quality": 4, "fee": 2, "extra-path": 3, "extra-split": 3}[case]
    base = {"quality": 498, "fee": 1000, "extra-path": 497, "extra-split": 497}[case]
    g = [["0"]*10 for _ in range(10)]
    r = [["0"]*10 for _ in range(10)]
    for i, state in product(range(5), range(2)):
        src, dst = 2*i+state, 2*i+1-state
        high = state if i < 3 else 1-state
        g[src][dst] = str(high)
        r[src][dst] = str(1-state if case == "fee" else high)
    if case.startswith("extra"):
        for left, right in product(range(2), repeat=2):
            # For seam i, left block exits at 2*i+1-left, right enters at 2*i+2+right.
            r[1-left][2+right] = "0.004" if right and not left else "0"
            r[3-left][4+right] = "0" if left and right else "0.004"
            r[7-left][8+right] = "0" if left and right else "0.005"
            if case == "extra-path" and left and right:
                g[5-left][6+right] = r[5-left][6+right] = "0.001"
    c0 = (sum(10000-j % 2 for j in range(10))*200000
          +sum(j*(10000-j % 2) for j in range(10))+10)
    lines = [f"10 200000 {c0+cap}"]
    for j in range(10):
        lines.append(f"{max(0,min(base-100*j,100))} 1 {10000-j%2} 1")
    for matrix in (g, r):
        lines.extend(" ".join(row) for row in matrix)
    lines.append("0")
    lines.extend(f"{2*(i//2)+1} {2*(i//2)+2}" for i in range(10))
    return ("\n".join(lines)+"\n").encode("ascii")


def direct(raw):
    it = iter(raw.decode("ascii").split())
    n, start, budget = [int(next(it)) for _ in range(3)]
    assert n == 10 and 1 <= start <= 200000 and 1 <= budget <= 10**15
    jobs = [[int(next(it)) for _ in range(4)] for _ in range(n)]
    for quality, out, pin, pout in jobs:
        assert 0 <= quality <= 100 and 0 <= out <= 50000 and 1 <= pin <= 10000 and 1 <= pout <= 10000
    base = sum(job[0] for job in jobs)
    gain = [[D(next(it)) for _ in range(n)] for _ in range(n)]
    risk = [[D(next(it)) for _ in range(n)] for _ in range(n)]
    for table, limit in ((gain, 100), (risk, 1)):
        for j, row in enumerate(table):
            assert row[j] == 0 and all(0 <= val <= limit and val.as_tuple().exponent >= -3 for val in row)
    assert int(next(it)) == 0
    windows = [(int(next(it)), int(next(it))) for _ in range(n)]
    assert next(it, None) is None
    assert windows == [(2*(j//2)+1, 2*(j//2)+2) for j in range(n)]
    rows = {}
    for word in product(range(2), repeat=5):
        seq = []
        for j, bit in enumerate(word):
            seq += ([2*j+1, 2*j] if bit else [2*j, 2*j+1])
        assert sorted(seq) == list(range(n))
        tokens, cost = start, 0
        for pos, task in enumerate(seq, 1):
            assert windows[task][0] <= pos <= windows[task][1]
            _, outputs, pin, pout = jobs[task]
            cost += tokens*pin+outputs*pout
            tokens += outputs
        gg = sum(gain[x][y] for x, y in zip(seq, seq[1:]))
        rr = sum(risk[x][y] for x, y in zip(seq, seq[1:]))
        points = D(100)*(base+gg)/(base+100*(n-1))*(-D(cost)/budget-rr/500).exp()
        rows[sum(x << i for i, x in enumerate(word))] = cost, gg, rr, points
    return budget, rows


def read(case):
    path = ROOT/(case+".in")
    if sys.argv[1:] == ["--emit"]:
        path.write_bytes(encode(case))
    raw = path.read_bytes()
    assert raw == encode(case)
    budget, rows = direct(raw)
    grid = D("0.0000000001")
    valid = {x for x, row in rows.items() if row[0] <= budget}
    assert all(rows[x][0] == rows[0][0]+x.bit_count() for x in rows)
    interactions = []
    for i in range(5):
        for j in range(i+1, 5):
            u, v = 1 << i, 1 << j
            delta = {tuple(rows[x][l]+rows[x|u|v][l]-rows[x|u][l]-rows[x|v][l]
                           for l in (0, 1, 2)) for x in rows if not x & (u|v)}
            assert len(delta) == 1
            dc, dg, dr = delta.pop()
            assert not dc
            if dg or dr:
                assert j == i+1
                interactions.append([i+1, str(dg), str(dr)])

    def peaks(test, rounded=False):
        score = {x: rows[x][-1].quantize(grid) if rounded else rows[x][-1] for x in test}
        return {x for x in test if all(score[x] > score[x ^ (1 << i)] for i in range(5)
                                      if x ^ (1 << i) in test)}

    current = peaks(valid)
    assert current == peaks(valid, True)
    if case == "quality":
        assert current == {x for x in rows if (x ^ 24).bit_count() == 2}
    elif case == "fee":
        assert current == {x for x in rows if x.bit_count() == 2}
    else:
        assert current == {x for x in rows if x.bit_count() == 3} | {1, 4}
        assert sum(1 << x for x in current) == 0x16686892
        assert len(peaks(rows)) < 12
    gap = min(rows[x][-1].quantize(grid)-rows[x ^ (1 << i)][-1].quantize(grid)
              for x in current for i in range(5) if x ^ (1 << i) in valid)
    angles = []
    for x in range(32):
        cost, gg, rr, pts = rows[x]
        angles.append(dict(word=format(x, "05b")[::-1], cost=cost, gain=str(gg), risk=str(rr),
                           points=str(pts.quantize(grid)) if x in valid else "invalid",
                           peak=x in current))
    return dict(case=case, sha256=sha256(raw).hexdigest(), budget=budget, active=interactions,
                valid=len(valid), peaks=len(current), peak_mask=hex(sum(1 << x for x in current)),
                without_filter=len(peaks(rows)), gap=str(gap), angles=angles)


if __name__ == "__main__":
    print(json.dumps([read(c) for c in ("quality", "fee", "extra-split", "extra-path")], indent=2))
