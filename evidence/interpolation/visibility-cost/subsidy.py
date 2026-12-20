"""Paid bonus switches. Deterministic physical witnesses and exact bounds."""

from decimal import Decimal, getcontext
from fractions import Fraction as F
from functools import cache
from hashlib import sha256
from pathlib import Path
import json
import zlib

HERE = Path(__file__).resolve().parent
getcontext().prec = 60
B = 500000


def parameters(R, p, h, bulk=False):
    L = R+2*h-2
    k = L+p
    lower = max(p, (R-2)*(p-1)+1) if bulk else (R-1)*(p-1)+1
    assert 2 <= R and (p >= 2 or (R, p, h) == (125, 1, 63)) and h >= lower and k <= 250
    if R == 2:
        w = [-1]*h + [1]*h
        W = 0
    elif R % 2:
        m = R//2+h-1
        w = [-m-1]*m + [m]*(m+1)
        W = h-1
    else:
        m = R//2+h-2
        w = [-2*m-3]*m + [2*m+1]*(m+1) + [-1]
        W = 2*h-2
    assert sum(w) == 0 and len(w) == L
    t = 4 if (R == 2 or h <= 16) else 1
    return w, W, t


def render(R, p, h, n=500, bulk=False):
    w, W, t = parameters(R, p, h, bulk)
    L, k = len(w), len(w)+p
    assert 2*k <= n
    scale = 50000000 if n == 500 else 500000*(n//6)
    assert not scale*t % 500000
    a = scale*t//500000
    assert a % 4 == 0
    Q = scale-a*sum(max(0, -v) for v in w) - a//4*(2*W+1)
    outs = [0]*n
    factor = p if bulk else 1
    price = (R-2)*factor+1
    for j in range(L):
        outs[2*j] = factor
    for j in range(L, k):
        outs[2*j+1] = price
    base_fee = sum(x*(n-i) for i, x in enumerate(outs))
    rem = (B*factor-base_fee) % factor
    start, adjust = divmod((B*factor-base_fee-rem*price)//factor, n)
    start *= factor
    assert 0 < start <= 200000 and 0 <= adjust < n
    lines = [f"{n} {start} {B*factor}"]

    def show(v, upper):
        assert 0 <= v <= upper
        return f"{v//1000}.{v%1000:03d}" if v else "0"

    for i, o in enumerate(outs):
        value = min(Q, 100000)
        Q -= value
        lines.append(f"{show(value, 100000)} {o} 1 {1+adjust*int(i==0)+rem*int(i==2*L+1)}")
    assert Q == 0
    for risk in (False, True):
        for i in range(n):
            j = i//2
            row = ["0"]*n
            if j < L:
                v = 1+t*w[j] if risk else a*w[j]
                row[i^1] = show(max(0, v if i%2 else -v), 1000 if risk else 100000)
            if L <= j < k:
                row[i^1] = ("1" if i%2 == 0 else "0") if risk else ("100" if i%2 else "0")
            lines.append(" ".join(row))
    lines.append("0")
    for i in range(n):
        lines.append(f"{2*(i//2)+1} {2*(i//2)+2}" if i < 2*k else f"{i+1} {i+1}")
    return ("\n".join(lines)+"\n").encode("ascii")


@cache
def boundary(W, t):
    center = F(2*W+1, 4)
    slope = F(t, B)
    assert (W+1)*slope < F(1, 1000)
    lower = lambda q: ((q-center)*slope)**2 / (2*F(1001, 1000))
    upper = lambda q: ((q-center)*slope)**2 / (2*F(999, 1000))
    gap = min(lower(-1), lower(W+1))-upper(0)
    if W:
        gap = min(gap, lower(0)-upper(W))
    return gap


def bounds(bulk=False):
    rows, gap, maxR, biggest = 0, F(1), 0, F(0)
    for R in range(2, 251):
        for p in range(2, 126):
            lower = max(p, (R-2)*(p-1)+1) if bulk else (R-1)*(p-1)+1
            for h in range(lower, (252-R-p)//2+1):
                w, W, t = parameters(R, p, h, bulk)
                k = len(w)+p
                factor = p if bulk else 1
                price = (R-2)*factor+1
                assert all((len(w)-h-p+j)*factor >= j*price for j in range(1, p+1))
                # If no bonus is prescribed and the assignment is nonzero,
                # one of the prescribed cheap bits is already on.
                assert len(w)-h-p+1 >= R-1
                assert p*price <= len(w)*factor
                assert price <= 50000 and factor <= 200
                assert max(abs(x)*t for x in w) <= 999
                assert max(abs(t*x+1) for x in w) <= 1000
                span = F(t, B)*(sum(max(0, x) for x in w)+F(2*W+1, 4))
                assert span < F(66, 1000)
                assert 2*k <= 500
                assert (factor*len(w)+p*price)*500+(factor-1)*price <= 499500*factor
                rows += 1
                maxR = max(maxR, R)
                gap = min(gap, boundary(W, t))
                biggest = max(biggest, span)
    # Adding the first paid bonus increases the normalized quality by
    # at least 0.002, while reducing the total penalty.
    rho = F(66, 1000)
    bonus = F(2,1000)/(1+rho+F(2,1000)) + F(1,500) - F(maxR-1, B) - rho**2/(2*(1-rho))
    assert gap > F(15,10**12) and bonus > F(1, 1000)
    return dict(count=rows, maxR=maxR, log_margin=str(gap), span=str(biggest), bonus=str(bonus))


def audit(k, R, p, h, raw, bulk=False):
    w, W, t = parameters(R, p, h, bulk)
    L = len(w)
    assert k == L+p
    stream = iter(raw.split())
    def take():
        return int(next(stream))
    def milli():
        a, _, b = next(stream).partition(b".")
        assert 1 <= len(a) <= 3 and a.isdigit() and len(b) <= 3
        return int(a)*1000+int(b.ljust(3,b"0"))
    n, init, limit = take(), take(), take()
    factor = p if bulk else 1
    price = (R-2)*factor+1
    assert 2*k <= n <= 500 and 1 <= init <= 200000 and limit == B*factor
    jobs = [(milli(), take(), take(), take()) for _ in range(n)]
    assert all(0 <= q <= 100000 and 0 <= o <= 50000 and 1 <= p1 <= 10000
               and 1 <= p2 <= 10000 for q, o, p1, p2 in jobs)
    Q = sum(a[0] for a in jobs)
    gain = [milli() for _ in range(n*n)]
    risk = [milli() for _ in range(n*n)]
    assert 0 <= min(gain) and max(gain) <= 100000 and 0 <= min(risk) and max(risk) <= 1000
    assert all(gain[n*i+j] == risk[n*i+j] == 0 for i in range(n) for j in range(n)
               if j != i^1 or i >= 2*k)
    assert take() == 0
    windows = [(take()-1, take()-1) for _ in range(n)]
    assert next(stream, None) is None
    assert all(windows[i] == ((i//2*2, i//2*2+1) if i < 2*k else (i, i)) for i in range(n))
    def judge(s):
        order = [j^((s>>(j//2))&1) for j in range(n)]
        assert sorted(order) == list(range(n))
        tokens, cost, quality, error = init, 0, Q, 0
        for pos, j in enumerate(order):
            assert windows[j][0] <= pos <= windows[j][1]
            _, o, pin, pout = jobs[j]
            cost += tokens*pin+o*pout
            tokens += o
            if pos:
                edge = n*order[pos-1]+j
                quality += gain[edge]
                error += risk[edge]
        score = Decimal(100)*quality/(Q+100000*(n-1))*(-Decimal(cost)/limit-Decimal(error)/B).exp()
        return cost, quality, error, score
    base = judge(0)
    assert base[0] == limit
    full = (1<<k)-1
    assert judge(full)[0] <= limit and judge(full)[3] > base[3]
    if k <= 12:
        cases = range(full+1)
    else:
        cases = sorted({0, full, (1<<L)-1, 1<<L, (1<<(L+1))-1}
                       | {1<<i for i in range(k)}
                       | {((1<<L)-1)^ (1<<i) for i in range(L)})
    good, unfunded = set(), 0
    margin = Decimal(100)
    for s in cases:
        cost, quality, error, score = judge(s)
        q = sum(v for j, v in enumerate(w) if s >> j & 1)
        paid, low = (s >> L).bit_count(), (s & ((1<<L)-1)).bit_count()
        assert cost == limit-factor*low+price*paid
        assert error-base[2] == low+t*q-1000*paid
        expected = low*factor >= price*paid if paid else 0 <= q <= W
        assert (cost <= limit and score >= base[3]) == expected
        assert (cost <= limit and round(score, 10) >= round(base[3], 10)) == expected
        if score != base[3]:
            margin = min(margin, abs(score-base[3]))
        if cost > limit:
            unfunded += 1
        elif expected:
            good.add(s)
    out = dict(k=k, d=h+p, R=R, p=p, h=h, n=n, sha256=sha256(raw).hexdigest(), W=W,
               checked=len(cases), checked_good=len(good), checked_unfunded=unfunded,
               endpoint10=str(round(base[3], 10)), min_checked_gap=f"{margin:.14g}")
    if k <= 12:
        observed = -1
        for j in range(k+1):
            if any(len({m & support for m in good}) < (1<<j) for support in range(1<<k)
                   if support.bit_count() == j):
                break
            observed = j
        seen = {0}
        for r in range(1, k+1):
            todo = list(seen)
            while todo:
                x = todo.pop()
                add = {y for y in good-seen if (x^y).bit_count() <= r}
                seen |= add
                todo.extend(add)
            if full in seen:
                break
        assert r == R and seen == good and observed == h+p
        out["direct"] = dict(d=observed, r=r, all_good=sorted(good))
    return out


def run():
    data = dict(bounds=bounds(), witnesses=[])
    for R, p, h, n in [(2, 2, 2, 12), (3, 2, 3, 18), (4, 2, 4, 24),
                        (2, 83, 83, 500), (3, 49, 100, 500), (4, 36, 106, 500),
                        (82, 2, 84, 500), (83, 2, 83, 500)]:
        raw = render(R, p, h, n)
        k = R+2*h-2+p
        row = audit(k, R, p, h, raw)
        if n <= 24:
            (HERE / f"bonus-{k}.in").write_bytes(raw)
        if k == 249 and R == 2:
            (HERE / "bonus-249.in.zlib").write_bytes(zlib.compress(raw, level=9))
        data["witnesses"].append(row)
        print(k, row["d"], R, row["checked"], row["min_checked_gap"])
    print(data["bounds"])
    (HERE / "subsidy.json").write_bytes((json.dumps(data, indent=2, sort_keys=True)+"\n").encode())
    data = dict(bounds=bounds(True), witnesses=[])
    for R, p, h, n in [(3, 2, 2, 14), (4, 2, 3, 20), (5, 2, 4, 500),
                        (3, 83, 83, 500), (4, 49, 99, 500), (84, 2, 83, 500)]:
        raw = render(R, p, h, n, True)
        k = R+2*h-2+p
        row = audit(k, R, p, h, raw, True)
        if n <= 20:
            (HERE / f"bulk-{k}.in").write_bytes(raw)
        if k == 250 and R == 3:
            (HERE / "bulk-250.in.zlib").write_bytes(zlib.compress(raw, level=9))
        data["witnesses"].append(row)
        print("bulk", k, row["d"], R, row["checked"], row["min_checked_gap"])
    print(data["bounds"])
    (HERE / "bulk.json").write_bytes((json.dumps(data, indent=2, sort_keys=True)+"\n").encode())
    # A separate high-radius extremizer of the trigger-only bound.
    R, p, h = 125, 1, 63
    raw = render(R, p, h, 500, True)
    row = audit(250, R, p, h, raw, True)
    assert len(parameters(R, p, h, True)[0]) == 249
    (HERE / "trigger-125.in.zlib").write_bytes(zlib.compress(raw, level=9))
    (HERE / "trigger-125.json").write_bytes((json.dumps(row, indent=2, sort_keys=True)+"\n").encode())


if __name__ == "__main__":
    assert __debug__
    run()
