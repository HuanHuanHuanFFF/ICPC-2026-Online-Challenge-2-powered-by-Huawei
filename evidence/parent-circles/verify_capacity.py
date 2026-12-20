"""Maximum-size fixed fixture. Verify both endpoint cost identities and algebraic bounds."""
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import gzip
import json
import sys

ROOT = Path(__file__).resolve().parent


def penalty48(m,s,x,g,near_zero):
    # 48 times the normalized lower bound, x=twice the absolute imbalance.
    h = m+2
    d = (6*(m-1)*x*x if near_zero else 16*s*(s*s-1) + 24*(m-s)*s*s)
    return 48*s*h*(h+1)-d-12*(2*h+1)*(s-1)*(2*s-x)-3*g*x*x


def fixture(m):
    k,h,cut = 2*m, m+2, 2*(m//2)
    units = 3*m*h*(h+1) - m*(m*m-1)
    g = 2*(1 + units//(6*((m*m)//4)))
    r = (m-cut//2)*g + (h+1)%2
    price = [0]+[1+m*int((i<=k and i%2 == 1) or (i>=k and i%2 == 0)) for i in range(1,2*k)]
    height = [0]+[h+(i%2) for i in range(1,k+1)]
    total = [0]
    for i in range(1,k+1):
        a,rem = divmod(height[i]*(r+i+g*int(i>cut)), 2)
        assert rem == 0
        total.append(a)
    output = [0]*(2*k)
    for i in range(1,k):
        diff = total[i]-total[i+1]
        output[i] = max(0,diff)
        output[i+k] = max(0,-diff)
    output[k] = total[1]-sum(output[:k])
    if m == 125:
        price.append(1)
        output.append(0)
    assert len(output) == len(price) <= 501
    assert all(1 <= p <= 10000 for p in price[1:])
    assert all(0 <= o <= 50000 for o in output[1:])
    for i in range(1,k+1):
        assert sum(price[i:i+k]) == m*height[i]
        assert sum(output[i:i+k]) == total[i]
    return price, output, g, r, h, cut


def order(m, selected):
    live, k = 4*m, 2*m
    opens = {i-1 for i in selected}
    word = []
    current = 0
    while True:
        current = (current + 1 + k*int(current%k in opens))%live
        if current == 0:
            break
        word.append(current)
    assert (len(word) == live-1) == (len(opens)%2 == 0)
    if m == 125:
        word.append(live)
    return word


def fee(tasks, price, output):
    assert sorted(tasks) == list(range(1, len(price)))
    # Charge each output to its own output price 1 and to all downstream input prices.
    cost, prices = sum(price), 0
    for v in reversed(tasks):
        cost += output[v]*(1+prices)
        prices += price[v]
    assert 0 < cost <= 10**15
    return cost


def check(m):
    p, o, g, r, h, cut = fixture(m)
    k = 2*m
    old = fee(order(m,()),p,o)
    end = fee(order(m,range(1,k+1)),p,o)
    assert 6*(end-old) == m*(3*m*h*(h+1)-m*(m*m-1)-3*g*((m*m)//4)) < 0
    endpoint_minimum = []
    grid = 0
    for s in range(1,m):
        assert 2*h*(h-1) >= (s-1)*(2*h+3)
        for mode, lo, hi in ((True, 0, s), (False, s, 2*s)):
            a,b = penalty48(m,s,lo,g,mode), penalty48(m,s,hi,g,mode)
            assert a > 0 and b > 0, (m,s,mode,a,b)
            endpoint_minimum.append(min(a,b))
            for x in range(lo, hi+1):
                assert penalty48(m,s,x,g,mode) >= min(a,b)
                grid += 1
    tested = [0,0]
    def check_mask(chords):
        tasks = order(m,chords)
        tested[len(chords)%2] += 1
        if len(chords)%2:
            return
        s = len(chords)//2
        if 0 < s < m:
            actual = fee(tasks,p,o) - old
            d = abs(sum((x%2)-(y%2) for x,y in zip(chords[::2],chords[1::2])))
            assert 96*actual >= m*penalty48(m,s,2*d,g,2*d<=s) > 0
    if m <= 8:
        for t in range(k+1):
            for subset in combinations(range(1,k+1),t):
                check_mask(subset)
    else:
        if m == 125:
            for pair in combinations(range(1,k+1),2):
                check_mask(pair)
        for s in range(1,m):
            check_mask(tuple(range(1,s+1)) + tuple(range(k-s+1,k+1)))
    return {"m":m, "tasks":len(p)-1, "G":g, "R":r, "H":h, "cut":cut,
            "old":old, "new":end, "p_max":max(p), "o_max":max(o),
            "lower_gap_ceil":(m*min(endpoint_minimum)+95)//96,
            "grid_checks":grid,"endpoints":4*(m-1),
            "masks_even_odd":tested, "exhaustive":m <= 8}


def run(write):
    rows = [check(i) for i in range(2,126)]
    p,o,*_ = fixture(125)
    n = len(p)-1
    txt = [f"{n} 1 {rows[-1]['old']}"]
    txt.extend(f"1 {o[t]} {p[t]} 1" for t in range(1,n+1))
    txt.extend(["0 "*(n-1)+"0"]*(2*n))
    txt += ["0"] + [f"1 {n}"]*n
    raw = ("\n".join(txt)+"\n").encode("ascii")
    dest = ROOT/"isolated-500.in.gz"
    if write:
        with dest.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    assert gzip.decompress(dest.read_bytes()) == raw
    last = rows[-1]
    return {"summary":{"cases":len(rows), "all_bound_endpoints":sum(r["endpoints"] for r in rows),
            "all_grid_checks":sum(r["grid_checks"] for r in rows),
            "full_masks":sum(sum(r["masks_even_odd"]) for r in rows if r["exhaustive"]),
            "limited_masks":sum(sum(r["masks_even_odd"]) for r in rows if not r["exhaustive"]),
            "last":last, "max_output":max(r["o_max"] for r in rows)},
            "largest":{"sha256_unpacked":sha256(raw).hexdigest(),
                       "old":order(125,()),"new":order(125,range(1,251))},
            "checks":rows}


if __name__ == "__main__":
    print(json.dumps(run(write=sys.argv[1:] == ["--write-new-fixture"]),indent=2))
