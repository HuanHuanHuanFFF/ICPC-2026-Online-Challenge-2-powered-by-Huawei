"""Read the three frozen graphs directly and verify the exposed competitors."""
from pathlib import Path
import gzip
from hashlib import sha256

from triangle import N,B,D,E,W,A,m,T,P,Q,F,sides,marks

HERE=Path(__file__).resolve().parent
SRC=HERE.parents[2]/'chords/rigidity/attain.in.gz'
JOBS=list(range(1,501))


def milli(t):
    x,_,r=t.partition(b'.')
    assert x.isdigit() and len(r)<=3
    return 1000*int(x)+int(r.ljust(3,b'0'))


def verify(first,records):
    data=[gzip.decompress(f.read_bytes()) for f in [SRC,HERE.parent/'one.in.gz',HERE.parent/'all.in.gz']]
    fingerprints=[sha256(x).hexdigest() for x in data]
    lines=[x.splitlines() for x in data]
    assert all(x[:-500]==lines[0][:-500] for x in lines)
    win=[[None]+[tuple(map(int,row.split())) for row in group[-500:]] for group in lines]
    tokens=iter(data[0].split())
    assert [int(next(tokens)) for _ in range(3)]==[500,1,B]
    jobs=[None]+[(milli(next(tokens)),*(int(next(tokens)) for j in range(3))) for i in JOBS]
    assert sum(q for q,o,p,v in jobs[1:])+49900000==N
    gain,risk=({(x,y):v for x in JOBS for y in JOBS if (v:=milli(next(tokens)))} for _ in range(2))
    dag=[(int(next(tokens)),int(next(tokens))) for _ in range(int(next(tokens)))]
    assert len(dag)==352 and [int(x) for x in tokens]==[i for w in win[0][1:] for i in w]
    free=[None]+[p for p in JOBS if win[0][p][0]!=win[0][p][1]]
    assert free==[None,*range(1,16),*range(17,486,2),*range(486,501)]
    changes={free[i] for i in range(17,234)}
    for i in JOBS:
        x,y=win[0][i]
        assert win[1][i]==(x,y-int(i==17))
        assert win[2][i]==(x+int(i in changes),y-int(i==17))

    def bill(w):
        assert sorted(w)==JOBS
        loc={v:i for i,v in enumerate(w,1)}
        assert all(win[0][i][0]<=loc[i]<=win[0][i][1] for i in JOBS)
        assert all(loc[i]<loc[j] for i,j in dag)
        cost=g=r=0
        total=1
        for k,v in enumerate(w):
            q,o,p,a=jobs[v]
            cost+=total*p+o*a
            total+=o
            if k:
                edge=w[k-1],v
                g+=gain.get(edge,0)
                r+=risk.get(edge,0)
        assert cost<=B
        return cost,g,r

    def expand(order):
        w=JOBS.copy()
        for pos,item in zip(free[1:],order,strict=True):
            w[pos-1]=item
        return w

    hot=[486+i for i in (8,7,9,6,10,5,11,2,12,3,13,4,14,1)]
    cold=free[1:237]+[free[236+i] for i in (8,7,9,6,10,5,11,4,12,3,13,2,14,1,15)]
    high=expand(hot+cold)
    designated=dict(zip((7,96,*range(184,189),*range(190,197)),
                        [487,488]+[x for x in hot if x>=489],strict=True))
    it=iter(cold)
    main=expand([designated[j] if j in designated else next(it) for j in range(1,266)])
    for w in (JOBS,high,main):
        assert all(win[2][v][0]<=p<=win[2][v][1] for p,v in enumerate(w,1))
    low,higher,mid=[bill(w) for w in (JOBS,high,main)]
    assert low==(B-D,49900000-W,0) and higher==(B,49900000,499000)
    assert mid==(B-D+E,49900000-W+A,m)

    movers=[]
    digest=sha256()
    for n in range(218):
        order=free[1:].copy()
        order.insert(15+n,order.pop(15))
        current=expand(order)
        pos={v:j for j,v in enumerate(current,1)}
        assert {i for i in changes if pos[i]<win[2][i][0]}=={free[i] for i in range(17,17+n)}
        assert (pos[17]>win[1][17][1])==(n==217)
        c,g,r=bill(current)
        assert c==low[0]
        movers.append((c,g,r))
        digest.update(f'{n},{c},{g},{r}\n'.encode())
    for k in range(217):
        c,g,r=movers[0 if k==0 else 1 if k<=166 else k]
        assert marks(k)==(r,g-low[1])
    c,g,r=movers[217]
    assert g-low[1]-r*T>F(P,D-E)

    def difference(price,b):
        x,y,z=price
        return B*500000*x*(mid[1]-b[1])-N*500000*y*(mid[0]-b[0])-N*B*z*(mid[2]-b[2])

    comparisons=0
    for cut,price in first.items():
        lo,hi,_=sides(0,price)
        assert lo==difference(price,low)>0 and hi==difference(price,higher)>0
        minimum=lo
        for j,row in enumerate(movers):
            minimum=min(minimum,difference(price,row))
            assert (minimum>0)==(j<=cut) and minimum!=0
            comparisons+=1
    alpha,reward=marks(216)
    peak=(P-Q*F(reward,alpha))/D
    for price,ratio in records:
        l=min(difference(price,row) for row in movers[:217])
        h=difference(price,higher)
        assert min(l,h)==ratio*peak*500000*B*price[0]
        assert difference(price,movers[217])<0
    return dict(input_sha256=fingerprints,low=low,high=higher,main=mid,
                moved_sha256=digest.hexdigest(),word_checks=comparisons,
                margin_checks=len(records))
