"""Check all local accounts from the frozen input. No import of the generator."""
from itertools import permutations, product
from math import factorial
from pathlib import Path
from hashlib import sha256
import gzip
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[2]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes

EXPECTED="22942daa0f27150d1a2c7b077b9652bb76ada0ff7b874be78a07b165d6a7fd0f"
ALPHA=1600
BASE=97737742918
BUDGET=153845353846153


def measure():
    raw=gzip.decompress((HERE/"markers.in.gz").read_bytes())
    assert sha256(raw).hexdigest()==EXPECTED
    ordinary=tuple(range(1,501))
    assert native_bytes(raw,ordinary)==(raw,(0,0))
    g=Graph.parse(raw)
    assert (g.n,g.L,g.B)==(500,1,BUDGET)
    assert not g.edges and set(g.quality[1:])=={58082} and set(g.q[1:])=={1}
    cost_cap=(g.L+sum(g.O))*sum(g.p)+sum(g.O)
    assert cost_cap<g.B
    base=g.judge(ordinary)
    assert base.legal and (base.C,base.G,base.R)==(BASE,0,0)
    assert {100*g.R[i][j]-g.G[i][j] for i in ordinary for j in ordinary}=={0,100000}

    # Pair windows occupy both slots. Removing them leaves exactly four slots
    # for each marker group. Their original names and slot labels coincide.
    first=[a for a in ordinary if g.windows[a]==(a,a+1)]
    assert len(first)==230
    assert all(g.windows[a+1]==(a,a+1) for a in first)
    assert all(first[i+1]==first[i]+2+int(i<40) for i in range(229))
    assert first[0]==1 and first[-1]==499
    marker=[i for i in ordinary if i not in {j for a in first for j in (a,a+1)}]
    assert marker==list(range(3,121,3))
    paid=[1000]*230
    for a in first:
        assert g.p[a]+g.p[a+1]==99
        assert (g.G[a][a+1],g.R[a][a+1])==(0,0)
        assert (g.G[a+1][a],g.R[a+1][a])==(100000,1000)

    weights=[2]+[5<<i for i in range(9)]
    bonus=[1]*8+[2,5]
    accounts=[]
    for h,(w,e) in enumerate(zip(weights,bonus)):
        lab=marker[4*h:4*h+4]
        assert all(g.windows[m]==(lab[0],lab[-1]) and g.p[m]==1 for m in lab)
        assert [g.O[m] for m in lab]==[0,e,8*w,8*w+e]
        # Price of every slot is fixed up to each two-job window's aggregate.
        # Moving a marker to the next slot removes 100 units of later input price.
        assert all(sum(g.p[a+1:b+1])==100 for a,b in zip(lab,lab[1:]))
        a=(3*w+3)//4
        allocations=(1,0,1,2) if h==0 else (a,w-a,w-a,a)
        local=[0]*5
        for i,z in enumerate(allocations):
            local[i]+=1000-z//2
            local[i+1]+=1000-(z-z//2)
        for i,v in enumerate(local):
            paid[4*h+i]+=v
        bad=[]
        good=set()
        equal=set()
        for labels in permutations(range(4)):
            df=100*sum((member-pos)*g.O[lab[member]] for pos,member in enumerate(labels))
            for x in product((0,1),repeat=5):
                G=R=0
                for i,name in enumerate(labels):
                    u=lab[i]-1-x[i]
                    v=lab[i]+1+x[i+1]
                    u0=lab[name]
                    G+=g.G[u][u0]+g.G[u0][v]
                    R+=g.R[u][u0]+g.R[u0][v]
                diff=df+ALPHA*sum(a*b for a,b in zip(local,x))-16*G
                assert diff>=0
                if diff==0:
                    equal.add((labels,x))
                if 100*R>G:
                    assert 100*R-G>=100000
                    bad.append(diff)
                else:
                    c=x[0]
                    t=labels[0] if not c else 3-labels[0]
                    assert x==(c,)*5 and t in (0,1)
                    assert all(name==(i+labels[0])%4 for i,name in enumerate(labels))
                    assert R==(8000-w)*c+w*t and G==100*R
                    assert diff==200*e*(t!=c)
                    good.add((c,t))
        assert len(good)==4 and len(bad)==764
        expected={((0,1,2,3),(0,0,0,0,0)),((2,3,0,1),(1,1,1,1,1))}
        if h==0:
            expected.update(((2,3,0,1),(i,1,j,1,1)) for i,j in product((0,1),repeat=2))
        assert equal==expected
        accounts.append(dict(w=w,e=e,allocations=allocations,bad_cases=len(bad),min_bad_slack=min(bad)))

    for i in range(40,229):
        paid[i]+=5
        paid[i+1]+=995
        for l,r in product((0,1),repeat=2):
            u,v=first[i]+1-l,first[i+1]+r
            G,R=g.G[u][v],g.R[u][v]
            nominal=5*l+995*r
            if (l,r)==((1,0) if i==40 else (0,1)):
                assert (G,R)==(0,1000)
                if i>40:
                    assert nominal*ALPHA>40
            else:
                assert G==100*R and R==nominal-3*(i==40 and l!=r)
    for i,u in enumerate(first):
        change=g.O[u+1]*g.p[u]-g.O[u]*g.p[u+1]
        assert change==ALPHA*paid[i]+40*(i==41)-40*(i==229)
    assert sum(weights)==2557
    assert sum(paid)==499000-2*sum(weights)

    def materialize(c,m,z):
        seq=list(ordinary)
        for i,u in enumerate(first):
            flip=c if i<=40 else int(i<=40+m)
            if flip:
                seq[u-1],seq[u]=seq[u],seq[u-1]
        for h in range(10):
            t=(z>>h)&1
            offset=t if not c else 3-t
            lab=marker[4*h:4*h+4]
            for i,u in enumerate(lab):
                seq[u-1]=lab[(i+offset)%4]
        return tuple(seq)

    return g,materialize,dict(raw_sha256=EXPECTED,base=base.C,cost_cap=cost_cap,
                              paired=len(first),groups=accounts,
                              legal_count=str(2**230*factorial(4)**10))
