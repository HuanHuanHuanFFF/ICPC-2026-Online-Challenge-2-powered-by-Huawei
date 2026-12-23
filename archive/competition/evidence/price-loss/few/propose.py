"""Generate decimal hints and rational witness tables. Not part of the proof checker."""
from decimal import Decimal as D, localcontext
import json

SAMPLES = ("0.01", "0.25", "0.998", "1", "1.44", "1.998", "2")


def fmt(x):
    return format(D(x), ".46f").rstrip("0").rstrip(".")


def bisect_down(fn, left, right):
    for _ in range(215):
        mid = (left + right) / 2
        if fn(mid) > 0:
            left = mid
        else:
            right = mid
    return (left + right) / 2


def propose(t):
    zero, one = D(0), D(1)
    e, q = t.exp(), (-t).exp()
    tau = min(one, t)
    first = tau * (-tau).exp()

    def coeff(prev):
        def secant(x):
            p = x * ((t-x).exp()-1)
            h = (t-x) * (1-(-x).exp())
            dp = (1-x)*(t-x).exp()-1
            dh = (1+t-x)*(-x).exp()-1
            return p, h, dp, dh

        def diff(x):
            p, h, dp, dh = secant(x)
            return dp*(prev*(e-1)+h) - p*dh

        x = bisect_down(diff, zero, tau)
        p, h, _, _ = secant(x)
        return prev*p/(prev*(e-1)+h), x

    def last(b):
        length = min(t, -b.ln())
        return 1-b*length-(-length).exp(), length

    def balance(coeff):
        b = bisect_down(lambda y: last(y)[0]-y*coeff, zero, one)
        return b

    def middle(a, b):
        def at(s, branch):
            if branch == "full-time":
                length, height = t, s*e
                dx = (e-1)/(b-a)
            else:
                length, height = -s.ln(), one
                dx = (a/s-1)/(b-a)
            x = (height-s-a*length)/(b-a)
            val = (s+b*x)*(-x).exp()-s
            phi = b*(1-x)-s
            return 1-x.exp()+dx*max(zero, phi), (val, x, s, length, height, phi, branch)

        if at(q, "full-time")[0] < 0:
            sl = bisect_down(lambda s: at(s, "full-time")[0], zero, q)
            return at(sl, "full-time")[1]
        if a <= q or at(q, "full-quality")[0] <= 0:
            val, x, _, _, _, phi, _ = at(q, "full-time")[1]
            return val, x, q, t, one, phi, "junction"
        sh = bisect_down(lambda s: at(s, "full-quality")[0], q, a)
        return at(sh, "full-quality")[1]

    c2, x2 = coeff(first)
    c3, _ = coeff(c2)
    p1, p2 = balance(first), balance(c2)
    # Solve for the last price using the envelope derivative.
    p3 = balance(c3)
    for _ in range(14):
        d, length = last(p3)
        a = d / c2
        val, x, s, upper, H, phi, branch = middle(a, p3)
        derivative = (-x).exp() * (x+phi*((upper-x)*length/c2-x)/(p3-a)) + length
        if abs(val-d) < D("1e-59"):
            break
        p3 -= (val-d)/derivative
    assert abs(val-d) < D("1e-54")
    groups = [[p1], [p2*c2/first, p2], [d/first, d/c2, p3]]
    ans = []
    eps = D("1e-34")
    for prices in groups:
        witnesses = [dict(rows=[["0", "0"], [fmt(prices[0]*tau-eps), fmt(tau)]])]
        roots = []
        for a, b in zip(prices, prices[1:]):
            val, x, s, length, H, _, branch = middle(a, b)
            roots.append(dict(s=fmt(s), branch=branch))
            witnesses.append(dict(rows=[[fmt(s), "0"], [fmt(H), fmt(length)],
                                        [fmt(s + b*x - eps), fmt(x)]]))
        d, length = last(prices[-1])
        witnesses.append(dict(rows=[["1", fmt(length)], [fmt(1-prices[-1]*length-eps), "0"]]))
        ans.append(dict(K=len(prices), prices=list(map(fmt, prices)), roots=roots, tables=witnesses))
    return dict(t=fmt(t), prices=ans, second_max_x=fmt(x2))


def main():
    with localcontext() as ctx:
        ctx.prec = 76
        data = [propose(D(t)) for t in SAMPLES]
    return json.dumps(data, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
