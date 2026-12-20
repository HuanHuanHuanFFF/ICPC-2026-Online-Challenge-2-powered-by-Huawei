"""Closed-interval sign checks for the low branch and the right elasticity."""
from functools import lru_cache
import json
from pathlib import Path
import sys
from decimal import Decimal, localcontext

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from fixed import I, exp, log, scalar as D


def A(t):
    return 1-t/(exp(t)-1)


def rho(t):
    return (1-exp(-t))/t


@lru_cache(maxsize=None)
def point(raw):
    t = D(raw)
    with localcontext() as ctx:
        ctx.prec = 44
        x = Decimal("0.4")
        for _ in range(10):
            h = (x-raw).exp()
            x += (1-x-h)/(1+h)
    u = D(x).envelope("1e-35")
    l, r = I(u.lo, u.lo), I(u.hi, u.hi)
    assert (1-l)*exp(t-l) > 1 > (1-r)*exp(t-r)
    a = A(t)
    assert 0 < a < u < t/2
    c = u*(exp(t-u)-1)/(exp(t)-1)
    return t, a, u, c


def low_cell(l, r):
    t, a, u, _ = point(l)
    T, b, v, c = point(r)
    # The smallest allowed Q is bounded below by Q(t/2).
    q = t/2*exp(-T/2)*(1-exp(-t/2))/(1+exp(-t/2))
    h = (t-a)*(1-exp(-a))/(exp(T)-1)
    R = min((q/(c-q)).lo, (h/(c+h)).lo)
    R = I(R, R)
    difference = ((t-u)-A(t-u)+A(a))/(1-h/c)
    g = max(difference.lo, D(1).lo)
    factor = 1-2*u/t+b/T
    move = T/12 + (v-a)/(1-exp(-t))
    assert R > 0 and factor > 0
    return R*I(g,g)*factor-move


def constants():
    # Variance, the right elasticity weight, and the t<1/2 analytic estimates.
    m = D("1.5")
    v = 1/(m*m)-exp(m)/((exp(m)-1)*(exp(m)-1))
    f = A(m)/m
    g = A(D(2))/2
    assert f*f*(1-f) > D(1)/12
    assert g*g*(1-g) > v
    assert D(".816")*D(".816") < D(2)/3
    assert D(".816")+D(1)/2+D(1)/24+D(1)/120 > exp(1)/2
    assert rho(D(1)) > D(".5")
    assert exp(D("-.5")) > D(".6") and rho(D(".5")) > D(".782")
    assert exp(D("-.25")) > D(".75")
    assert (exp(D(".25"))-1)/(exp(D(".25"))+1) > D(".12")
    return dict(var15=v.display(12), mu15=f.display(12), mu2=g.display(12))


def test(n):
    vals = [Decimal(".5")+Decimal("1.5")*i/n for i in range(n+1)]
    margins = [low_cell(l, r) for l, r in zip(vals, vals[1:])]
    return [q.display(10)[0] for q in margins]


def limiting_count(raw):
    t = D(raw)
    a = A(t)
    u = (exp(a)-1)/a
    v = (exp(t)-exp(a))/(t-a)
    w = ((exp(t)-1)/t-exp(a))/(t-a)
    assert 0 < w < u < v
    lam, mu = -log(u/v), -log(w/u)
    fraction = lam/(lam+mu)
    return dict(t=raw, lam=lam.display(20), mu=mu.display(20),
                fraction=fraction.display(20), jumps=(2*fraction).display(20))


def main():
    if not __debug__:
        raise SystemExit("Assertions must be enabled.")
    data = dict(checks=constants(), margins=test(32),
                limiting=[limiting_count(t) for t in (".998", "1", "1.998", "2")])
    assert all(Decimal(v) > 0 for v in data["margins"])
    return json.dumps(data, indent=2)+"\n"


if __name__ == "__main__":
    print(main(), end="")
