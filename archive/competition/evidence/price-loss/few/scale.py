"""Rational bounds for the small-t estimates. Uses only fixed input pairs (K,t)."""
from decimal import Decimal, localcontext
from fixed import I, S, scalar as D, exp, log
import json


def power(x, r):
    ans = D(1)
    while r:
        if r % 2:
            ans *= x
        r //= 2
        if r:
            x = x*x
    return ans


def constants(t):
    a = 1-t/(exp(t)-1)
    rho = (1-exp(-t))/t
    q = exp(-a)-1+a
    ell = min(t, D(1))*exp(-min(t, D(1)))
    p = a*(exp(t-a)-1)/(exp(t)-1)
    start, finish = 0, S
    for _ in range(170):
        mid = (start+finish)//2
        v = I(mid, mid)
        slope = (1-v)*exp(t-v)-1
        if slope > 0:
            start = mid
        else:
            assert slope < 0
            finish = mid
    u = I(start, finish)
    c = u*(exp(t-u)-1)/(exp(t)-1)
    assert 0 < q < p < c < ell
    return rho, ell, p, c, q


def terminal(t, eta):
    threshold = exp(t)-1-t
    if eta > threshold:
        return eta*(1-exp(-t))/(t+eta)
    assert eta < threshold
    # A decimal hint for the unique price b, certified by rational signs.
    with localcontext() as ctx:
        ctx.prec = 64
        x = Decimal(eta.lo+eta.hi)/(2*S)
        a, b = Decimal(0), Decimal(1)
        for _ in range(185):
            p = (a+b)/2
            if 1-p+p*p.ln()-p*x > 0:
                a = p
            else:
                b = p
        estimate = D(str((a+b)/2)).envelope("1e-34")
    a, b = I(estimate.lo, estimate.lo), I(estimate.hi, estimate.hi)
    assert exp(-t) < a and b < 1
    assert 1-a+a*log(a) > a*eta
    assert 1-b+b*log(b) < b*eta
    return estimate * eta


def bounds(t, k, params):
    rho, ell, p, c, q = params
    start = 1-q/ell
    z0 = 1-start*power(1-q/p, k-1)
    z1 = 1-start*power(1-q/c, k-1)
    left = terminal(t, q/z0)
    right = terminal(t, q/z1)
    truncated = rho*q/z0
    return I(min(left.lo, truncated.lo), right.hi)


def main():
    out = []
    for n in (10, 100, 1000, 10000):
        t = D(1)/n
        params = constants(t)
        rho, ell, p, c, q = params
        for k in sorted(set([1, 2, 3, n, 4*n] + ([n//4] if n % 4 == 0 else []))):
            value = bounds(t, k, params)
            z = 1-(1-q/ell)*exp(-t*(k-1)/2)
            approx = terminal(t, q/z)
            rel = (value/approx-1)/(t*t)
            assert -5 < rel < 5
            row = dict(t=str(1/n), K=k, D_outer=value.display(16), approx=approx.display(16),
                       rel_over_t2=rel.display(8), ratio_to_g=(value/(rho*q)).display(9))
            if k <= 3:
                first = t/(4*k-2)
                second = (value-first)/(t*t)
                row["second_coefficient"] = second.display(9)
                expected = D(k-5)/(8*(2*k-1))
                assert -t < second-expected < t
            if k == n:
                anticipated = 1/(1-exp(D("-0.5")))
                assert -10*t < value/(rho*q)-anticipated < 10*t
            out.append(row)
    return json.dumps(out, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
