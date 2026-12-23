"""Read the stored permutations directly, with no access to their construction."""
from collections import Counter
from decimal import Decimal as D
import gzip
import json

from audit import HERE, Direct, digest, load, points


def check():
    meta = load("spectrum.json")
    g = Direct(HERE/"fixtures/spectrum500.in.gz",meta)
    assert g.n==500 and set(g.o)==set(g.p)=={2}
    assert all(u==50000 for i,row in enumerate(g.s) for j,u in enumerate(row) if i!=j)
    assert sum(map(sum,g.r)) == 500
    raw = gzip.decompress((HERE/"fixtures/spectrum500.words.gz").read_bytes())
    assert digest(raw) == meta["words_sha256"]
    stream = iter(raw.splitlines())
    signature = None
    tally = Counter()
    sample = []
    gap = D(100)
    for m in range(12,6722):
        # Only conventional, bounded decimal task IDs are valid output tokens.
        def word():
            fields = next(stream).split()
            assert all(t.isdigit() and len(t)<=10 for t in fields)
            return [int(x)-1 for x in fields]
        a,b = word(),word()
        u,v = g.read(a),g.read(b)
        assert u["valid"] and v["valid"]
        assert u["X"]==v["X"]==49950000 and u["R"]==0 and v["R"]==500
        ra,rb = [0]*g.n,[0]*g.n
        for t,(i,j) in enumerate(zip(a,b)):
            ra[i],rb[j] = t,t
        di = [j-i for i,j in zip(ra,rb)]
        ea,eb = set(zip(a,a[1:])),set(zip(b,b[1:]))
        now = (di,ea-eb,eb-ea,u,v)
        if signature is None:
            signature = now
            assert set(di)=={-166,0,166} and di.count(166)==166
            assert max(g.cost(w,[4]*g.n,[4]*g.n) for w in (a,b)) <= g.b
        assert now==signature
        # Count fixed positions strictly inside all right-moving arcs by prefix sums.
        fixed = [0]
        for i in a:
            fixed.append(fixed[-1] + (di[i]==0))
        h = sum(fixed[rb[i]]-fixed[ra[i]+1] for i in a if di[i]>0)
        assert h == 2*m
        o = [1 if d<0 else 3 for d in di]
        p = [1 if d>0 else 3 for d in di]
        ca,cb = g.cost(a,o,p),g.cost(b,o,p)
        assert max(ca,cb)<=g.b and ca-cb==4*sum(map(abs,di))+4*h
        sa = points(u["X"],g.u,ca,g.b,u["R"])
        sb = points(v["X"],g.u,cb,g.b,v["R"])
        gap = min(gap,abs(sa-sb))
        assert f"{sa:.10f}"!=f"{sb:.10f}" and ((sa < sb)==(m>=3367))
        r = 1
        if sa>sb:
            r = 2
            o = [0 if d<0 else 4 for d in di]
            p = [1 if d>0 else 4 for d in di]
            xa,xb = g.cost(a,o,p),g.cost(b,o,p)
            assert max(xa,xb)<=g.b and xa-xb > g.b//1000
        tally[r] += 1
        if m in (12,3366,3367,6721):
            sample.append(dict(M=m,strict=r,C=[ca,cb],points10=[f"{sa:.10f}",f"{sb:.10f}"]))
    assert next(stream,None) is None and tally=={1:3355,2:3355}
    return dict(pairs=sum(tally.values()),radii=tally,nominal=signature[-2:],
                exclusive=len(signature[1]),minimum_worst_score_gap=f"{gap:.12f}",sample=sample)


if __name__ == "__main__":
    assert __debug__
    result = check()
    print(result)
    (HERE/"spectrum-audit.json").write_bytes((json.dumps(result,indent=2)+"\n").encode())
