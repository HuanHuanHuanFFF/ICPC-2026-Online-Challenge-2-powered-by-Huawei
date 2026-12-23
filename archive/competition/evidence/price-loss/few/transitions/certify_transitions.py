"""Enclose the two K=3 changes of branch over the entire real t interval."""
from decimal import Decimal
from functools import lru_cache
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from fixed import I, exp, log, scalar as D
import decimal_hints


def ends(v):
    return I(v.lo, v.lo), I(v.hi, v.hi)


def join(x, y):
    assert x < y
    return I(x.lo, y.hi)


def stationary(t, prev, hint, radius):
    E = exp(t)

    def f(x):
        v = exp(x)
        z = x*(E-v)/(prev*(E-1)*v + (t-x)*(v-1))
        return (1-x)*E-z*(1+t-x)-(1-z)*v, prev*z

    root = D(hint).envelope(radius)
    assert 0 < root < 1 and root < t
    left, right = ends(root)
    assert f(left)[0] > 0 and f(right)[0] < 0
    return root, f(root)[1]


def high_state(sigma, b, length):
    v = exp(-length)
    d = 1-b+b*log(b)
    a = d/sigma
    assert 0 < v < a < b < 1
    x = (1-v-a*length)/(b-a)
    phi = b*(1-x)-v
    assert 0 < x < length and phi > 0
    return ((a-v)*phi-v*(b-a)*(exp(x)-1),
            (v+b*x)*exp(-x)-v-d, a, x)


def high_point(sigma, hints):
    b = D(hints["h"]).envelope("1e-44")
    for q, ell, sign in zip(ends(b), hints["lows"], (-1, 1)):
        ls = D(ell).envelope("1e-50")
        l, r = ends(ls)
        assert high_state(sigma, q, l)[0] < 0 < high_state(sigma, q, r)[0]
        assert high_state(sigma, q, ls)[1]*sign > 0
    length = D(hints["L"]).envelope("1e-40")
    l, r = ends(length)
    assert high_state(sigma, b, l)[0] < 0 < high_state(sigma, b, r)[0]
    _, _, a, x = high_state(sigma, b, length)
    return dict(hi_b=b, hi_a=a, hi_x=x, length=length, v=exp(-length))


@lru_cache(maxsize=None)
def point(decimal_t):
    t = D(decimal_t)
    assert D(".5") <= t <= 2
    hints = decimal_hints.sample(decimal_t, t >= 1)
    tau = min(t, D(1))
    _, sigma = stationary(t, tau*exp(-tau), hints["x2"], "1e-60")
    x, eta = stationary(t, sigma, hints["x3"], "1e-56")
    b = D(hints["b"]).envelope("1e-52")
    l, r = ends(b)
    assert exp(-t) < b < 1
    assert 1/l-1+log(l) > eta > 1/r-1+log(r)
    z = eta/sigma
    rho = (1-exp(-t))/t
    height = b*(z*t + (1-z)*x)/(1-exp(-t))
    u = D(hints["u"]).envelope("1e-56")
    l, r = ends(u)
    assert (1-l)*exp(t-l) > 1 > (1-r)*exp(t-r)
    out = dict(t=t, sigma=sigma, eta=eta, b=b, rho=rho, height=height,
               crit=1-t/(exp(t)-1), u=u)
    if t >= 1:
        out.update(high_point(sigma, hints))
    return out


def low_derivative(left, right):
    t = join(left["t"], right["t"])
    sigma = join(left["sigma"], right["sigma"])
    eta = join(left["eta"], right["eta"])
    b = join(right["b"], left["b"])
    z = eta/sigma
    assert 0 < z < 1
    x = join(left["crit"], right["u"])
    l, r = ends(t)
    xl, xr = ends(x)
    E = join(exp(l), exp(r))
    y = join(exp(xl), exp(xr))
    f = join(1-exp(-xl), 1-exp(-xr))
    H = (t-x)*f/(E-1)
    M = join(l-1+exp(-l), r-1+exp(-r))

    def numerator(ratio):
        # (1-exp(-x)) * E/(E-1)**2 * (x+ratio*(t-1+exp(-t)-x))
        return f*(1+1/(E-1))/(E-1)*(x+ratio*(M-x))

    sp = numerator(sigma*exp(1))/(1+H*exp(1))
    zp = (numerator(z)-z*sp)/(sigma+H)
    ep = (numerator(z)+z*sp*H/sigma)/(1+H/sigma)
    xp = (z*(t-x)+(1-z)*y-(1+t-x-y)*zp)/(E-z+(1-z)*y)
    A = z*t+(1-z)*x
    Ap = z+(1-z)*xp+(t-x)*zp
    rate = Ap/A-1/(E-1)-ep*b/(1-b)
    return rate, sp


def high_derivative(left, right, sp):
    sigma = join(left["sigma"], right["sigma"])
    length = join(left["length"], right["length"])
    b = join(right["hi_b"], left["hi_b"])
    a = join(right["hi_a"], left["hi_a"])
    v = join(right["v"], left["v"])
    m = join(-log(left["hi_b"]), -log(right["hi_b"]))
    w, c = b-a, a-v
    assert 0 < c and 0 < w
    x = join(left["hi_x"], right["hi_x"]).envelope(".04")
    xl, xr = ends(x)

    def at(y):
        return b*(1-y)-v-v*w*(exp(y)-1)/c

    assert at(xl) > 0 > at(xr)
    ex = join(exp(xl), exp(xr))
    theta = v*(ex-1)/c
    assert 0 < theta < 1
    return implicit_rate(sigma, sp, length, a, b, v, x, ex, m)


def implicit_rate(sigma, sp, length, a, b, v, x, ex, m):
    w, c = b-a, a-v
    theta = v*(ex-1)/c
    U, W = theta*(length-x)/ex, (1-theta)*x/ex
    lam = U/(m+W)
    minus_a_prime = a*sp/(sigma+m*lam)
    G = c*b+v*w*ex
    denom = w*(v*c+a*w*theta)+c*G
    A = (length-x)*G+w*theta*(b-v)
    B = c*(w+a*x)+v*w*(1-(1-x)*ex)
    return minus_a_prime*(A+lam*B)/denom


def cover(n):
    rows = []
    for i in range(n):
        left, right = (point(1+Decimal(j)/n) for j in (i, i+1))
        rate, sp = low_derivative(left, right)
        lp = high_derivative(left, right, sp)
        assert rate > D(".11009") and 0 < lp < D(".86391")
        rows.append(dict(cell=i, log_height_rate=rate.display(8), length_rate=lp.display(8)))
    return rows


def constant_checks():
    a = 1-2/(exp(2)-1)
    aa = 1-a/(exp(a)-1)
    C = (1-a)*(2-a)/(a-aa)
    assert C > D("1.074")
    assert a/2 > D(1)/3
    assert 1/(1-exp(D("-.5")))-2 < D(".55")
    assert 1/(2*(1+exp(D(".25")))) > D(".218")
    rho = (1-exp(-2))/2
    assert 1/rho-1+log(rho) > exp(-1)
    assert exp(1)-2 > exp(-1)
    rows = []
    for i in range(4):
        l, r = (point(Decimal(".5")+Decimal(j)/8) for j in (i, i+1))
        bound = l["b"]*(1+r["eta"]/l["sigma"])/(2*r["rho"])
        assert bound < D(".952")
        rows.append(bound.display(10)[1])
    return dict(C2=C.display(15), small_upper=rows)


def endpoint(k, value, rho_case):
    t = D(value)
    assert 0 < t < 2
    tau = min(t, D(1))
    s = tau*exp(-tau)
    if k >= 2:
        h = decimal_hints.sample(Decimal(value), False)
        _, s = stationary(t, s, h["x2"], "1e-60")
        if k == 3:
            _, s = stationary(t, s, h["x3"], "1e-56")
    if rho_case:
        rho = (1-exp(-t))/t
        return 1/rho-1+log(rho)-s
    return exp(t)-1-t-s


def check_endpoints():
    # Each string is the left endpoint; use the next integer multiple of 10**-32.
    values = [
        ("0.73703352024957220021646607669890", "1.75078672268014636757001487725533"),
        ("0.32422753642798103624780776175535", "1.14023635505912993546862672302202"),
        ("0.20681230832519577523235702230123", "0.87368357084179687246644339131059"),
    ]
    result = []
    for k, pair in enumerate(values, 1):
        for j, l in enumerate(pair):
            r = next_decimal(l)
            signs = [endpoint(k, v, j) for v in (l, r)]
            assert signs[0] < 0 < signs[1]
            result.append(dict(k=k, branch=("end", "rho")[j], t=[l, r],
                               residual=[s.display(38) for s in signs]))
    return result


def next_decimal(value):
    a, b = value.split(".")
    assert len(b) == 32
    return a+"."+str(int(b)+1).rjust(32, "0")


def crossing_coefficient(left, right, full_time):
    d = Decimal(left)
    lt, rt = point(d), point(Decimal(right))
    t = join(lt["t"], rt["t"])
    h = decimal_hints.sample(d, False)
    E, v = exp(t), exp(-t)
    ell = exp(-1)
    x2, sigma = stationary(t, ell, h["x2"], "1e-29")

    def slopes(x, z):
        H = (t-x)*(1-exp(-x))/(E-1)
        N = (1-exp(-x))*E/((E-1)*(E-1))*(x+z*(t-1+v-x))
        return H, N

    H, N = slopes(x2, sigma/ell)
    sp = N/(1+H/ell)
    if full_time:
        b = join(rt["b"], lt["b"])
        x, eta = stationary(t, sigma, h["x3"], "1e-26")
        z = eta/sigma
        a = z*b
        H, N = slopes(x, z)
        zp = (N-z*sp)/(sigma+H)
        ep = z*sp+sigma*zp
        xp = (z*(t-x)+(1-z)*exp(x)-(1+t-x-exp(x))*zp)/(E-z+(1-z)*exp(x))
        speed = (z+(1-z)*xp+(t-x)*zp)/(z*t+(1-z)*x)-1/(E-1)-ep*b/(1-b)
        dx, ddx = (E-1)/(b-a), D(0)
    else:
        b = join(rt["hi_b"], lt["hi_b"])
        a = join(rt["hi_a"], lt["hi_a"])
        x = (1-v-a*t)/(b-a)
        speed = 1-implicit_rate(sigma, sp, t, a, b, v, x, exp(x), -log(b))
        dx, ddx = (a/v-1)/(b-a), -a/(v*v*(b-a))
    m = -log(b)
    phi = b*(1-x)-v
    theta = phi/(b-a)
    Fb = m+exp(-x)*((1-theta)*x+theta*(t-x)*m/sigma)
    curvature = exp(-x)*(dx*(exp(x)+b*dx+1)-ddx*phi)
    assert 0 < theta < 1 and 0 < speed and 0 < curvature
    return m*curvature*v*v*speed*speed/(2*Fb)


def last_seam():
    values = ("1.41491066251590438058531558481108", "1.45233643303323301926285903736451")
    rows = []
    coefficients = []
    for i, l in enumerate(values):
        r = next_decimal(l)
        ends_data = [point(Decimal(z)) for z in (l, r)]
        gaps = [z["t"]-z["length"] if i else z["height"]-1 for z in ends_data]
        assert gaps[0] < 0 < gaps[1]
        c = crossing_coefficient(l, r, i == 0)
        coefficients.append(c)
        rows.append(dict(t=[l, r], residual=[g.display(38) for g in gaps],
                         quadratic_gap=c.display(19)))
    assert coefficients[0] > coefficients[1] or coefficients[0] < coefficients[1]
    return rows


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled")
    result = dict(constants=constant_checks(), end=check_endpoints(),
                  seam=last_seam(), cover=cover(32))
    return json.dumps(result, indent=2)+"\n"


if __name__ == "__main__":
    print(main(), end="")
