"""Price-count transition by geometric bounds, plus local expansion checks."""
from fixed import I, S, exp, log, scalar as D
from scale import constants, power
import json


def deficit(t, d, p, q):
    # For eta=q/(1-d), the next deficit maximizes
    # [P-H-q+dH]/P. The ratio is unimodal by the proof in formula.md.
    e = exp(t)

    def step(x):
        p0 = x*(exp(t-x)-1)/(e-1)
        h0 = (t-x)*(1-exp(-x))/(e-1)
        dp = ((1-x)*exp(t-x)-1)/(e-1)
        dh = ((1+t-x)*exp(-x)-1)/(e-1)
        return dp*(q+(1-d)*h0)-(1-d)*p0*dh, p0, h0

    lo, hi = 0, t.hi
    for _ in range(95):
        mid = (lo+hi)//2
        derivative = step(I(mid, mid))[0]
        if derivative > 0:
            lo = mid
        else:
            assert derivative < 0
            hi = mid
    _, p0, h0 = step(I(lo, hi))
    new = 1-(q+(1-d)*h0)/p0
    coefficient = (new-(1-q/p)*d)/(t*t*t*d*d)
    return coefficient


def main():
    anchors = [(".0001", 198072), (".001", 15204), (".01", 1061), (".05", 149),
               (".1", 62), (".25", 18), (".5", 7), (".75", 4), (".998", 3),
               ("1", 3), ("1.44", 2), ("1.998", 1), ("2", 1)]
    result = []
    for text, k in anchors:
        t = D(text)
        rho, ell, p, c, q = constants(t)
        initial = 1-q/ell
        edge = 1-rho*q/(1-rho+rho*log(rho))
        assert edge > 0
        lo, hi = 1-q/p, 1-q/c
        prev = initial*power(lo, k-2) if k > 1 else None
        curr = initial*power(hi, k-1)
        assert curr < edge
        assert prev is None or prev > edge
        info = dict(t=text, K_plus=k, next_upper=curr.display(16)[1],
                    prev_lower=prev.display(16)[0] if prev else None, threshold=edge.display(16))
        if t <= D(".01"):
            info["deficit_coeff"] = {}
            for v in (".25", ".5", ".75"):
                coeff = deficit(t, D(v), p, q)
                assert -t < coeff*1152-1 < t
                info["deficit_coeff"][v] = coeff.display(12)
            estimate = (log(D(2))-log(t))/(-log(lo)) + D(4)/3 - 17*t/96
            info["real_index_estimate"] = estimate.display(10)
            assert k-1 < estimate < k
        result.append(info)
    return json.dumps(result, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
