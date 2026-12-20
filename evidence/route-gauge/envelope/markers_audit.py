"""Check only the fixed atlas input, without its construction or verification code."""
from collections import Counter
from fractions import Fraction as F
from gzip import decompress
from hashlib import sha256
from itertools import permutations, product
import json
from math import factorial
from pathlib import Path
import sys


BASE = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(BASE/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def load():
    raw = decompress((BASE/"panel-identification/transfer/general/markers.in.gz").read_bytes())
    digest = sha256(raw).hexdigest()
    print("input",digest)
    assert digest=="22942daa0f27150d1a2c7b077b9652bb76ada0ff7b874be78a07b165d6a7fd0f"
    low = tuple(range(1,501))
    assert native_bytes(raw,low)==(raw,(0,0))
    g = Graph.parse(raw)
    assert g.n==500 and not g.edges and g.L==1 and g.B==153845353846153
    assert all(g.q[i]==1 for i in low)
    all_cost = (g.L+sum(g.O))*sum(g.p)+sum(g.O)
    assert all_cost <= g.B
    starts = []
    for i in low:
        l,r = g.windows[i]
        if (l,r) == (i,i+1):
            assert g.windows[i+1]==(i,i+1)
            starts.append(i)
    gaps = sorted(set(low)-{u for a in starts for u in (a,a+1)})
    groups = [tuple(gaps[k:k+4]) for k in range(0,len(gaps),4)]
    assert starts == list(range(1,121,3))+list(range(121,501,2))
    assert gaps==list(range(3,121,3)) and len(groups)==10
    for group in groups:
        assert all(g.windows[x] == (group[0],group[-1]) and g.p[x]==1 for x in group)
    assert all(g.p[i]+g.p[i+1]==99 for i in starts)
    for i in low:
        for j in low:
            assert g.G[i][j]==100*g.R[i][j] or (g.G[i][j],g.R[i][j])==(0,1000)
    high = list(low)
    for a in starts:
        high[a-1:a+1]=[a+1,a]
    for group in groups:
        for i,a in enumerate(group):
            high[a-1]=group[(i+2)%4]
    high = tuple(high)
    lo,hi = g.judge(low),g.judge(high)
    assert lo.legal and hi.legal and lo.R==lo.G==0 and hi.R==499000 and hi.G==49900000
    assert hi.C-lo.C==1600*499000
    print("pairs",len(starts),"groups",len(groups),"all legal",2**230*24**10)
    print("C endpoints",lo.C,hi.C,"crude all cost",all_cost)
    return g,(low,high),starts,groups,lo.C


def local(g,pure,starts,groups,c0):
    # Transition starts at a pair and stops immediately before the next boundary
    # pair. Fill the two sides by their respective pure colours. The residual of
    # the entire spliced path is the reduced local cost, by telescoping.
    counts = Counter()
    def read(i,j,colours,other):
        a,b = starts[i],starts[j]
        word = list(pure[colours[0]][:a-1]+pure[colours[-1]][a-1:])
        for t,h in enumerate(colours,i):
            v = starts[t]
            word[v-1:v+1] = pure[h][v-1:v+1]
        if other:
            for v,w in zip(groups[i//4],other,strict=True):
                word[v-1]=w
        score = g.judge(word)
        assert score.legal
        length,fee = 1,0
        for x in word:
            fee += length*g.p[x]+g.O[x]
            length += g.O[x]
        assert fee==score.C and not score.G%100
        deficit = fee-c0-16*score.G
        assert deficit>=0,(i,j,colours,other,deficit)
        segment = word[a-1:b]
        good_ticks = sum(g.G[x][y] for x,y in zip(segment,segment[1:]))//100
        risk = sum(g.R[x][y] for x,y in zip(segment,segment[1:]))
        assert risk-good_ticks==score.R-score.G//100 and not (risk-good_ticks)%1000
        counts[(j-i, int(risk==good_ticks))] += 1
        return (risk,deficit) if risk==good_ticks else None
    first,second = [],[]
    for h,group in enumerate(groups):
        i=4*h
        allowed = {}
        for other in permutations(group):
            for c in product((0,1),repeat=5):
                pair = read(i,i+4,c,other)
                if pair is not None:
                    assert len(set(c))==1
                    shift=group.index(other[0])
                    assert other==group[shift:]+group[:shift] and shift//2==c[0]
                    assert shift not in allowed
                    allowed[shift]=pair
        assert set(allowed)==set(range(4))
        first.append(allowed)
    for i in range(40,229):
        allowed = {}
        for a,b in product((0,1),repeat=2):
            pair=read(i,i+1,(a,b),None)
            if pair is not None:
                allowed[a,b]=pair
        missing=(1,0) if i==40 else (0,1)
        assert set(allowed)==set(product((0,1),repeat=2))-{missing}
        second.append(allowed)
    for c in (0,1):
        w=pure[c]
        assert g.G[w[-2]][w[-1]]==100000*c and g.R[w[-2]][w[-1]]==1000*c
    print("local counts (pair distance, regular)",sorted(counts.items()))
    return first,second


def profiles(first,second):
    ticks=499000
    chart=[None]*(ticks+1)
    premiums = set()
    cells=0
    for c in (0,1):
        end = {}
        for run in range(c,190):
            colours = [c]+[1]*run+[0]*(189-run)
            r = 1000*colours[-1]
            p = 0
            for i,key in enumerate(zip(colours,colours[1:])):
                a,b=second[i][key]
                r+=a
                p+=b
            end[run]=r,p
        for mask in range(1024):
            prefix = [row[2*c+(mask>>i & 1)] for i,row in enumerate(first)]
            t = sum(a for a,b in prefix)
            q = sum(b for a,b in prefix)
            for run,(u,v) in end.items():
                r,fee = t+u,q+v
                code = ((190*c+run)<<10)+mask
                pure = (c==0 and run==mask==0) or (c==1 and run==189 and mask==0)
                assert (fee==0)==pure and 0<=r<=ticks and fee>=0
                premiums.add(fee)
                if chart[r] is None:
                    chart[r]=[]
                chart[r].append((fee,code))
                cells+=1
    indices=[i for i,v in enumerate(chart) if v]
    gap=max(y-x for x,y in zip(indices,indices[1:]))
    assert cells==388096 and gap<=3 and max(premiums)<=8000
    print("profiles",cells,"ticks",len(indices),"max step",gap,
          "premiums",len(premiums),"maximum",max(premiums))
    return chart,premiums


def envelope(chart,premiums,g,c0):
    from check import exp_neg,show
    N=500000
    budget=g.B
    L=1/(F(1,N)+F(1600,budget))
    assert F(49999739,100)<L<F(49999741,100)
    # The common raw multiplier has its minimum when 5j+499000=L.
    common = 100*exp_neg(F(499000,L)+F(c0,budget))[0]
    assert common>36
    good_loss = F(9,4)/(2*L*(L-2))+F(8000,budget)
    far_loss = 81/(2*L*(L+9))
    end_loss = F(1000**2,2*L*(L-1000))
    tail_slope=min(F(1,499995)-1/L,1/L-F(1,500000))
    assert good_loss<end_loss<F(3,10**6)
    assert 36*(1-end_loss-F(500,501)) > F(1,100)  # any unlisted arc
    assert 36*(far_loss/(1+far_loss)-good_loss)>F(2,10**10)
    assert 36*(1-end_loss)*tail_slope/(1+tail_slope)>F(2,10**10)
    scale=10**32
    lookup={}
    for x in range(499988,500008):
        z=x/L
        for fee in premiums:
            t = 1-z-F(fee,budget)
            assert abs(t)<F(1,10000)
            approx=sum(t**k/factorial(k) for k in range(10))
            eps=2*abs(t)**10/factorial(10)
            a,b=(scale*z*(approx-eps))//1,-((-scale*z*(approx+eps))//1)
            assert 0<a<=b<=a+2
            lookup[x,fee]=a,b
    owners={chart[0][0][1],chart[-1][0][1]}
    closest=None
    evidence=json.loads((BASE/"panel-identification/transfer/general/certificate.json").read_bytes())["grid"]
    def row(code,t,phi):
        c,m=divmod(code>>10,190)
        z=(code&1023)^(1023*c)
        return f"{c} {m} {z} {t} {phi}\n".encode()
    # The other certificate uses a complemented mark label in the high band.
    # Hash the reconstructed table in that convention, after the independent
    # price and legitimacy tests above. No values are imported from that table.
    records=[None]*(380*1024)
    for tick,bucket in enumerate(chart):
        if not bucket:
            continue
        for price,code in bucket:
            records[code^(1023*(code//(190*1024)))]=row(code,tick,price)
    h=sha256()
    for data in records:
        if data is not None:
            h.update(data)
    assert h.hexdigest()==evidence["rows_sha256"]
    print("independent rows",h.hexdigest())
    del records
    win=sha256()
    for j in range(200):
        win.update(f"{j} ".encode()+row(chart[-1][0][1],499000,0))
    tight={}
    print("common raw scale >=",show(common,12))
    for j in range(200,100000):
        clauses=[]
        for x in range(499988,500008):
            r=x-5*j
            if 0<=r<=499000 and chart[r]:
                for fee,code in chart[r]:
                    a,b=lookup[x,fee]
                    clauses.append((a,b,code,r,fee))
        clauses.sort(reverse=True)
        lo,hi,code,r,fee=clauses[0]
        assert code not in owners,(j,code)
        owners.add(code)
        gap=lo-max(s[1] for s in clauses[1:])
        assert gap*36*10**10>scale,(j,clauses[:2])
        item=(gap,j,code,r,fee)
        if closest is None or item<closest:
            closest=item
        win.update(f"{j} ".encode()+row(code,r,fee))
        if gap*36*10**10<2*scale:
            tight.setdefault(gap,(j,code,r,fee,clauses[1][2:]))
        if j in (200,99999):
            print("endpoint neighbour j,code,r,fee,eta",j,code,r,fee,F(fee,1600))
    assert len(owners)==99802
    win.update(b"100000 "+row(chart[0][0][1],0,0))
    assert win.hexdigest()==evidence["winners_sha256"]
    print("independent winners",win.hexdigest())
    print("strict distinct",len(owners),"local grid bound",show(F(36*closest[0],scale),20),
          "first j,code,r,fee",closest[1:])
    def common_at(j):
        return tuple(100*L*t/(5*j+499000) for t in exp_neg(1+F(c0,budget)-5*j/L))
    levels=[]
    for gap,(j,code,r,fee,runner) in tight.items():
        u,v=common_at(j)
        levels.append((u*gap/scale,v*(gap+4)/scale,j,code,r,fee,runner,gap))
    levels.sort()
    LL,UU,j,code,r,fee,runner,gap=levels[0]
    assert UU<levels[1][0] and UU<common_at(j+1)[0]*gap/scale
    assert UU<F(2,10**10)
    near=[]
    for x in range(499988,500008):
        s=x-5*j
        if 0<=s<=499000 and chart[s]:
            for a,b in chart[s]:
                near.append((*lookup[x,a],b,s,a))
    near.sort(reverse=True)
    assert near[1][2:]==runner and near[1][0]>max(z[1] for z in near[2:])
    # At the actual tight pair, rebuild the full permutations, including all
    # contacts, in the original one-based task labels.
    for c,t,h in ((code,r,fee),runner):
        colour,run=divmod(c>>10,190)
        word=list(range(1,501))
        for i,v in enumerate(list(range(1,121,3))+list(range(121,501,2))):
            if (i<=40 and colour) or (i>40 and i<=40+run):
                word[v-1:v+1]=[v+1,v]
        for i in range(10):
            rot=2*colour+((c>>i)&1)
            for k in range(4):
                word[2+12*i+3*k]=3+12*i+3*((k+rot)%4)
        actual=g.judge(word)
        assert actual.legal and actual.R==t and actual.G==100*t and actual.C==c0+1600*t+h
    print("distinct small normalized gaps",len(tight))
    print("minimum raw gap",show(LL,29),show(UU,29,True),
          "j",j,"winner",row(code,r,fee).decode().strip(),
          "runner",row(*runner).decode().strip())


if __name__=="__main__":
    assert __debug__
    g,pure,starts,groups,c0=load()
    first,second=local(g,pure,starts,groups,c0)
    chart,premiums=profiles(first,second)
    envelope(chart,premiums,g,c0)
