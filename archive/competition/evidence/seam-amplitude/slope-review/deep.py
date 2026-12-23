"""Exact clocks on prescribed packet interfaces, no enumeration of giant trees."""
from fractions import Fraction as F
import json


def depth(value, total, full_height):
    """Partial node count in a perfectly bisected pure packet."""
    assert 0 <= value <= total
    if value in (0, total):
        return 0
    r = F(value, total).denominator
    return min(full_height+1, r.bit_length()-1) if r & (r-1) == 0 else full_height+1


def first_stop(height, q, r):
    # Units are one fiftieth of a signed unit.
    a = 15*q
    theta = q
    start = 2*q
    if height < r:
        gross = start
    else:
        grid = a >> r
        gross = (start + grid - 1) // grid * grid
    assert depth(gross, a, height) <= r
    if gross != start:
        assert depth(start, a, height) > r
        assert depth(gross-1, a, height) > r
        assert gross - grid < start
    return gross - theta


def overlap(height, insert_first, r=160):
    # G, H have true masses q. The carrier A is 0.30q, its sibling B
    # 0.80q. N=2q, W=1.90q. H is the FIRST q of N and has no W of its own.
    q = 10000 << height
    theta, z, a, b, n, w = q, 5*q, 15*q, 40*q, 100*q, 95*q
    assert a+b-z == 50*q and n-w == z
    assert F(theta, a) == F(1, 15)
    assert F(2*theta, a) == F(2, 15)
    assert 3000 * (1 << height) * 50 == a
    # A balanced pure companion can have an exact shallow boundary at 1/50.
    assert F(1, 2) ** 4 * F(3, 5) * F(8, 15) == F(theta, 50*q)
    eta = first_stop(height, q, r)
    result = dict(height=height, radius=r, start_depth=depth(2*q, a, height),
                  stop_depth=depth(theta+eta, a, height), first="W" if insert_first else "H",
                  wait_over_q=str(F(eta-theta, 50*q)))
    if eta >= z:
        assert r == 1 and height >= r
        result.update(failed=True, reason="no shallow instant before the W deadline")
        return result
    if height >= 160 and r == 160:
        assert F(eta-theta, 50*q) == F(13, 50 * (1 << 160))
        assert result["stop_depth"] == 160
        assert F(eta-theta, 50*q) < F(1, 400000)
    # Every operation below represents a simultaneous transfer at equal speed.
    # Parent S, W and the three H internal pieces are distinct real carriers.
    capacity = dict(A=a, B=b, S=50*q, W=w, Ha=a, Hb=b, Hn=z, N2=50*q)
    signs = dict(A=1, B=1, S=-1, W=1, Ha=-1, Hb=-1, Hn=1, N2=-1)
    done = {key: 0 for key in capacity}
    trace = []

    def move(x, y, amount):
        assert amount > 0 and signs[x] == -signs[y]
        done[x] += amount
        done[y] += amount
        assert all(done[k] <= capacity[k] for k in done)
        assert sum(signs[k]*done[k] for k in done) == 0
        trace.append([x, y, str(F(amount, 50*q))])

    move("A", "S", theta)
    move("A", "Ha", eta)
    assert done["Ha"] == eta and theta <= eta < 50*q-b
    # At this instant both H and the W insertion have exactly the same
    # priority and the same depth bound. No H transfer consumes a W tick.
    if insert_first:
        assert done["W"] == 0
        trace.append(["park_A", "open_W", "0"])
    else:
        assert depth(done["A"], a, height) <= r
    frozen = done["A"]
    move("Hn", "Ha", z)
    assert done["A"] == frozen and done["W"] == 0
    if not insert_first:
        assert depth(done["A"], a, height) <= r
        trace.append(["park_A", "open_W", "0"])
    move("W", "Ha", a-eta-z)
    move("W", "Hb", b)
    move("W", "N2", w-(a-eta-z)-b)
    assert done["A"] == frozen and done["W"] == w
    move("A", "N2", z-eta)
    assert done["N2"] == 50*q
    assert done["A"]-z == done["S"]
    move("A", "S", a-theta-z)
    move("B", "S", b)
    assert done == capacity
    result.update(failed=False, trace=trace)
    return result


def tower(levels):
    # Net masses shrink by a factor 49. At every level other than the
    # bottom, A=.32, and three halvings give an initial .04 segment.
    p = 10000 * 49 ** levels
    trigger = p
    before, count = 0, 0
    while True:
        assert before + p == trigger  # units 1/50
        assert 16*p + 41*p - 7*p == 50*p
        assert p < 50*p - 41*p and p+7*p < 16*p
        count += 1
        if count > levels:
            break
        child = p // 49
        left = 2*p - 50*child
        assert F(2, 5) <= F(left, 2*p) <= F(3, 5)
        assert F(2, 5) <= F(50*child, 2*p) <= F(3, 5)
        before += left
        p = child
    assert p == 10000 and count == levels + 1
    # The first caller must be the largest. Each suspended side is a fresh N.
    return dict(levels=levels, simultaneously_open=count, direct_ticks_before_last_service=0,
                scale_bits=trigger.bit_length())


def run():
    short = 0
    for height in range(4):
        q = 100 << height
        for r in range(1, 6):
            actual = next(t for t in range(q, 14*q+1) if depth(t+q, 15*q, height) <= r)
            assert actual == first_stop(height, q, r)
            short += 1
    records = [overlap(k, flag) for k in (159, 160, 161, 512, 1024) for flag in (0, 1)]
    negative = overlap(7, 1, 1)
    assert negative["failed"] and not any(row["failed"] for row in records)
    assert 6 * F(17, 20) ** 100 < F(1, 100000)
    assert 2 ** 8 * F(17, 20) ** 60 < 1
    assert 43000 * F(7, 8) ** 128 < F(17, 20)
    return json.dumps(dict(short=short, overlap=records, failed_control=negative,
                           tower=[tower(k) for k in (1, 2, 7, 77, 501)]),
                      indent=2, sort_keys=True) + "\n"


if __name__ == "__main__":
    print(run(), end="")
