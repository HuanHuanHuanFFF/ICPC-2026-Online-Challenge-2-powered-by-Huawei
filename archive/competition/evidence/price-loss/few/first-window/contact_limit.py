"""Decimal diagnostics only. All theorems in README.md are analytic."""
from decimal import Decimal as D, localcontext
from functools import lru_cache
import json


@lru_cache(maxsize=512)
def base(t):
    v = (-t).exp()
    p = (1-v)/t
    a = 1-v/p
    q = (-a).exp()-1+a
    return p, v, a, q, p*q


def span(goal, t):
    for _ in range(9):
        p, v, a, q, g = base(t)
        if abs(goal-g) < D("1e-57"):
            break
        slope = p*((1-a)*(t-a)*(1-(-a).exp())-a*q)/t
        t += (goal-g)/slope
    assert abs(base(t)[-1]-goal) < D("1e-48")
    return t


def contact(t, d, high):
    # Directly solve the v-stationarity condition on the chosen side.
    p, v, a, _, _ = base(t)
    left = p*(1-t*d/2)
    z = a/t
    for _ in range(12):
        left = p*(1-t*d*z)
        right = left+p*t*d
        x = t*z
        den = left-v if high else 1-v
        theta = v*(x.exp()-1)/den
        val = right*(1-x)-v-p*t*d*theta
        slope = -p*t*d*(1-x)-right*t-p*t*d*(v*x.exp()*t/den + (theta*p*t*d/den if high else 0))
        if abs(val) < D("1e-57"):
            break
        z -= val/slope
    assert abs(val) < D("1e-50") and 0 < z < 1
    J = (v+right*x)*(-x).exp()-v
    return left, right, J


def right_critical(T, j):
    p, _, _, _, target = base(T)
    b = p+T*T/8
    for _ in range(8):
        res = 1-b+b*b.ln()-target
        if abs(res) < D("1e-57"):
            break
        b -= res/b.ln()
    for _ in range(1, j):
        d = (b-p)/T
        ell = 1-d
        for _ in range(27):
            low, high, value = contact(T*ell, d, True)
            da, db = (value/target-1)/4, (high-b)/T
            if max(abs(da), abs(db)) < D("1e-41"):
                break
            ell -= da-db
            d -= da+db
        assert max(abs(da), abs(db)) < D("1e-34")
        b = low
    return b


def delta(t, j, high, seed, full=False):
    p, _, _, q, _ = base(t)
    d = seed
    for _ in range(52):
        a, b, J = contact(t, d, high)
        T = span(J, t*(1+d))
        r = right_critical(T, j)
        diff = (b-r)/t
        if abs(diff) < D("1e-36"):
            break
        d -= diff
    assert abs(diff) < D("1e-30") and a < p < b
    if full:
        return (1-(-t).exp()-a*t)/(b-a), b
    return 1-q*a/J


def first_finite(k):
    # The scalar stationarity recurrence uses the previous transition diagnostic.
    from pathlib import Path
    import sys
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent/"transitions"))
    from diagnostic import s_coeff
    h = D(2*k).ln()
    for _ in range(10):
        h -= (h+h.ln()-D(2*k).ln())/(1+1/h)
    center = 2*h/k
    width = D(3)/8*h*h/(h+1)/(k*k)

    def location(high):
        def residual(t):
            seed = (right_critical(t, 1)-base(t)[0])/t
            gap = delta(t, 1, high, seed)
            with localcontext() as ctx:
                ctx.prec = 42
                left = 1-base(t)[3]/s_coeff(k-1, t)
            return (left/gap).ln()
        l, r = center, center*(1+1/D(k))
        fl = residual(l)
        for _ in range(10):
            f = residual(r)
            if abs(f) < D("1e-16"):
                break
            l, r, fl = r, r-f*(r-l)/(f-fl), f
        assert abs(f) < D("1e-14")
        return r

    lo, hi = location(False), location(True)
    assert lo < hi
    assert abs((hi-lo)/width-1) < D(".01")
    return dict(k=k, start=format(lo, ".15f"), stop=format(hi, ".15f"),
                width=format(hi-lo, ".12g"), center_ratio=format(lo/center, ".12g"),
                width_ratio=format((hi-lo)/width, ".12g"))


def check(raw, j):
    t = D(raw)
    p = base(t)[0]
    xi = (right_critical(t, j)-p)/t
    low, high = (delta(t,j,k,xi) for k in (False, True))
    assert low > high > 0
    normalized = [2*xi/(t/4)**j, low/(2*xi), high/(2*xi),
                  (low-high)/(xi*xi), (low/high).ln()/(t/4)**j]
    if t <= D(".0001"):
        for v, goal in zip(normalized, map(D, (1,1,1,"1.5",".375"))):
            assert abs(v-goal) < D(".001")
    return dict(t=raw, j=j, ratios=[format(x, ".13f") for x in normalized])


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    with localcontext() as ctx:
        ctx.prec = 66
        data = dict(local=[check(t, j) for j in (1,2,3) for t in (".01", ".001", ".0001")],
                    finite=[first_finite(k) for k in (64,256,1024)])
    return json.dumps(data, indent=2)+"\n"


if __name__ == "__main__":
    print(main(), end="")
