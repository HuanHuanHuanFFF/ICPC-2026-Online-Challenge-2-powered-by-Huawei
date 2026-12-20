"""Direct checks of the explicit fixtures. No route selection."""
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
import json

import inputs
from audit import interval,parse,bounded

HERE = Path(__file__).resolve().parent
N = 500000


def decompose(data,s):
    n,B,jobs,edges,windows = data
    assert n==500 and 500<=B<=10**15
    assert set(jobs)==set(windows)==set(range(1,501))
    for i,(q,o,p,w) in jobs.items():
        assert q==0 and 0<=o<=50000 and 1<=p<=10000 and 1<=w<=10000
        lo = 2*((i-1)//2)+1
        assert windows[i]==(lo,lo+1)
    for (a,b),(g,r) in edges.items():
        assert a in jobs and b in jobs and a!=b
        assert 0<=g<=100000 and 0<=r<=1000

    def pair(i,u):
        return 2*i+1+u,2*i+2-u

    def regrade(bits):
        word = [v for i,u in enumerate(bits) for v in pair(i,u)]
        assert set(word)==set(range(1,501))
        x,r,c,prior,length = 0,0,0,None,1
        for index,v in enumerate(word,1):
            assert windows[v][0]<=index<=windows[v][1]
            q,o,p,w = jobs[v]
            g,b = edges.get((prior,v),(0,0))
            x += q+g
            r += b
            c += length*p+o*w
            length += o
            prior = v
        assert c <= B
        return x,r,c

    base = regrade([0]*250)
    full = regrade([1]*250)
    slopes, cuts = [],[]
    for i in range(250):
        a,b = pair(i,0)
        old,new = edges.get((a,b),(0,0)),edges.get((b,a),(0,0))
        slopes.append([new[0]-old[0],new[1]-old[1],
                       jobs[b][1]*jobs[a][2]-jobs[a][1]*jobs[b][2]])
    for i in range(249):
        table = [edges.get((pair(i,l)[1],pair(i+1,r)[0]),(0,0))
                 for l in (0,1) for r in (0,1)]
        cut = []
        for j in (0,1):
            a,b,c,d = (v[j] for v in table)
            diff = b+c-a-d
            assert diff%2==0
            cut.append(diff//2)
            slopes[i][j] += c-a-diff//2
            slopes[i+1][j] += b-a-diff//2
        cuts.append(tuple(cut))
    assert sum(c!=(0,0) for c in cuts)==s
    assert tuple(base[j]+sum(d[j] for d in slopes) for j in (0,1,2))==full
    assert base[2]+sum(max(0,d[2]) for d in slopes)<=B
    # Deliberately nonconstant patterns to cross-check mixing and fee signs.
    for k in (1,7,124):
        bits = [(j//k)%2 for j in range(250)]
        assert regrade(bits) == tuple(base[l]
            + sum(d[l]*v for d,v in zip(slopes,bits))
            + (sum(c[l]*abs(u-v) for c,u,v in zip(cuts,bits,bits[1:])) if l<2 else 0)
            for l in (0,1,2))
    return base,full,slopes,cuts


def score(moment,B):
    x,r,c = moment
    assert 0<x<=49900000 and 0<=r<=499000 and 0<c<=B
    return tuple(F(x,499000)*v for v in interval(F(c,B)+F(r,N)))


def certify(kind,s,selected):
    data = getattr(inputs,kind)(s)
    if selected:
        raw = inputs.stream(data)
        data = parse(raw)
    B = data[1]
    old,full,slopes,cuts = decompose(data,s)
    X,R,C = old
    before,after = score(old,B),score(full,B)
    assert after[0]>before[1]
    margins = []

    def lose(x,r,c):
        lo,hi = score((x,r,c),B)
        margins.append(before[0]-hi)
        assert margins[-1]>0,(kind,s,x,r,c)

    if kind=="one":
        assert old==(598887,5000,18224462)
        assert slopes[247:249]==[[-250000,-2500,-8950000]]*2
        assert slopes[:247]+slopes[249:]==[[905,755,0]]*248
        assert cuts[247]==(-50000,500)
        assert all(g==0 and r>=0 for i,(g,r) in enumerate(cuts) if i!=247)
        # Extra mixed risks are nonnegative, so the 1-seam proof suffices.
        if selected:
            for j in range(3):
                for i in range(249):
                    if (i,j) in ((0,0),(248,2)):
                        continue
                    lose(X+905*i-250000*j-50000*(j==1),
                         R+755*i-2500*j+500*(j==1),C-8950000*j)
    elif kind in ("concentrated","balanced"):
        assert B==10**15 and C==500
        negative = [i for i,sl in enumerate(slopes) if sl[0]<0]
        L,Rend = min(negative),max(negative)
        assert negative==list(range(L,Rend+1))
        t,m = len(negative),250-len(negative)
        positive = [i for i,sl in enumerate(slopes) if sl[0]>0]
        assert len(positive)==m
        g,r,c = slopes[positive[0]]
        assert c==0 and F(g,X)==F(r,N)
        assert all(slopes[i][2]==0 and F(slopes[i][0],X)==F(slopes[i][1],N)
                   for i in positive)
        assert full[1]==sum(slopes[i][1] for i in positive)
        ng,nr,_ = slopes[Rend]
        assert all(slopes[i][0]==ng and slopes[i][1]>=nr and slopes[i][2]==0
                   for i in negative)
        assert ng<0 and nr<0
        cg,cr = cuts[L]
        assert cg<=0 and cr>=0 and all(cuts[i]==(cg,cr) for i in range(L,Rend))
        assert cuts[L-1]==cuts[Rend]==(0,0)
        # Partial negative chain. Any nonconstant pattern pays at least one cut.
        per = F(ng,X)-F(nr,N)
        partial_cap = (t-1)*max(0,per)+F(cg,X)-F(cr,N)
        assert partial_cap<0
        packs = [[positive[0]]]
        for u,v in zip(positive,positive[1:]):
            if v!=u+1 or cuts[u]==(0,0):
                packs.append([v])
            else:
                assert kind=="balanced" and cuts[u]==(-35000,500)
                packs[-1].append(v)
        assert len(packs)==249-s
        assert max(map(len,packs))-min(map(len,packs))<=1
        costs = [sum(slopes[i][1] for i in pack) for pack in packs]
        if kind=="balanced":
            assert len(set(costs))==1 and X==35000000
            # Replace each true cut by a mixed penalty of 1000 and count
            # the diagonal increase only if both ends are selected.
            for pack in packs:
                for j,i in enumerate(pack):
                    degree = int(j>0)+int(j+1<len(pack))
                    assert slopes[i][1]>=500*degree
        z = min(costs)
        b = X*z//N
        assert z>0 and b*N==X*z
        # Without a mixed positive chain, the smallest packet suffices.
        lose(X+b,R+z,C)
        assert full[0] < X
        # Entire negative chain. Increasing since all these X_j are below X.
        lose(full[0]-b,full[1]-z,C)
        if max(map(len,packs))>1:
            # Hypothetical full positive count with one extra mixed risk.
            lose(full[0],full[1]+1000,C)
    else:
        assert kind=="ends" and B==10**15 and C==500
        p=249-s
        stops = [i+1 for i,row in enumerate(cuts) if row==(0,0)]+[250]
        assert len(stops)==p+1 and all(row in ((0,0),(-100000,1000)) for row in cuts)
        k=stops[0]
        assert stops[:-1]==[k*(j+1) for j in range(p)]
        plus,minus=slopes[1],slopes[-2]
        assert plus[0]>0>minus[0]
        for i,(start,stop) in enumerate(zip([0]+stops,stops)):
            assert stop-start>=3
            assert slopes[start]==slopes[stop-1]==[100000,-999,0]
            assert all(row==(plus if i<p else minus) for row in slopes[start+1:stop-1])
        a=F((k-2)*plus[0]+200000,X)
        b=-F((250-k*p-2)*minus[0]+200000,X)
        dp=F((k-2)*plus[1]-1998,N)
        dn=F((250-k*p-2)*minus[1]-1998,N)
        lam_p,lam_n=(F(row[1]*X,row[0]*N) for row in (plus,minus))
        assert 0<lam_n<1<lam_p and 0<p*a<=b<1 and dp<a
        assert all(row[2]==0 for row in slopes)
        for u,d in [(a,dp),((p-1)*a-b,(p-1)*dp+dn)]:
            nu = max(lam_n,min(lam_p,1/(1+u)))
            t = nu*(1+u)-1-d
            cap = (1/interval(t)[0] if t>=0 else interval(-t)[1])/nu
            assert cap<1
            margins.append(before[0]*(1-cap))
    rec = dict(s=s,kind=kind,gain=bounded(after[0]-before[1],after[1]-before[0]))
    if selected:
        rec.update(sha256=sha256(raw).hexdigest(),base=old,full=full,B=B,
                   proper_comparisons=len(margins),
                   min_comparison_loss=bounded(min(margins),min(margins)))
    return rec


def main():
    assert __debug__
    # Rejected 248-seam trial. All 125 negative blocks and the leftmost
    # 65 positive blocks beat the old corner, contrary to strict isolation.
    assert F(43994,45874)>interval(F(21033,N))[1]
    instances = {1,20,21,30,31,49,51,52,99,124,125,166,199,224,236,237,239,240,246,247,248}
    results = []
    for kind,lo,hi in (("one",1,20),("concentrated",21,124),
                       ("balanced",125,236),("ends",237,248)):
        for s in range(lo,hi+1):
            results.append(certify(kind,s,s in instances))
    assert {r["s"] for r in results}==set(range(1,249))
    selected = [r for r in results if "sha256" in r]
    (HERE/"witnesses.json").write_bytes((json.dumps(selected,indent=2)+"\n").encode("ascii"))
    print(len(results),"parameter sets,",len(selected),"full input digests")
    return results


if __name__=="__main__":
    main()
