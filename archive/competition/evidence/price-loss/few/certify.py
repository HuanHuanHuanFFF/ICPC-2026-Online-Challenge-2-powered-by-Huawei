"""No root iteration is trusted. Check explicit brackets and strict witness rows."""
import json
from fractions import Fraction as F
from pathlib import Path
from fixed import S, I, exp, log, scalar as D

ROOT = Path(__file__).resolve().parent


def envelope_test():
    # For endpoints >=1, bound z by c/(ell+c-q) using the right endpoint.
    # c=max(P) is enclosed by the stationary point of x*(exp(t-x)-1).
    rows = [
        ("0", ".3", ".338", "1", ".5", ".863"),
        (".3", "1", ".680", ".740", ".5", ".632"),
        ("1", "1.4", ".497", ".612", ".5", ".538"),
        ("1.4", "1.6", ".542", ".583", ".5", ".498"),
        ("1.6", "1.8", ".584", ".572", ".5", ".463"),
        ("1.8", "2", ".623", ".563", ".376", ".4323"),
    ]
    result = []
    for raw in rows:
        l, t, z, b, x, p = map(D, raw)
        assert (1-exp(-t))/t > p
        if t <= 1:
            assert exp(t)/4 < z
        else:
            lo, hi = 0, S
            for _ in range(32):
                mid = (lo+hi)//2
                y = I(mid, mid)
                f = (1-y)*exp(t-y)-1
                if f > 0:
                    lo = mid
                else:
                    assert f < 0
                    hi = mid
            u = I(lo, hi)
            c = u*(exp(t-u)-1)/(exp(t)-1)
            a = 1-t/(exp(t)-1)
            q = exp(-a)-1+a
            assert c/(exp(-1)+c-q) < z
        if l > 0:
            tau = min(l, D(1))
            ell = tau*exp(-tau)
            half = l/(2*(1+exp(l/2)))
            lower = half*ell/(ell+half*exp(-l/2))
            assert 1/b-1+log(b) < lower
        if x < D(".5"):
            # x bounds u_l/l; this ratio is nonincreasing in l.
            assert (1-l*x)*exp(l*(1-x)) < 1
        cap = b*(z+(1-z)*x)/p
        assert cap < 1
        result.append(dict(inputs=raw, height_upper=cap.display(12)[1]))
    return result


def coeff(t, hint):
    e = exp(t)
    tau = min(D(1), t)
    ell = tau * exp(-tau)
    bracket = D(hint).envelope("1e-40")
    assert 0 < bracket < tau

    def ratio(x):
        p = x*(exp(t-x)-1)
        h = (t-x)*(1-exp(-x))
        dp = (1-x)*exp(t-x)-1
        dh = (1+t-x)*exp(-x)-1
        return dp*(ell*(e-1)+h)-p*dh, ell*p/(ell*(e-1)+h)

    assert ratio(I(bracket.lo, bracket.lo))[0] > 0
    assert ratio(I(bracket.hi, bracket.hi))[0] < 0
    _, s2 = ratio(bracket)
    return ell, s2


def last(t, b):
    edge = exp(-t)
    if b < edge:
        return 1-edge-b*t
    assert b > edge
    return 1-b+b*log(b)


def stationary(t, a, b, s, mode):
    if mode == "full-time":
        l, H, dx = t, s*exp(t), (exp(t)-1)/(b-a)
    elif mode == "full-quality":
        l, H, dx = -log(s), D(1), (a/s-1)/(b-a)
    else:
        raise ValueError(mode)
    x = (H-s-a*l)/(b-a)
    phi = b*(1-x)-s
    return 1-exp(x)+dx*phi, (s+b*x)*exp(-x)-s, x, l, phi


def interior(t, a, b, hint):
    mode = hint["branch"]
    border = exp(-t)
    if mode == "junction":
        s = border
        assert stationary(t, a, b, border, "full-time")[0] > 0
        assert stationary(t, a, b, border, "full-quality")[0] < 0
        mode = "full-time"
    else:
        s = D(hint["s"]).envelope("1e-40")
        if mode == "full-time":
            assert 0 < s < border
        else:
            assert border < s < a
        assert stationary(t, a, b, I(s.lo, s.lo), mode)[0] > 0
        assert stationary(t, a, b, I(s.hi, s.hi), mode)[0] < 0
    _, gap, x, length, phi = stationary(t, a, b, s, mode)
    assert gap > 0 and 0 < x < length and phi > 0
    return gap, x


def branch_of_exact_prices(t, a, b, mode):
    # Determine the active regime for every price in the reported enclosure.
    border = exp(-t)
    dlow = stationary(t, a, b, border, "full-time")[0]
    if mode == "full-time":
        # A negative phi always rules out a rightward maximizer.
        assert dlow < 0
        return
    assert dlow > 0
    dhigh = stationary(t, a, b, border, "full-quality")[0]
    if mode == "full-quality":
        assert a > border and dhigh > 0
    else:
        assert dhigh < 0 and mode == "junction"


def witnesses(t, price, tables):
    # This proof is independent of the formula for the maximum in a gap.
    assert len(tables) == len(price)+1
    results = []
    for i, table in enumerate(tables):
        rows = [(F(h), F(x)) for h, x in table["rows"]]
        assert len(rows) == (2 if i in (0, len(price)) else 3)
        assert all(0 <= h <= 1 and 0 <= x <= t for h, x in rows)
        h, x = rows[-1]
        if i:
            H, T = rows[-2]
            assert T > x and H-price[i-1]*T > h-price[i-1]*x
        if i < len(price):
            u, v = rows[0]
            assert v < x and u-price[i]*v > h-price[i]*x
        values = [D(u)*exp(-v) for u, v in rows]
        lost = values[-1].lo - max(v.hi for v in values[:-1])
        assert lost > 0
        results.append(lost)
    return results


def one(instance):
    t = D(instance["t"])
    assert 0 < t <= 2
    ell, s2 = coeff(t, instance["second_max_x"])
    certified = []
    for row in instance["prices"]:
        k = row["K"]
        price = list(map(F, row["prices"]))
        assert len(price) == k and k in (1, 2, 3)
        assert all(0 < a < b < 1 for a, b in zip(price, price[1:])) and 0 < price[0] < 1
        points = list(map(D, price))
        gaps = [ell*points[0]]
        roots = []
        for a, b, hint in zip(points, points[1:], row["roots"]):
            gap, x = interior(t, a, b, hint)
            roots.append(dict(branch=hint["branch"], x=x.display(26)))
            gaps.append(gap)
        gaps.append(last(t, points[-1]))
        assert len(gaps) == k + 1
        lower = witnesses(F(instance["t"]), price, row["tables"])
        upper = max(v.hi for v in gaps)
        value = I(min(lower), upper)
        assert upper-min(lower) < S//10**32
        # By the analytic equalization theorem, the first two prices are
        # value/ell and value/s2. The terminal price is pinned by R.
        true_price = [value/ell]
        if k >= 2:
            true_price.append(value/s2)
        if k == 3:
            terminal = points[-1].envelope("1e-30")
            assert last(t, I(terminal.lo, terminal.lo)) > value
            assert last(t, I(terminal.hi, terminal.hi)) < value
            true_price.append(terminal)
        for a, b, root in zip(true_price, true_price[1:], roots):
            branch_of_exact_prices(t, a, b, root["branch"])
        certified.append(dict(K=k, D=value.display(30), points=(100*value).display(28),
                              prices=[p.display(27) for p in true_price], internal=roots,
                              upper_gaps=[v.display(35) for v in gaps],
                              lower_gaps=[I(v, v).display(35)[0] for v in lower]))
    assert [row["K"] for row in certified] == [1, 2, 3]
    return dict(t=instance["t"], ell=ell.display(25), S2=s2.display(25), result=certified)


def main():
    data = json.loads((ROOT / "targets.json").read_text(encoding="utf8"))
    out = dict(cap=envelope_test(), exact=[one(item) for item in data])
    return json.dumps(out, indent=2) + "\n"


if __name__ == "__main__":
    print(main(), end="")
