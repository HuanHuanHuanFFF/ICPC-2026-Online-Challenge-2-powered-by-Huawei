"""Strict, both-valid O/p reversal radii on the seven fixed archives."""
from itertools import product
import json

from profiles import HERE, Graph, Pair, first_true, logsign, F, sign


# For the four cases whose unconstrained extreme violates the budget, explicit
# points from the initial fixed-box investigation. Coordinates are in task order.
WITNESSES = {
    ("residue-reuse", "guardian", "root"):
        (3, [2,1,125,131,1,381,385], [1,1,13,3,7,8,2]),
    ("outside-menu-value", "root", "dominated"):
        (2, [11,4,22,25,18,8,19], [20,5,15,18,20,16,4]),
    ("outside-menu-value", "root", "dominator"):
        (3, [10,3,23,20,23,7,19], [21,10,14,17,15,17,5]),
    ("outside-menu-fee", "root", "guardian"):
        (12, [27,0,7,34,0,0,6], [5,21,7,1,1,26,1]),
}


def fixed_price_certificate(obj):
    """Radius 2, residue-reuse. Fixed p makes each full fee affine in O."""
    def prices(w, p):
        f, tail = g.q[:], 0
        for i in reversed(w):
            f[i] += tail
            tail += p[i]
        return f

    g = obj.g
    low = [x-2 for x in g.O]
    assert min(low) >= 0
    total, admitted, upper = 0, 0, -g.B
    for p in product(*(range(max(x-2,1),x+3) for x in g.p)):
        total += 1
        ca, cb = (g.fee(w, low, p) for w in (obj.a,obj.b))
        if max(ca,cb) > g.B:
            continue
        admitted += 1
        a, b = prices(obj.a,p), prices(obj.b,p)
        raw = ca-cb + 4*sum(max(0,u-v) for u,v in zip(a,b))
        upper = max(upper, min(raw, g.B-cb))
    return dict(k=2, upper=upper, tested_prices=total, possible_prices=admitted)


def support_certificate(obj):
    """Radius 11, outside-menu-fee. 11 D <= 5 B + 6 C_A - 11 C_B."""
    g = obj.g
    o_box = [(max(x-11,0),x+11) for x in g.O]
    p_box = [(max(x-11,1),x+11) for x in g.p]
    cap = max(6*g.fee(obj.a,o,p) - 11*g.fee(obj.b,o,p)
              for o in product(*o_box) for p in product(*p_box))
    return dict(k=11, upper=(5*g.B+cap)//11, support=cap, corners=2**(2*g.n))


def analyze(obj, key):
    g = obj.g
    inversions = sum(map(len,obj.K)) // 2
    cap = inversions * 50000 * 10000
    if obj.compare(cap) >= 0:
        return dict(strict=None, algebraic=None, inversions=inversions, universal_cap=cap)
    k = first_true(50000, lambda x: obj.fees(x)["algebraic_sign"] < 0)
    assert k is not None
    before, hit = obj.fees(k-1), obj.fees(k)
    assert before["algebraic_sign"] >= 0 > hit["algebraic_sign"]
    data = dict(inversions=inversions, algebraic=k, before=before, hit=hit, strict=k)
    if hit["witness_safe"]:
        return data
    r, o, p = WITNESSES[key]
    c = [g.fee(w,o,p) for w in (obj.a,obj.b)]
    assert max(c) <= g.B and obj.compare(c[0]-c[1]) < 0
    data.update(strict=r, witness=dict(O=o, p=p, C=c))
    if r > k:
        cert = fixed_price_certificate(obj) if key[0]=="residue-reuse" else support_certificate(obj)
        assert cert["k"] == r-1 and obj.compare(cert["upper"]) >= 0
        data["budget_certificate"] = cert
    return data


def joint(obj, fee, quality):
    """Five independent fields, same instance, each in its own native ticks."""
    def test(k, cap=None):
        q = obj.qualities(k,"same")
        c = obj.fees(k)["maximum"] if cap is None else cap
        return logsign(*q["X"], F(c,obj.g.B)+F(q["dR"],500000))

    bound = min(quality,fee["strict"] or quality)
    k = first_true(bound, lambda t: test(t)<0)
    hit = obj.fees(k)
    if not hit["witness_safe"]:
        # Reuse a legal witness from fee-only. For the delayed cases the
        # budget-aware upper bound still suffices at the previous tick.
        assert k == fee["algebraic"] and bound == fee["strict"]
        a,b = fee["witness"]["C"]
        assert test(bound,a-b) < 0
        if k < bound:
            assert test(bound-1,fee["budget_certificate"]["upper"]) >= 0
        return dict(strict=bound, reuse_fee=True)
    if k==fee["strict"]:
        return dict(strict=k, reuse_fee=True)
    return dict(strict=k, reuse_fee=False, before=obj.fees(k-1), hit=hit)


def main():
    out = {}
    for h, group in json.loads((HERE/"history.json").read_text()).items():
        path = HERE.parent / group["source"][0]
        g = Graph(path)
        assert g.input_sha256 == h
        words = {z.stem: [int(i)-1 for i in z.read_bytes().split()]
                 for z in path.parent.glob("*.out")}
        res = out[h] = []
        for t in group["pairs"]:
            a,b = t["A"],t["B"]
            assert t["nominal_sign"] == 1
            pair = Pair(g,words[a],words[b])
            data = analyze(pair, (path.parent.name,a,b))
            data["linear_radius"] = first_true(50000,lambda k: pair.fees(k)["tangent_sign"]<0)
            data["joint"] = joint(pair,data,t["quality"]["same"]["strict"])
            d = [sum(t for _,t in row) for row in pair.K]
            data["same_direction_inversions"] = sum(
                1 for i,row in enumerate(pair.K) for j,t in row if t>0 and sign(d[i])==sign(d[j]))
            res.append(dict(A=a,B=b,**data))
        print(path.parent.name, [r["strict"] for r in res])
    (HERE/"radii.json").write_bytes((json.dumps(out,sort_keys=True,indent=1)+"\n").encode())


if __name__ == "__main__":
    main()
