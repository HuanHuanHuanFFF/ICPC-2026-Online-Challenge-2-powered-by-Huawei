"""Synthetic full-interlacement fixtures. Only the declared masks are measured."""
from hashlib import sha256
from itertools import combinations
from pathlib import Path
import gzip
import json
import sys

ROOT = Path(__file__).resolve().parent


def data(m):
    n, k = 4*m-1, 2*m
    h = 3*m//2
    jump = 1 + (12*h*(h+1)-4*(m*m-1))//(3*m)
    price = [0] + [5 if (i <= k and i%2 == 1) or (i >= k and i%2 == 0) else 1
                   for i in range(1,n+1)]
    height = [0] + [h+(i%2) for i in range(1,k+1)]
    total = [0] + [height[i]*(jump+i+jump*(i>m)) for i in range(1,k+1)]
    output = [0]*(n+1)
    for i in range(1,k):
        output[i] = max(total[i]-total[i+1], 0)
        output[i+k] = max(total[i+1]-total[i], 0)
    output[k] = total[1] - sum(output[1:k])
    assert all(1 <= p <= 5 for p in price[1:])
    assert all(0 <= o <= 48867 for o in output[1:])
    assert output[k] == jump+h+1+m*m//2
    for i in range(1,k+1):
        assert sum(price[i:i+k]) == 4*height[i]
        assert sum(output[i:i+k]) == total[i]
    return price, output, height, jump


def route(k, chosen):
    # Sentinel plus n=2k-1 tasks. Tail i-1 pairs with tail i-1+k.
    after = list(range(1,2*k))+[0]
    for i in chosen:
        a,b = i-1, i-1+k
        after[a], after[b] = after[b], after[a]
    v, word = after[0], []
    while v != 0:
        word.append(v)
        v = after[v]
    assert (len(word)==2*k-1) == (len(chosen)%2 == 0)
    return word


def fee(word, price, out):
    assert sorted(word) == list(range(1,len(price)))
    tokens, amount = 1, 0
    for task in word:
        amount += tokens*price[task] + out[task]
        tokens += out[task]
    assert 1 <= amount <= 10**15
    return amount


def raw_input(price, out, budget):
    n = len(price)-1
    rows = [f"{n} 1 {budget}"] + [f"1 {out[i]} {price[i]} 1" for i in range(1,n+1)]
    rows += [" ".join(["0"]*n)]*(2*n) + ["0"] + [f"1 {n}"]*n
    return ("\n".join(rows)+"\n").encode("ascii")


def bound12(m,h,jump,s,d):
    return (12*s*h*(h+1) - 4*s*(s*s-1) - 6*(m-s)*s*s
            - 6*(2*h+1)*(s-1)*(s-d) - 3*jump*d*d)


def check(m):
    prices, outputs, height, jump = data(m)
    k, h = 2*m, 3*m//2
    old = route(k, ())
    new = route(k, range(1,k+1))
    budget = fee(old, prices, outputs)
    end = fee(new, prices, outputs)
    assert new == [(k+1)*j % (2*k) for j in range(1,2*k)]
    assert 3*(end-budget) == bound12(m,h,jump,m,m) < 0
    endpoints = []
    for s in range(1,m):
        assert 2*h*(h-1) >= (s-1)*(2*h+3)
        extremes = [bound12(m,h,jump,s,d) for d in (0,s)]
        assert min(extremes) > 0
        for d in range(s+1):
            assert bound12(m,h,jump,s,d) >= min(extremes)
        endpoints.append(extremes)
    exhaustive = m <= 8
    checked = [0,0]
    def examine(chosen):
        order = route(k, chosen)
        checked[len(chosen)%2] += 1
        if len(chosen)%2:
            return
        s = len(chosen)//2
        change = fee(order,prices,outputs) - budget
        if 0 < s < m:
            assert change > 0
        d = abs(sum(height[a]-height[b] for a,b in zip(chosen[::2],chosen[1::2])))
        assert 3*change >= bound12(m,h,jump,s,d)
        # Independent evaluation of the alternating prefix identity.
        alt = sum(height[x]*(-1)**i for i,x in enumerate(chosen))
        prefix = exact = 0
        for i,(a,b) in enumerate(zip(chosen, chosen[1:])):
            prefix += height[a]*(-1)**i
            step = b-a+jump*(a<=m<b)
            exact += step*prefix*(prefix-alt)
        assert change == 4*exact
    for a,b in combinations(range(1,k+1),2):
        examine((a,b))
    if exhaustive:
        for t in range(k+1):
            if t != 2:
                for chosen in combinations(range(1,k+1),t):
                    examine(chosen)
    else:
        for s in range(2,m+1):
            examine(tuple(range(1,s+1)) + tuple(range(k-s+1,k+1)))
    return {"m":m, "n":2*k-1, "H":h, "G":jump, "budget":budget,
            "full_cost":end, "minimum_slack_certificate_times_three":min(map(min,endpoints)),
            "maximum_output":max(outputs), "exhaustive":exhaustive, "direct_mask_counts":checked,
            "proper_single_by_proof":2**(k-1)-2, "all_s_endpoints_times_three":endpoints}


def small_seven():
    p = [0,2,1,2,1,1,1,1]
    o = [0,192,96,192,96,101,591,0]
    costs = [fee(route(4, t),p,o) for j in (0,2,4) for t in combinations(range(1,5),j)]
    assert costs[-1] == costs[0]-51 and min(costs[1:-1]) > costs[0]
    return {"price":p[1:], "output":o[1:], "empty_pairs_full_costs":costs}


def run(write=False):
    checks = [check(m) for m in range(2,65,2)]
    prices, outputs, _, _ = data(64)
    budget = checks[-1]["budget"]
    assert checks[-1]["full_cost"] == budget-1280
    raw = raw_input(prices,outputs,budget)
    file = ROOT/"isolated-255.in.gz"
    if write:
        with file.open("xb") as f:
            f.write(gzip.compress(raw,mtime=0))
    assert gzip.decompress(file.read_bytes()) == raw
    return {"summary":{"instances":len(checks), "full_masks":sum(sum(r["direct_mask_counts"])
                      for r in checks if r["exhaustive"]),
                      "limited_masks":sum(sum(r["direct_mask_counts"]) for r in checks if not r["exhaustive"]),
                      "bound_endpoints":sum(2*(r["m"]-1) for r in checks)},
            "seven":small_seven(), "largest":{"sha256_unpacked":sha256(raw).hexdigest(),
                "price":prices[1:], "output":outputs[1:],"old":route(128,()),
                "new":route(128,range(1,129))}, "checks":checks}


if __name__ == "__main__":
    print(json.dumps(run(write=sys.argv[1:] == ["--write-new-fixture"]),indent=2))
