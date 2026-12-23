"""Check the three prescribed routes after adding a fixed prefix, without search."""

import sys
from decimal import Decimal as D, getcontext
from fractions import Fraction
from pathlib import Path

sys.dont_write_bytecode = True
from audit import BUILD, EVIDENCE, ROOT, certify_rounding, sha


BASE = [tuple(map(int,line.split())) for line in (ROOT / EVIDENCE / "linear.in").read_text().splitlines()]
assert BASE[0][:2] == (3,1) and BASE[7:11] == [(0,0,0)]*3 + [(0,)]


def check(n: int) -> str:
    # Existing tasks keep indices 1..3. Prefix tasks have indices 4..n.
    k = n - 3
    budget = BASE[0][2] + k
    prefix = tuple(range(4,n+1))
    windows = [(l+k,r+k) for l,r in BASE[11:]] + [(i,i) for i in range(1,k+1)]
    agents = BASE[1:4] + [(0,0,1,1)]*k
    scores = {(i,j):v for i,row in enumerate(BASE[4:7],1) for j,v in enumerate(row,1)}
    if n == 500:
        case = ROOT / BUILD / "linear-500.in"
        with case.open("w", encoding="ascii", newline="\n") as f:
            print(n,1,budget,file=f)
            for a in agents:
                print(*a,file=f)
            for i in range(1,n+1):
                print(*(scores.get((i,j),0) for j in range(1,n+1)),file=f)
            for _ in range(n):
                print(*([0]*n),file=f)
            print(0,file=f)
            for pair in windows:
                print(*pair,file=f)
    rows = []
    for suffix in ((1,2,3),(1,3,2),(3,1,2)):
        order = prefix + suffix
        assert sorted(order) == list(range(1,n+1))
        tokens, cost = 1, 0
        for t,i in enumerate(order,1):
            l,r = windows[i-1]
            assert l <= t <= r
            _,o,p,out = agents[i-1]
            cost += p*tokens + out*o
            tokens += o
        assert cost <= budget
        quality = D(sum(x[0] for x in agents) + sum(scores.get(e,0) for e in zip(order, order[1:])))
        value = quality/n * (-D(cost)/budget).exp()
        certify_rounding(quality,D(100*n),cost,budget,D(0),value)
        linear = Fraction(quality)/100 - Fraction(cost,budget)
        rows.append((cost,linear,value))
    (cp,lp,p), (cg,lg,g), (cb,lb,b) = rows
    assert (cp,cg,cb) == (1012+k,1022+k,budget)
    assert lb > lg > lp and g > p > b
    return f"n={n} budget={budget} P={p:.12f} G={g:.12f} B={b:.12f} missed={g-p:.12f}"


if __name__ == "__main__":
    getcontext().prec = 75
    (ROOT / BUILD).mkdir(parents=True, exist_ok=True)
    rows = [check(n) for n in range(3,501)]
    lines = [f"sha256 {p.name} {sha(p)}" for p in (
        Path(__file__), ROOT / EVIDENCE / "audit.py", ROOT / EVIDENCE / "linear.in",
        ROOT / BUILD / "linear-500.in",
    )]
    lines.extend((rows[0],rows[-1],"fixed_route_projections=498/498"))
    report = ROOT / BUILD / "lift.txt"
    report.write_text("\n".join(lines)+"\n",encoding="ascii",newline="\n")
    print(report.name,sha(report))
