"""Differential checks on small fixed domains, independent direct prefix evaluation."""
from decimal import Decimal as D, getcontext
from itertools import permutations, product
from pathlib import Path
from random import Random
import json

from profiles import Graph, Pair

getcontext().prec = 60
HERE = Path(__file__).resolve().parent
SEED = 8410971


def synthetic(n):
    g = Graph.__new__(Graph)
    g.n, g.L, g.B = n, 1, 10**15
    g.arrows, g.windows = [], [(1,n)]*n
    g.Q, g.q = [50000]*n, [1]*n
    g.S, g.R = ([[0]*n for _ in range(n)] for _ in range(2))
    g.O, g.p = [2]*n, [2]*n
    return g


def prefix(w,o,p):
    c, t = 0, 0
    for i in w:
        c += t*p[i]
        t += o[i]
    return c


def fee_check():
    rng = Random(SEED)
    for n in range(2,6):
        a = tuple(range(n))
        extremes = list(product((-1,1), repeat=n))
        grid_p = list(product((1,2,3),repeat=n))
        grid_o = list(product((0,1,2,3),repeat=n))
        trials = dict(n=n, orders=0, signs=0, mixed=0, masks=0, interior=0, boundary=0,
                      boxes=0, checked_points=0)
        for b in permutations(a):
            trials["orders"] += 1
            w = [[(int(i<j)-int(b.index(i)<b.index(j))) for j in a] for i in a]
            for x,y in product(extremes,repeat=2):
                value = prefix(a,x,y)-prefix(b,x,y)
                trials["mixed"] = max(trials["mixed"],abs(value))
                trials["signs"] += 1
                assert abs(value) <= 2*(n*n//4)

            def neutral(weights):
                return tuple(i for i in a if not sum(k*z for k,z in zip(w[i],weights)))
            rows = {neutral(p) for p in grid_p}
            cols = {(neutral(o), tuple(x>0 for x in o)) for o in grid_o}
            for x,(y,mask) in product(rows,cols):
                for j in y:
                    assert len({w[i][j] for i in x if w[i][j]}) <= 1
                inside = sum(abs(w[i][j]) for i in x if mask[i] for j in y)
                edge = sum(abs(w[i][j]) for i in x for j in y)
                assert inside <= (n-2)**2//4 and edge <= n*n//4
                trials["interior"] = max(trials["interior"],inside)
                trials["boundary"] = max(trials["boundary"],edge)
                trials["masks"] += 1
            if a==b:
                continue
            g = synthetic(n)
            g.p = [rng.choice([1,2,3,4,9999,10000]) for _ in a]
            g.O = [rng.choice([0,1,2,3,5,49998,50000]) for _ in a]
            pair = Pair(g,a,b)
            for k in (1,2):
                def samples(values,l,h):
                    def opts(v):
                        low,high = max(l,v-k),min(h,v+k)
                        return range(low,high+1) if n<=3 else (low,high)
                    return list(product(*(opts(v) for v in values)))
                outputs, prices = samples(g.O,0,50000),samples(g.p,1,10000)
                truth = max(prefix(a,o,p)-prefix(b,o,p) for o,p in product(outputs,prices))
                fast = pair.fees(k)
                assert fast["maximum"] == truth
                assert abs(fast["mixed_error"]) <= 2*k*k*(n*n//4)
                trials["boxes"] += 1
                trials["checked_points"] += len(outputs)*len(prices)
        assert trials["mixed"] == 2*(n*n//4)
        if n>=3:
            assert trials["boundary"] == n*n//4
            assert trials["interior"] == (n-2)**2//4
        yield trials


def quality_check():
    # One shared directed edge and two distinct seams, all shifts -1,0,+1.
    rng = Random(SEED)
    checked = zeros = 0
    a,b = (0,1,2),(1,2,0)
    for t in range(9):
        g = synthetic(3)
        g.B = 1500
        fields = [rng.choice([0,1,686,99999,100000]) for _ in range(6)]
        if t==0:
            fields = [0]*6
        if t==1:
            fields = [1]*6
        r = [rng.choice([0,1,165,999,1000]) for _ in a] if t!=1 else [5,5,5]
        g.Q = fields[:3]
        g.S[0][1],g.S[1][2],g.S[2][0] = fields[3:]
        g.R[0][1],g.R[1][2],g.R[2][0] = r
        expected = Pair(g,a,b).qualities(1,"same")
        choices = [range(max(0,v-1),min(h,v+1)+1)
                   for v,h in zip(fields+r,[100000]*6+[1000]*3)]
        low = 1
        best = None
        for q,u,v,i,j,k,s,h,toll in product(*choices):
            x,y = q+u+v+i+j, q+u+v+j+k
            # Equal nominal fees cancel. Direct exponentials use 60 digits.
            sa = x * (-D(s+h)/500000).exp()
            sb = y * (-D(h+toll)/500000).exp()
            low = min(low, int(sa>sb)-int(sa<sb))
            if y:
                ratio = sa/sb
                best = ratio if best is None else min(best,ratio)
            else:
                zeros += 1
            checked += 1
        assert low == expected["sign"]
        x,y = expected["X"]
        if y:
            assert abs(D(x)/y*(-D(expected["dR"])/500000).exp()-best)<D("1e-50")
    return dict(boxes=9, points=checked, zero_denominator_routes=zeros)


if __name__ == "__main__":
    assert __debug__
    result = dict(seed=SEED,fee=list(fee_check()),quality=quality_check())
    print(result)
    (HERE/"small.json").write_bytes((json.dumps(result,indent=2)+"\n").encode())
