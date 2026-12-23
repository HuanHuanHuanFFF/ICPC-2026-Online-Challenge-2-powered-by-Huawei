"""Check equal-fee, zero total quality fixtures with one longer block."""
from fractions import Fraction as F
from hashlib import sha256
from math import ceil, comb, factorial
from pathlib import Path
import json

import fixtures
from audit import UNIT, bounded, interval, parse

HERE = Path(__file__).resolve().parent


def minimum(k,pinned):
    return 2*(k-1)+max(2,ceil(F(707*(k-1),1000))-1) + (k-1)*pinned


def check(data,k,pinned,direct):
    n,B,jobs,edges,windows = data
    assert n == B == minimum(k,pinned) <= 500
    assert set(jobs) == set(windows) == set(range(1,n+1))
    for q,o,p,w in jobs.values():
        assert 0 <= q <= 100000 and (o,p,w)==(0,1,1)
    for (a,b),(g,r) in edges.items():
        assert a in jobs and b in jobs and a!=b
        assert 0 <= g <= 100000 and 0 <= r <= 1000
    slots = []
    i = 1
    while i<=n:
        a,b = windows[i]
        assert i==a and a<=b<=n and all(windows[t]==(a,b) for t in range(a,b+1))
        if a<b:
            slots.append((a,b))
        i = b+1
    assert len(slots)==k
    assert all(c-b == 1+pinned for (_,b),(c,_) in zip(slots,slots[1:]))
    m = k-1
    scale = min(10,n//2)
    L,R = next((a,b) for a,b in slots if edges.get((a,a+1),(0,0))[0])
    positive = [pair for pair in slots if pair != (L,R)]
    assert all(b-a==1 and tuple(edges[b,a])==(283*scale,707) for a,b in positive)
    ell = R-L+1
    allowed = {(b,a) for a,b in positive}
    weighted = []
    # Check coverage of both boundary contacts under every adjacent state,
    # including the zero values for any endpoint other than the two ends.
    for reverse in (False,True):
        order = list(range(L,R+1))
        if reverse:
            order.reverse()
        path = list(zip(order,order[1:]))
        if L>1:
            path.append((L-1,order[0]))
        if R<n:
            path.append((order[-1],R+1))
        sums = [0,0]
        for a,b in path:
            g,r = edges[a,b]
            assert g>=100*scale
            if reverse:
                assert (g,r)==(100*scale,0)
            elif m>=2:
                assert 5*(g-100*scale)>=2*r*scale
            sums[0]+=g
            sums[1]+=r
            aa,bb = (a,),(b,)
            if a<L:
                aa = tuple(range(windows[a][0],windows[a][1]+1))
            if b>R:
                bb = tuple(range(windows[b][0],windows[b][1]+1))
            for u in aa:
                for v in bb:
                    assert tuple(edges[u,v])==(g,r)
                    allowed.add((u,v))
        weighted.append(sums)
    assert all(edge in allowed or not any(value) for edge,value in edges.items())
    assert weighted[0][0]-weighted[1][0]==283*m*scale
    assert weighted[0][1]==707*m+1 and weighted[1][1]==0
    Q = sum(q for q,_,_,_ in jobs.values())
    assert Q+weighted[0][0]==200_000*scale
    assert F(100*200000*scale,Q+100000*(n-1)) > F(15,4)
    assert F(m,10**6) < F(100,200_000)
    if not direct:
        return

    # One direct representative of each pair-count and long-block orientation.
    U = Q+100000*(n-1)
    scores = {}
    for t in range(m+1):
        word = list(range(1,n+1))
        for a,b in positive[:t]:
            word[a-1],word[b-1]=word[b-1],word[a-1]
        for orient in (0,1):
            if orient:
                word[L-1:R] = reversed(word[L-1:R])
            x,r,c,prefix,prev = 0,0,0,1,None
            assert len(set(word))==len(word)==n
            for i,item in enumerate(word,1):
                assert windows[item][0]<=i<=windows[item][1]
                q,o,p,w = jobs[item]
                g,risk = edges.get((prev,item),(0,0))
                x+=q+g
                r+=risk
                c+=p*prefix+o*w
                prefix+=o
                prev=item
            assert x==scale*(200000+283*(t-orient*m))
            assert r==707*t+(1-orient)*(707*m+1)
            assert c==B
            scores[t,orient] = tuple(F(100*x,U)*v for v in interval(F(c,B)+F(r,500000)))
    base = scores.pop((0,0))
    full = scores.pop((m,1))
    closest = max(scores.values(), key=lambda v:v[1])
    assert full[0]>base[1]+UNIT and base[0]>closest[1]+UNIT
    assert sum(comb(m,t)*2 for t in range(m+1))==2**k
    return dict(k=k,pinned=pinned,n=n,length=ell,base=bounded(*base),
                gain=bounded(full[0]-base[1],full[1]-base[0]),
                loss=bounded(base[0]-closest[1],base[1]-closest[0]),
                corners=str(2**k),total_legal_permutations=str(2**m*factorial(ell)))


def main():
    assert __debug__
    records = []
    for pin,limit in ((True,136),(False,186)):
        small_splits = []
        for k in range(2,(167 if pin else 250)+1):
            # Opposite groups each require at least this much incident risk.
            for r in range(1, k//2+1):
                m = k-r
                edge_count = ceil(F(707*m*r,1000))
                bound = 2*k+(k-1)*pin+max(0,edge_count-3*r)+max(0,edge_count-3*m)
                if not pin:
                    bound = max(bound,1+ceil(F(2*707*m*r,1000)))
                if bound<minimum(k,pin):
                    small_splits.append((k,r,m))
            assert (minimum(k,pin)<=500)==(k<=limit)
        # The remaining small cases use endpoint and subset separation in
        # the proof, not just total incidence capacity.
        assert small_splits==([(6,2,4),(6,3,3),(7,3,4),(8,4,4)] if pin else [])
        for k in range(2,limit+1):
            inp = fixtures.instance("long",k,pin)
            check(inp,k,pin,False)
            if k in (2,3,11,limit):
                raw = fixtures.stream(inp)
                record = check(parse(raw),k,pin,True)
                record["sha256"] = sha256(raw).hexdigest()
                records.append(record)
    (HERE/"long.json").write_bytes((json.dumps(records,indent=2)+"\n").encode("ascii"))
    print("OK. All orders, eight full serializations and all relevant sign counts.")


if __name__=="__main__":
    main()
