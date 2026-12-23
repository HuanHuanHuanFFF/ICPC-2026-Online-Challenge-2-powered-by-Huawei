"""Strict support only. Exact two-endpoint circle-count distribution by Legendre mixtures."""
from collections import Counter
from fractions import Fraction as F
from functools import cache
from itertools import permutations
from math import comb, factorial, prod
import json

from archive import ROOT
from circles import single
from verify_moments import shape_partitions, dist


def mul(a,b):
    result = [0]*(len(a)+len(b)-1)
    for i,x in enumerate(a):
        if x:
            for j,y in enumerate(b):
                result[i+j] += x*y
    return result


def direct_integral(e,f):
    # Direct power series in the variable of integration, no basis change.
    def phi(shape):
        ans = [1]
        for m in shape:
            ans = mul(ans, [(-1)**i*comb(m,i) for i in range(m)])
        return ans
    a,b = phi(e),phi(f)
    out = Counter()
    basis = [1]
    for d in range(min(len(a),len(b))):
        basis = mul(basis, [-d,1])
        integrated = sum(F(v*factorial(j+d), factorial(j+2*d+1)*factorial(d))
                         for j,v in enumerate(mul(a,b))) / factorial(d+1)
        for i,x in enumerate(basis):
            out[i] += x*integrated
        a = [j*v for j,v in enumerate(a) if j]
        b = [j*v for j,v in enumerate(b) if j]
    return {i:v for i,v in out.items() if v}


@cache
def universal(l):
    if l <= 1:
        return {l+1: F(1)}
    r = Counter()
    a = F(2*(2*l-1), l*(l+1))
    for k,p in universal(l-1).items():
        r[k+1] += a*p
    for k,p in universal(l-2).items():
        r[k] += (1-a)*p
    assert sum(r.values()) == 1
    assert sum(k*v for k,v in r.items()) == 2*sum(F(1,i) for i in range(1,l+1))
    return {k:v for k,v in r.items() if v}


@cache
def symmetric_power(shape):
    # Coefficients of 2^D Phi((1-y)/2).
    if not shape:
        return (1,)
    m = shape[-1]
    term = [comb(m,j) if (j-m)%2 else 0 for j in range(m)]
    return tuple(mul(symmetric_power(shape[:-1]), term))


@cache
def basis_factor(j,l):
    return F((2*l+1)*factorial(j),
             prod(range(j-l,0,-2))*prod(range(j+l+1,0,-2)))


@cache
def coefficients(shape):
    a = symmetric_power(shape)
    deg = len(a)-1
    c = {l: sum(a[j]*basis_factor(j,l) for j in range(l,deg+1,2))/(1 << deg)
         for l in range(deg%2,deg+1,2)}
    assert sum(c.values()) == 1
    return c


def mixture(e,f):
    left,right = coefficients(e),coefficients(f)
    return {l:left[l]*right[l]/(2*l+1) for l in left.keys() & right.keys()}


def expand(weights):
    result = Counter()
    for l,v in weights.items():
        for k,p in universal(l).items():
            result[k] += v*p
    return dict(sorted(result.items()))


def split(shape,mask):
    return (tuple(x for i,x in enumerate(shape) if mask >> i & 1),
            tuple(x for i,x in enumerate(shape) if not mask >> i & 1))


def validate():
    cases = []
    for size in range(2,10):
        for shape in shape_partitions(size):
            k = len(shape)
            if k < 2 or (size-k)%2:
                continue
            sigma, part, start = {}, {}, 0
            for i,m in enumerate(shape):
                for j in range(m):
                    sigma[start+j] = start+(j+1)%m
                    part[start+j] = i
                start += m
            counts = [Counter() for _ in range(1, (1 << k)-1)]
            for order in permutations(range(1,size)):
                p = dict(zip((0,)+order,order+(0,)))
                q = {v:p[sigma[v]] for v in p}
                if dist(q) != (size,):
                    continue
                for mask,c in enumerate(counts,1):
                    actual = {v:(q if mask >> part[v] & 1 else p)[v] for v in p}
                    c[len(dist(actual))] += 1
            for mask,c in enumerate(counts,1):
                e,f = split(shape,mask)
                assert sum(c.values()) == factorial(size-1)*single(shape)
                expect = expand(mixture(e,f))
                assert direct_integral(e,f) == expect
                assert expect == {k:F(v,factorial(size-1)) for k,v in c.items()}
            cases.append({"shape":shape, "all_orders":factorial(size-1),
                          "accepted":sum(counts[0].values()),"proper_masks":len(counts),
                          "observations":len(counts)*sum(counts[0].values())})
    return cases


def history():
    source = json.loads((ROOT/"history.json").read_text(encoding="utf-8"))
    weights = Counter()
    odd = 0
    for entry in source["transitions"]:
        shape = tuple(entry["lengths"])
        # Count each pair once. Both complementary masks have identical laws.
        opportunities = Counter(split(shape,mask) for mask in range(1,1 << (len(shape)-1)))
        joint = single(shape)
        both = Counter()
        for (e,f),n in opportunities.items():
            row = mixture(e,f)
            assert sum(row.values()) == joint
            assert row.get(0,0) == single(e)*single(f)
            assert max(row) == min(sum(e)-len(e), sum(f)-len(f))
            for l,v in row.items():
                both[l] += 2*n*v
        assert both[0]/joint == F(entry["expected_proper_single"])
        for l,v in both.items():
            weights[l] += v / joint
        odd += (1 << (len(shape)-1)) if any(m%2 == 0 for m in shape) else 0
    law = expand(weights)
    actual = {int(k):v for k,v in source["summary"]["nonempty_hist"].items()}
    actual[1] -= len(source["transitions"])
    assert sum(law.values()) == sum(actual.values()) == 10086
    assert sum(v for k,v in law.items() if not k%2) == odd == 5014
    assert float(law[1]) == source["summary"]["expected_proper_single"]
    return {"observed":actual, "expected":{k:float(v) for k,v in law.items()},
            "observed_total_cycles":sum(k*v for k,v in actual.items()),
            "expected_total_cycles":float(sum(k*v for k,v in law.items())),
            "legendre_weights":{k:str(v) for k,v in sorted(weights.items())}}


if __name__ == "__main__":
    print(json.dumps({"small":validate(),"strict_support":history()},indent=2))
