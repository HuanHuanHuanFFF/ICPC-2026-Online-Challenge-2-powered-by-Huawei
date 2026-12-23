"""Rational checks of the two one-dimensional upper-bound certificates."""
from __future__ import annotations

import json
from fractions import Fraction as F
from pathlib import Path

HERE = Path(__file__).resolve().parent


def expo(t):
    """Enclose exp(-t) by Taylor sums of orders 27 and 26."""
    assert 0 <= t <= 2
    term = high = F(1)
    for j in range(1, 27):
        term = term * (-t) / j
        high += term
    return high - term*t/27, high


def ceiling(a, digits):
    num = (a * 10**digits).__ceil__()
    return f"{num//10**digits}.{num%10**digits:0{digits}d}"


def certify(k, d, zlo, zhi, witness):
    # z = (k-2)*x. Positive-only and multi-item cases use the coarse bound.
    m, l = k-1, k-2
    alpha = F(10_499 + 50_000*(1+d), 500_000_000)
    M = 1/(1+alpha)
    coarse = F(13,100)
    assert all(F(l,max(r,k-r))*(F(1,8*(r-1))+F(1,2*r*(k-r))) < coarse
               for r in range(2,k))
    assert F(1,8) < coarse
    assert F(14142,10000)**2 < 2
    assert F(2,3)*(3-2*F(14142,10000)) < coarse
    assert F(4,5)*F(1,5)/F(9,5) < coarse
    assert F(1,100) < coarse
    assert (1-F(4,5))**2/2 - F(6,1000) - F(4,5)**2/(2*l) > 0
    assert expo(F(1006,1000))[0] / 200 > alpha

    elo, ehi = expo(M+F(6,1000))
    _, price_hi = expo(alpha*M)
    assert F(1,100) < zlo < zhi < F(4,5)
    assert 1-ehi*(1+F(4,5)/l)**l > 0

    def q_bounds(z):
        term = (1+z/l)**l
        return 1-ehi*term, 1-elo*term

    def derivative_sign(z,q):
        return (1-z)*q*q/(1+q/l)-z*z

    q1, q2 = q_bounds(zlo)
    q3, q4 = q_bounds(zhi)
    assert q2 >= q1 > q4 >= q3 > 0
    assert derivative_sign(zlo,q1) > 0 > derivative_sign(zhi,q4)
    upper = F(300,499*l)*zhi*q2/(q2+zlo)*price_hi/(1+zlo/l)**m
    lower = F(witness["gain"][0])
    assert F(300,499*l)*coarse < lower < upper
    assert lower/upper > F(9999,10000)
    return dict(k=k, later_tasks=d, alpha=str(alpha), M=str(M),
                root=[str(zlo),str(zhi)], signs=["positive","negative"],
                other_cases_ceiling=ceiling(F(300,499*l)*coarse,18),
                native_lower=witness["gain"][0], ceiling=ceiling(upper,18),
                relative_gap_ceiling=ceiling(1-lower/upper,12))


def main():
    assert __debug__
    cases = json.loads((HERE/"witnesses.json").read_text("ascii"))
    margin = {e["k"]:e for e in cases["exact_corner_type_checks"]
              if e["family"] == "margin"}
    checks = [
        certify(167,3,F("0.3717433610471"),F("0.3717433610473"),margin[167]),
        certify(250,2,F("0.3718366381501"),F("0.3718366381503"),margin[250]),
    ]
    print(json.dumps(checks,indent=2))
    (HERE/"bounds.json").write_bytes((json.dumps(checks,indent=2)+"\n").encode("ascii"))


if __name__ == "__main__":
    main()
