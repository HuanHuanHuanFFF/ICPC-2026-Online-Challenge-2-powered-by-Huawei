"""Independent first ten contacts and tail tests through the price-gap objective."""
from decimal import Decimal as N, localcontext
import json
from fixed import S, I, scalar as D, exp, log
from certify import interior


def bisect(fn, lo, hi):
    for _ in range(220):
        x = (lo+hi)/2
        if fn(x) > 0:
            lo = x
        else:
            hi = x
    return (lo+hi)/2


def phase_constants(t):
    v, e = (-t).exp(), t.exp()
    u = 1-t/(e-1)
    rho = (1-v)/t
    g = rho*(-u).exp()-v
    h = u.exp()
    c = (h-1)/u
    r, s = c*(t-u)/(e-h), c*(t-u)/((e-1)/t-h)
    return v, e, u, rho, g, r, s


def proposal():
    # Hints only: all final root and transition brackets are independently
    # tested below by the two-line intersection loss with integer arithmetic.
    def zero(t):
        _, _, _, _, _, r, s = phase_constants(t)
        return r*s-1

    t = bisect(zero, N("1.53"), N("1.54"))
    v, e, u, rho, g, r, _ = phase_constants(t)
    left = [g*N(1).exp()]
    right = [bisect(lambda b: 1-b+b*b.ln()-g, rho, N(1))]
    for _ in range(9):
        a, b = left[-1], right[-1]

        def slope(x):
            p = x*((t-x).exp()-1)
            h = (t-x)*(1-(-x).exp())
            dp = (1-x)*(t-x).exp()-1
            dh = (1+t-x)*(-x).exp()-1
            return dp*(g*(e-1)+a*h) - p*a*dh

        x = bisect(slope, u, N(1))
        left.append((g*(e-1)+a*(t-x)*(1-(-x).exp())) / (x*((t-x).exp()-1)))

        def residual(x):
            h = x.exp()
            score = (b*x-g*h)/(h-1)
            p = (1-score-b*x)/(-score.ln()-x)
            return (b-p)*(1-h)+(p/score-1)*(b*(1-x)-score), p

        x, y = u, u-N("0.0001")
        for _ in range(22):
            fx, _ = residual(x)
            fy, price = residual(y)
            if abs(fy) < N("1e-60"):
                break
            x, y = y, y-fy*(y-x)/(fy-fx)
        assert abs(fy) < N("1e-55") and rho < price < b
        right.append(price)
    return t, left, right


def hint(t, a, b, mode):
    a, b = N(a.lo)/S, N(b.lo)/S
    if mode == "full-time":
        x = bisect(lambda x: b*((1-x)*(t-x).exp()-1)-a*((1+t-x)*(-x).exp()-1),
                   N(0), N(1))
        score = (b*x+a*(t-x))/(t.exp()-1)
    else:
        def slope(v):
            x = (1-v+a*v.ln())/(b-a)
            return 1-x.exp()+(a/v-1)*max(N(0), b*(1-x)-v)/(b-a)

        score = bisect(slope, (-t).exp(), a)
    return dict(s=format(score, ".58f"), branch=mode)


def constants(t):
    v, e = exp(-t), exp(t)
    u = 1-t/(e-1)
    rho = (1-v)/t
    g = rho*exp(-u)-v
    c = (exp(u)-1)/u
    r, s = c*(t-u)/(e-exp(u)), c*(t-u)/((e-1)/t-exp(u))
    return v, e, u, rho, g, c, r, s


def checked_prices(centre, t, left, right):
    v, e, u, rho, g, c, r, s = constants(t)
    p = [D(format(x, ".52f")).envelope("1e-23") for x in left]
    q = [D(format(x, ".52f")).envelope("1e-23") for x in right]
    low = lambda x: I(x.lo, x.lo)
    high = lambda x: I(x.hi, x.hi)
    assert low(p[0]) < g*exp(1) < high(p[0])
    tail = lambda x: 1-x+x*log(x)
    assert tail(low(q[0])) > g > tail(high(q[0]))
    records = []
    for k in range(1, 10):
        assert p[k-1] < p[k] < rho < q[k] < q[k-1]
        for end, name in ((low, "lower"), (high, "upper")):
            for mode, a, b in [("full-time", end(p[k-1]), end(p[k])),
                               ("full-quality", end(q[k]), end(q[k-1]))]:
                ref = hint(centre, a, b, mode)
                val, _ = interior(t, a, b, ref)
                positive = (name == "upper") == (mode == "full-time")
                assert (val > g) if positive else (val < g)
                records.append(dict(k=k+1, mode=mode, end=name, visible=ref["s"],
                                    loss_minus_g=(val-g).display(30)))
    return p, q, records


def tail_tests(t, p, q):
    v, e, u, rho, g, c, r, s = constants(t)
    z_left, z_right = rho-p[-1], q[-1]-rho
    assert 0 < z_left < D(".0003") and 0 < z_right < D(".0001")
    assert D(".453") < r < D(".454")
    # Left interval. At x=u, the trial b=rho-r*z-z^2 has loss g-P*z^2.
    # Second derivative on [0,1] <= -(rho-z)*exp(-1)*u.
    p0 = u*(exp(t-u)-1)/(e-1)
    dp = ((1-u)*exp(t-u)-1)/(e-1)
    assert p0 > D(".20") and 0 < dp < D(".10")
    assert (rho-D(".0003"))*exp(-1)*u > D(".10")
    # Right interval, with alpha=rho+r*z and beta=rho+z.
    z = I(0, D(".0001").hi)
    A = 1/c
    K = rho/v-1
    for w in [D(".9"), D("1.2")]:
        b = (A+w*z)/v
        low = K*w+r*b-(rho+r*z)*b*b/2
        high = low+(rho+r*z)*b*b*b*z/3
        if w < 1:
            assert high < 0
        else:
            assert low > 0
    # Lower alpha by 4 z^2. At h=Az the residual is now positive.
    b = A/v
    assert 4*(t-u)+(r-4*z)*b-(rho+r*z)*b*b/2 > 0
    assert rho+r*z < D(".512")
    assert v+z*(A+D("1.2")*z) < exp(-u)
    # With the original alpha, F'(u)/z and max F'' on [0,u].
    h_ratio = A + I(D(".9").lo, D("1.2").hi)*z
    val = v+h_ratio*z
    phi_z = 1-u-h_ratio
    vp_z = (1-r)*val/(rho+r*z-val)
    derivative = exp(-u)*phi_z - (1-exp(-u))*vp_z
    assert D("-.36") < derivative < 0 and phi_z < 0
    assert exp(-u)*(rho+z*phi_z) > D(".28")
    assert D(".9")*(1-exp(-u)) > D(".39")
    assert D(".36")*D(".36")/(2*D(".28")) < D(".39")
    # Infinite products at r=1/s.
    assert r + D(".0003") < D(".455")
    r10 = D(1)
    for _ in range(10):
        r10 *= r
    a = z_left/r10
    b = z_right/r10
    aa = I(a.lo, (a*exp(z_left/(D(".545")*r))).hi)
    bb = I((b*(1-4*z_right/(D(".545")*r))).lo, b.hi)
    phase = (log(aa)-log(bb))/(-log(r))
    assert D("1.55") < phase < D("1.57")
    return dict(left_constant=aa.display(10), right_constant=bb.display(10),
                log_s_ratio=phase.display(10))


def main():
    with localcontext() as ctx:
        ctx.prec = 80
        centre, left, right = proposal()
        t = D(format(centre, ".64f")).envelope("1e-58")
        for endpoint in [I(t.lo, t.lo), I(t.hi, t.hi)]:
            *_, r, s = constants(endpoint)
            assert (r*s > 1) if endpoint.lo == t.lo else (r*s < 1)
        p, q, details = checked_prices(centre, t, left, right)
        assert D(".5113125607513") < p[-1] < D(".5113125607914")
        assert D(".5116487319067") < q[-1] < D(".5116487319468")
        result = dict(critical_t=t.display(48), left=[x.display(23) for x in p],
                      right=[x.display(23) for x in q], steps=details,
                      limits=tail_tests(t, p, q))
        return json.dumps(result, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
