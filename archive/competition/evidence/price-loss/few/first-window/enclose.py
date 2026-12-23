"""Rigorous sign and power enclosures for the three initial contact windows."""
from pathlib import Path
from decimal import Decimal, localcontext
import json
import sys
import contact_limit

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parent))
from fixed import I, exp, log, scalar as D


def power(x, n):
    result = D(1)
    while n:
        if n % 2:
            result = result*x
        n //= 2
        x = x*x
    return result


def sigma(T, k):
    t = D(T)
    A = 1-t/(exp(t)-1)
    q = exp(-A)-1+A
    u = T/2
    for _ in range(8):
        y = (u-T).exp()
        u += (1-u-y)/(1+y)
    U = D(u).envelope("1e-35")
    l, r = I(U.lo,U.lo), I(U.hi,U.hi)
    assert (1-l)*exp(t-l) > 1 > (1-r)*exp(t-r)
    def P(x):
        return x*(exp(t-x)-1)/(exp(t)-1)
    base = 1-q/(t*exp(-t))
    pl, ph = P(A), P(U)
    assert 0 < q < pl < ph
    lo = base*power(1-q/pl,k-2)
    hi = base*power(1-q/ph,k-2)
    return q/(1-I(lo.lo,hi.hi))


def hint(t, high, enter):
    seed = (contact_limit.right_critical(t,1)-contact_limit.base(t)[0])/t
    x,b = contact_limit.delta(t,1,high,seed,True)
    x += (t**3/10000)*(1 if high == enter else -1)
    v = (-t).exp()
    for _ in range(8):
        f = 1-b+b*b.ln()-(v+b*x)*(-x).exp()+v
        b -= f/(b.ln()-x*(-x).exp())
    return x,b


def check_point(t, k, side):
    s = sigma(t,k)
    T = D(t)
    v = exp(-T)
    rho = (1-v)/T
    trials = []
    choices = [(False,False)] if side == "before" else [(True,False)] if side == "after" else [(True,True),(False,True)]
    for high, inner in choices:
        x0, b0 = hint(t, high, inner)
        x = D(x0)
        b = D(b0).envelope("1e-35")
        def R(p):
            return 1-p+p*log(p)
        def F(p):
            return R(p)-(v+p*x)*exp(-x)+v
        assert 0 < x < T < 1 and rho < b < 1
        assert F(I(b.lo,b.lo)) > 0 > F(I(b.hi,b.hi))
        a = (1-v-b*x)/(T-x)
        assert v < a < rho
        theta = (b*(1-x)-v)/(b-a)
        assert 0 < theta < 1
        left = theta-(exp(x)-1)/(exp(T)-1)
        right = theta-v*(exp(x)-1)/(a-v)
        delta = R(b)/a-s
        if side == "before":
            assert left < 0 and delta < 0, (k,t,left,delta)
        elif side == "after":
            assert right > 0 and delta > 0, (k,t,right,delta)
        else:
            assert left > 0 > right
            assert (delta < 0 if high else delta > 0), (k,t,delta)
        trials.append(dict(x=str(x0), b=str(b0), left=left.display(18),
                           right=right.display(18), sigma_difference=delta.display(22)))
    if side == "inside":
        assert Decimal(trials[0]["x"]) < Decimal(trials[1]["x"])
    return dict(t=str(t), side=side, sigma=s.display(22), trials=trials)


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    points = json.loads((ROOT/"checks.json").read_text(encoding="utf8"))["finite"]
    assert [r["k"] for r in points] == [64,256,1024]
    out = []
    with localcontext() as ctx:
        ctx.prec = 66
        for row in points:
            lo,hi = Decimal(row["start"]),Decimal(row["stop"])
            shift = (hi-lo)/50
            assert 0 < shift
            times = (lo-shift,lo+shift,hi-shift,hi+shift)
            labels = ("before","inside","inside","after")
            signs = [check_point(t,row["k"],s) for t,s in zip(times,labels)]
            out.append(dict(k=row["k"],width=[str(hi-lo-2*shift),str(hi-lo+2*shift)],points=signs))
    return json.dumps(out,indent=2)+"\n"


if __name__ == "__main__":
    print(main(),end="")
