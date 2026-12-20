"""Verify the listed layer certificates by integer arithmetic on fixed tables."""
import csv
import io
import json
from fractions import Fraction as F
from math import comb, lcm, prod
from pathlib import Path
import fixtures

HERE = Path(__file__).resolve().parent
U = 10**128


def expo(a, b):
    """Enclose exp(-a/b) by its 113th and 112th Taylor sums. Endpoints scaled by U."""
    assert 0 <= a <= 2*b and b > 0
    num = den = term = 1
    for j in range(1,113):
        term *= -a
        num = num*j*b + term
        den *= j*b
    lo = U*(num*113*b-term*a)//(den*113*b)
    hi = -(-U*num//den)
    assert 0 <= lo <= hi <= lo+2
    return lo,hi


def mul(k, bounds):
    a,b = bounds
    return (k*a,k*b) if k >= 0 else (k*b,k*a)


def add(a,b):
    return a[0]+b[0],a[1]+b[1]


def signed_columns(nodes):
    """Barycentric weights, scaled to integers, with a direct check of the null relation."""
    assert sorted(set(nodes)) == nodes
    den = [prod(abs(x-y) for y in nodes if y != x) for x in nodes]
    L = lcm(*den)
    w = [(-1)**i*(L//a) for i,a in enumerate(den)]
    v = w
    for _ in range(len(nodes)-1):
        assert sum(v) == 0
        v = [x*y for x,y in zip(nodes,v)]
    assert abs(sum(v)) == L
    return L,w


def certify(nodes, values):
    """Return the maximum absolute expectation difference in the input scale."""
    L,w = signed_columns(nodes)
    S = sum(map(abs,w))
    T = (0,0)
    for x,a in zip(nodes,w):
        T = add(T,mul(a,values[x]))
    assert T[0]*T[1] > 0
    E = mul(1 if T[0] > 0 else -1,T)
    # The highest coefficient of the interpolant is zero by the definition of T.
    # At each selected node the signed residual is exactly +/- T/S.
    terms = [mul(a*(-1)**(len(nodes)-1),add(mul(S,values[x]),mul(-1 if a>0 else 1,T)))
             for x,a in zip(nodes,w)]
    extra = []
    for x,fx in enumerate(values):
        if x in nodes:
            continue
        total = prod(x-y for y in nodes)
        res = mul(S*L,fx)
        for y,v in zip(nodes,terms):
            res = add(res,mul(-(total//(x-y)),v))
        assert max(map(abs,res)) <= L*E[0], (len(nodes)-2,x)
        if max(map(abs,res)) == L*E[0]:
            extra.append(x)
    return (F(2*E[0],S), F(2*E[1],S)), extra, w


def gate(k):
    return [(int(2*i<k),)*2 for i in range(k+1)]


def direct(k, base, budget):
    # A nonconstant gain and risk on the old/right-item pair. Zero on a budget failure.
    rows = []
    for j in range(k+1):
        if base+j > budget:
            rows.append((0,0))
        else:
            p = expo(500000*(base+j)+budget*j, 500000*budget)
            g = 49900000-j
            rows.append((p[0]*g//499000,-(-p[1]*g//499000)))
    return rows


def mixed():
    # The mixed difference of two quality and two risk states, divided by 4.
    a,b = expo(121,500)
    rows = []
    for j in range(84):
        if j>41:
            rows.append((0,0))
        else:
            y,z = expo(11044+j,11085)
            den = 4*499*U
            rows.append(((U-b)*y*13100//den, -(-(U-a)*z*13100//den)))
    return rows


def print_interval(pair, digits=16):
    den = 10**digits
    a,b = pair
    u,v = (a*den//U), -((-b*den)//U)
    assert v-u <= 1
    return [f"{n//den}.{n%den:0{digits}}" for n in (u,v)]


def all_degrees():
    layers = json.loads((HERE/"layers.json").read_bytes())
    rows = []
    for k,values in ((167,direct(167,42250,42333)),(83,mixed())):
        step = gate(k)
        start = 1 if k==167 else 0
        for degree in range(start,k):
            if degree:
                obj = layers[str(k)][str(degree+(degree%2))]
                active = obj["levels"]
                assert active == [k-j for j in active[::-1]]
                nodes = ([a for a in active if a!=obj["odd_omit"]] if degree%2 else active)
            else:
                nodes = [0,42]
            assert len(nodes)==degree+2 and min(nodes)>=0 and max(nodes)<=k
            if degree:
                bounds, other, weights = certify(nodes,values)
                assert not other
            else:
                # For d=2 of the three-factor chart, every inadmissible layer ties
                # at the lower endpoint. The constant approximation uses the midrange.
                assert k==83 and values[42]==(0,0) and all(0<=a<=b<values[0][0] for a,b in values[1:])
                bounds = tuple(map(F,values[0]))
            if k==167:
                passgap, _, _ = certify(active[-degree-2:],step)
                assert passgap[0]==passgap[1]
                signed_pass = F(2*sum(a for a,j in zip(weights,nodes) if j<=83),
                                sum(map(abs,weights)))
                assert abs(signed_pass) <= passgap[0]
                extra = [str(passgap[0]),str(abs(signed_pass)),int(abs(signed_pass)==passgap[0])]
            else:
                # Given all three bivariate laws, the two pass rates are identical.
                extra = ["0","0",1]
            rows.append(["separated" if k==167 else "three", degree if k==167 else degree+2,
                         len(nodes), *print_interval(bounds), *extra])
    text = io.StringIO()
    w = csv.writer(text,delimiter="\t",lineterminator="\n")
    w.writerow("family d layers gap_lo gap_hi max_pass_gap pass_gap_at_point_max simultaneous".split())
    w.writerows(rows)
    return text.getvalue().encode("ascii")


def parity():
    rows = []
    for k,base in ((167,42250),(250,63000)):
        t = (k-1)//2
        # Even orientation minus odd orientation. Check the two neighboring budgets.
        for limit in (t,t+1):
            budget = base+limit
            values = direct(k,base,budget)
            w = [(-1)**i*comb(k,i) for i in range(k+1)]
            imbalance = sum(w[:limit+1])
            assert imbalance == (-1)**limit*comb(k-1,limit)
            total = (0,0)
            for v,a in zip(values,w):
                total = add(total,mul(a,v))
            assert total[0]*imbalance>0 and total[1]*imbalance>0
            gap = mul(1 if imbalance>0 else -1,total)
            rows.append(dict(pairs=k, budget=budget, even_minus_odd=str(F(imbalance,2**(k-1))),
                             absolute_score_gap=print_interval([F(x,2**(k-1)) for x in gap])))
    return (json.dumps(rows,indent=2)+"\n").encode()


def largest_level(k):
    return F(comb(k-1, (k-1)//2),2**(k-1)) if k else F(2)


def universal():
    """Only numerical inequalities in the proof for all 166-observation binary panels."""
    reciprocal = sum(-(-10**10//(2*j+1)) for j in range(1,10001))
    assert F(reciprocal,10**10) < F(4587,1000)
    D = lambda k: (F(1000*k*k,4587) - k)/2
    inv_e = F(expo(1,1)[1],U)
    rows,limits = [], []
    for k in (167,166):
        m = largest_level(k)
        hinge = [F(comb(k-2,i),2**(k-2))/(D(k)+i) for i in range(k-1)]
        best = max(hinge)
        assert hinge.index(best)==82
        tail = largest_level(k-2)/(4*D(k)*D(k-1))
        raw = 100*(inv_e*(m+best/2)+tail)
        limit = raw/2**(167-k)
        rows.append(dict(free=k, min_factor=str(D(k)), hinge_level=82,
                         raw_cap_after_pins=print_interval((limit*U,limit*U))))
        limits.append(limit)
    other = max(100*largest_level(k)/2**(167-k) for k in range(166))
    assert max(other,limits[1]) < limits[0]
    candidates = []
    for delta in fixtures.TRIALS:
        p = fixtures.prices(delta)
        assert len(p)==167 and p==sorted(p,reverse=True)
        assert all(1<=v<=10000 and delta%v==0 and 1<=delta//v<=50000 for v in p)
        base = 333+sum(p)+sum((delta//v)*(1+sum(p[j+1:])+2*(166-j)) for j,v in enumerate(p))
        B = base+84*delta-1
        gap = (0,0)
        for j in range(84):
            gap = add(gap,mul((-1)**(j+1)*comb(167,j)*100,expo(base+j*delta,B)))
        assert gap[0] > 0
        bounds = [F(t,2**166) for t in gap]
        candidates.append(dict(delta=delta, base=base, budget=B, score_gap=print_interval(bounds)))
        if delta==30000:
            lower = bounds[0]/U
    assert max(candidates,key=lambda t:t["score_gap"][0])["delta"]==30000
    assert 1-lower/limits[0] < F(137,10**8)
    result = dict(inverse_sum_upper=str(F(reciprocal,10**10)), caps=rows,
                  other_face_cap=str(other), trials=candidates,
                  full_order_pass_gap=str(largest_level(167)))
    return (json.dumps(result,indent=2)+"\n").encode()
