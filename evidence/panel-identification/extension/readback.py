"""Read original-format matrices and check the declared words by direct pricing."""
import gzip
import hashlib
import json
import sys
from collections import Counter
from decimal import Decimal as D, localcontext
from itertools import combinations, product
from math import comb
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def physical(raw, kind, gate):
    n = 500
    root = tuple(range(1,n+1))
    assert native_bytes(raw,root) == (raw,(0,0))
    g = Graph.parse(raw)
    assert g.n==n and g.Q==0 and not g.edges and g.L==1
    groups = []
    for i in root:
        a,b = g.windows[i]
        assert a<=i<=b
        if a==i<b:
            assert all(g.windows[x]==(a,b) for x in range(a,b+1))
            groups.append((a,b))
    pairs = [j for j,(a,b) in enumerate(groups) if b-a==1]
    m = len(pairs)
    delta = 30000 if kind=="charge" else 1
    c = {"charge":89347777,"three":11044,"separated":42250,"adjacent":63000}[kind]
    assert m == {"charge":167,"three":83,"separated":167,"adjacent":250}[kind]
    assert all(v-u == 1+int(kind!="adjacent") for (_,u),(v,_) in zip(groups,groups[1:]))
    assert [b-a+1 for a,b in groups] == ([2,130,120]+[2]*82 if kind=="three" else [2]*m)
    assert g.B == c+(((m-1)//2+1)*delta-1 if gate else m*delta)

    checked = set()
    def check(mask):
        mask = frozenset(mask)
        word = list(root)
        for i in mask:
            a,b = groups[i]
            word[a-1:b] = reversed(word[a-1:b])
        result = g.judge(word)
        j = len(mask.intersection(pairs))
        C = c+delta*j
        G,R = 49900000,0
        if kind in ("separated","adjacent"):
            G -= j
            R = j
        if kind=="three":
            G -= 13100000*(1 in mask)
            R = 121000*(2 in mask)
        assert (result.C,result.G,result.R)==(C,G,R)
        assert result.reason==("ok" if C<=g.B else "budget")
        with localcontext() as ctx:
            ctx.prec = 70
            val = (D(G)/499000)*(-D(C)/g.B-D(R)/500000).exp() if C<=g.B else D(0)
            assert abs(val-result.score)<D("1e-54")
        checked.add(mask)
        return result.score

    # Fees are additive on these disjoint intervals. Both adjacency tables have
    # only singleton and consecutive-interaction terms. This pins every coefficient.
    check([])
    for i in range(len(groups)):
        check([i])
        if i:
            check([i-1,i])
    size = passed = 0
    for j in range(m+1):
        for extra in ([[],[1],[2],[1,2]] if kind=="three" else [[]]):
            val = check(pairs[:j]+extra)
            size += comb(m,j)
            if val:
                passed += comb(m,j)
    assert size == 2**len(groups)
    return dict(kind=kind,mode="gate" if gate else "full", n=n, B=g.B, base=c,
                words=size, passing=passed, directly_graded=len(checked),
                input_sha=hashlib.sha256(raw).hexdigest())


def small(k, adjacent):
    """Check actual primitive observations on every word of two small versions."""
    import fixtures
    kind = "adjacent" if adjacent else "separated"
    g = Graph.parse(dict(fixtures.inputs(kind,k))["full"])
    arrays, totals = [], []
    for bits in product((0,1),repeat=k):
        w = list(range(1,g.n+1))
        for j,b in enumerate(bits):
            i = j*(2 if adjacent else 3)
            if b:
                w[i],w[i+1] = w[i+1],w[i]
        s = g.judge(w)
        assert s.legal and s.R==sum(bits)
        totals.append((s.C, s.G, s.R))
        ctx = g.L
        obs = {}
        for pos,u in enumerate(w):
            obs["task",u] = pos,ctx,ctx*g.p[u]+g.O[u]*g.q[u]
            obs["slot",pos] = u
            ctx += g.O[u]
            if pos:
                obs["adj",pos] = w[pos-1],u
                obs["edge",w[pos-1],u] = 1
        for u,v in combinations(w,2):
            obs["order",min(u,v),max(u,v)] = int(u<v)
        arrays.append(obs)
    events = set().union(*arrays)
    depends = Counter()
    for key in events:
        a = [obs.get(key,0) for obs in arrays]
        seen = [j for j in range(k) if any(a[i]!=a[i^(1<<j)] for i in range(2**k))]
        assert len(seen)<=1 or (adjacent and len(seen)==2 and seen[1]==seen[0]+1)
        depends[len(seen)] += 1
    for d in range(1,k):
        for chosen in combinations(range(k),d):
            freq = Counter()
            for i in range(2**k):
                freq[tuple((i>>j)&1 for j in chosen)] += (-1)**i.bit_count()
            assert not any(freq.values())
    for a,b,c in product(range(k),repeat=3):
        if a+b+c<k:
            assert sum((-1)**i.bit_count()*C**a*G**b*R**c
                       for i,(C,G,R) in enumerate(totals))==0
    return dict(pairs=k, adjacent=adjacent, graded=len(arrays), dependences=dict(sorted(depends.items())))


def records():
    reports = []
    for kind in ("separated","adjacent","three","charge"):
        a,b = [gzip.decompress((HERE/f"{kind}-{label}.in.gz").read_bytes()) for label in ("full","gate")]
        assert a.split(b"\n",1)[1] == b.split(b"\n",1)[1]
        reports.extend((physical(a,kind,False),physical(b,kind,True)))
    obj = dict(inputs=reports,small=[small(7,False),small(8,True)])
    return (json.dumps(obj,indent=2)+"\n").encode()
