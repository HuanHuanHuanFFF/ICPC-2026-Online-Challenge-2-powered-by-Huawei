"""Auxiliary decimal differences, distinct from the interval certificates."""
from decimal import Decimal as D, localcontext
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from propose import propose
import decimal_hints


def show(v):
    return format(v, ".19g")


def gap_difference(edge, direction, target):
    last = D(1)
    rows = []
    for size in ("1e-4", "1e-6", "1e-8"):
        step = D(size)
        t = edge+direction*step
        trial = propose(t)["prices"][-1]
        assert trial["roots"][-1]["branch"] == "junction"
        b = D(trial["prices"][-1])
        actual = 1-b+b*b.ln()
        _, _, price, _, _, sigma = decimal_hints.low(t)
        if direction < 0:
            price, _ = decimal_hints.high(sigma)
        extension = 1-price+price*price.ln()
        ratio = (extension-actual)/(step*step)
        err = abs(ratio-target)
        assert 0 < err < last/50
        last = err
        rows.append(dict(step=size, ratio=show(ratio), error=show(err)))
    return rows


def s_coeff(k, t):
    e = t.exp()
    tau = min(t, D(1))
    prev = tau*(-tau).exp()
    x = 1-t/(e-1)
    for _ in range(1, k):
        for attempt in range(10):
            y = (-x).exp()
            p = x*(e*y-1)
            h = (t-x)*(1-y)
            dp = (1-x)*e*y-1
            dh = (1+t-x)*y-1
            ddp = (x-2)*e*y
            ddh = (x-t-2)*y
            denom = prev*(e-1)+h
            g, dg = denom*dp-p*dh, denom*ddp-p*ddh
            if abs(g) < D("1e-34"):
                break
            x -= g/dg
        else:
            raise ArithmeticError("stationarity not reached")
        prev = prev*p/denom
    return prev


def find(k, center, rho_case):
    def residual(t):
        if rho_case:
            rho = (1-(-t).exp())/t
            rhs = 1/rho-1+rho.ln()
        else:
            rhs = t.exp()-1-t
        return (rhs-s_coeff(k, t))/(t*t)

    x, y = center*D(".99"), center
    f = residual(x)
    for _ in range(12):
        h = residual(y)
        if abs(h) < D("1e-25"):
            return y
        x, f, y = y, h, y-h*(y-x)/(h-f)
    raise ArithmeticError("bracket not resolved")


def thresholds(k):
    J = k-D(7)/36
    L = (D(4)/3).ln()
    base = 2*L/J
    improved = base+(D(1607)/10368-L/36)*(2*L)**2/J**3
    end = find(k, improved, False)
    end_rem = (end-improved)*J**4
    assert abs(end-improved) < abs(end-base)
    Jp = k-D(4)/3
    u = 2*Jp.ln()/Jp
    for _ in range(10):
        u -= (Jp*u-2*(2/u).ln())/(Jp+2/u)
    H = (2/u).ln()
    estimate = u-(H/36+D(17)/96)*u**3/(2*(1+H))
    critical = find(k, estimate, True)
    crit_rem = (critical-estimate)*(1+H)/u**4
    assert abs(critical-estimate) < abs(critical-u)
    return dict(k=k, end=show(end), end_rescaled=show(end_rem),
                rho=show(critical), rho_rescaled=show(crit_rem))


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    with localcontext() as ctx:
        ctx.prec = 76
        left = gap_difference(D("1.41491066251590438058531558481108"), 1,
                              D(".4206316262806937243"))
        right = gap_difference(D("1.45233643303323301926285903736451"), -1,
                               D(".1668145135033864636"))
        ctx.prec = 44
        rows = [thresholds(k) for k in (8, 16, 32, 64, 128)]
        data = dict(left=left, right=right, thresholds=rows)
    return json.dumps(data, indent=2)+"\n"


if __name__ == "__main__":
    print(main(), end="")
