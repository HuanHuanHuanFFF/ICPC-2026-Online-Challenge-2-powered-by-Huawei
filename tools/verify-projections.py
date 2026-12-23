"""Check the 250-switch count model and its t-local closures without input files."""
from fractions import Fraction as F
from math import comb

P, N = 126, 124
B = 850_000_000_000
# log(1+u)-u <= -u^2 / (2(1+max(0,u))) for u > -1, by integration.
q = F(3, 100000)
assert q*q / (2*(1+q)) > F(P+N, B)
cells = [(a, b) for a in range(P+1) for b in range(N+1)]
assert len(cells) == 15875
good = []
for a, b in cells:
    u = q * (62*a - 63*b)
    assert u > -1
    if u == 0:
        good.append((a, b))
    else:
        assert u*u / (2*(1+max(0,u))) > F(a+b, B)
assert good == [(0, 0), (63, 62), (126, 124)]
print('feasible count pairs', good, 'words', sum(comb(P,a)*comb(N,b) for a,b in good))

# A forbidden pattern is mixed (misses both endpoints), and exceeds one
# middle-layer quota. If it is pure up to that quota + 1, append an opposite bit.
def shortest_forbidden(a, b):
    if a+b in (0, P+N):
        return P+N+1
    return min([P+N+1] + [cap+2 for count,cap in
               [(a,63), (P-a,63), (b,62), (N-b,62)] if count>cap])


for t, expected in [(63, 1), (64, 62), (65, 125)]:
    allowed = {z for z in cells if shortest_forbidden(*z) > t}
    interior = allowed - {(0,0), (P,N)}
    assert interior == ({z for z in cells if z not in [(0,0),(P,N)]} if t == 63
                        else {(a,62) for a in range(P+1)} if t == 64 else {(63,62)})
    # Lower bound from distance to the first nonzero word. Matching paths:
    # whole cube; half the negative bits then positives one by one then rest;
    # or jump through any middle-layer word.
    radius = min(a+b for a,b in interior)
    assert radius == expected
    print('t =',t,'radius =',radius)
