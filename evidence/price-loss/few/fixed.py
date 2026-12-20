"""Small outward interval arithmetic. Integer endpoints in units of 10**-76."""
from fractions import Fraction
from math import factorial

S = 10**76


def up(num, den):
    return -((-num)//den)


def scalar(x):
    if isinstance(x, I):
        return x
    assert not isinstance(x, float)
    q = Fraction(x)
    return I(q.numerator*S//q.denominator, up(q.numerator*S, q.denominator))


class I:
    __slots__ = ("lo", "hi")

    def __init__(self, lo, hi):
        assert isinstance(lo, int) and isinstance(hi, int) and lo <= hi
        self.lo, self.hi = lo, hi

    def __neg__(self):
        return I(-self.hi, -self.lo)

    def __add__(self, x):
        v = scalar(x)
        return I(self.lo+v.lo, self.hi+v.hi)

    __radd__ = __add__

    def __sub__(self, x):
        return self + (-scalar(x))

    def __rsub__(self, x):
        return scalar(x) - self

    def __mul__(self, x):
        v = scalar(x)
        z = [a*b for a in (self.lo, self.hi) for b in (v.lo, v.hi)]
        return I(min(z)//S, up(max(z), S))

    __rmul__ = __mul__

    def __truediv__(self, x):
        v = scalar(x)
        assert v.lo > 0
        bounds = [(a*S, b) for a in (self.lo, self.hi) for b in (v.lo, v.hi)]
        return I(min(num//den for num, den in bounds), max(up(num, den) for num, den in bounds))

    def __rtruediv__(self, x):
        return scalar(x) / self

    def __lt__(self, x):
        return self.hi < scalar(x).lo

    def __gt__(self, x):
        return self.lo > scalar(x).hi

    def __le__(self, x):
        return self.hi <= scalar(x).lo

    def __ge__(self, x):
        return self.lo >= scalar(x).hi

    def envelope(self, margin):
        n = scalar(margin).hi
        return I(self.lo-n, self.hi+n)

    def display(self, places=30):
        def exact(v):
            a, b = divmod(abs(v), 10**places)
            return ("-" if v < 0 else "") + str(a) + "." + str(b).rjust(places, "0")
        unit = 10**(76-places)
        return [exact(self.lo//unit), exact(up(self.hi, unit))]

    def __repr__(self):
        return repr(self.display(15))


def exp(x):
    # |x| <= 4. Divide by 32; use a degree-48 Taylor polynomial.
    # The remaining absolute tail is bounded by 2*(1/8)^49/49!.
    x = scalar(x)
    assert -4 <= x <= 4
    assert 2*S < 8**49 * factorial(49)
    y = x/32
    v = scalar(1)
    for k in range(48, 0, -1):
        v = 1 + v*y/k
    v = I(v.lo-1, v.hi+1)
    for _ in range(5):
        v = v*v
    return v


def log_short(x):
    z = (x-1)/(x+1)
    assert 0 <= z <= scalar("0.35")
    # 100 odd terms, geometric tail bounded by 3*(7/20)^201.
    assert 3*S * 7**201 < 20**201
    z2 = z*z
    v = scalar(0)
    for j in range(99, -1, -1):
        v = v*z2 + scalar(1)/(2*j+1)
    v = 2*z*v
    return I(v.lo, v.hi+1)


LN2 = log_short(scalar(2))


def log(x):
    x = scalar(x)
    assert 0 < x <= 2
    n = 0
    while x.lo < S:
        n += 1
        x = 2*x
    return log_short(x)-n*LN2
