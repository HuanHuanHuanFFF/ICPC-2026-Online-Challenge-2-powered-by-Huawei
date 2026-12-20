"""Read only the frozen 500-task tail input. All task and slot numbers are one based."""
from collections import Counter
from hashlib import sha256
from math import comb,factorial
from pathlib import Path
import gzip
import json
import sys

HERE = Path(__file__).resolve().parent
EVIDENCE = HERE.parents[1]
sys.path.insert(0,str(EVIDENCE/'given-routes'))
from given_routes import Graph
from native_input import native_bytes

SHA = 'fe94f9ce31710dbf88bb0bc8bd6b22a1dc95723893940d1f0501d0e034f68e96'
TAIL = (230,243,231,242,232,241,233,240,234,239,235,238,236,237)
Z = tuple(2*i for i in range(1,244))
X = tuple(range(487,501))
EX = (1,2,3,4,5,6,159,180)
V = (1,1,1,1,1,72,9996,3241)
F0, FM, FE = 10043328,22935370,66745688
B = 3337294443328


def physical(free):
    assert len(free)==257
    return tuple(v for i in range(243) for v in (2*i+1,free[i]))+tuple(free[243:])


def endpoints():
    low=tuple(range(1,501))
    z=Z[:229]+tuple(2*i for i in TAIL)
    high=physical(X+z)
    peak=physical(z[:157]+X+z[157:])
    near=physical(z[:156]+X[:1]+z[156:157]+X[1:]+z[157:])
    return low,high,peak,near


def input_data():
    raw=gzip.decompress((HERE.parent/'tail.in.gz').read_bytes())
    assert sha256(raw).hexdigest()==SHA
    low,high,_,_=endpoints()
    assert native_bytes(raw,low)==(raw,(0,0))
    g=Graph.parse(raw)
    assert (g.n,g.L,g.B,g.Q)==(500,1,B,7812944)
    assert tuple(x for x in g.O[1:] if x)==(50000,)*14
    special=dict(zip(EX,V))
    for x in range(1,501):
        if x in X:
            params=(50000,1,1,(1,500))
        elif x%2:
            params=(0,special.get((x+1)//2,10000),1,(x,x))
        else:
            params=(0,10000,1,(x,500))
        assert (g.O[x],g.p[x],g.q[x],g.windows[x])==params
    target=set(zip(X,X[1:]))|set(zip(Z[:228],Z[1:229]))|{(458,2*i) for i in TAIL}
    assert set(g.edges)==target and len(target)==len(g.edges)==255
    paid={(x,y):(100000,1000) for x,y in zip(high,high[1:])}
    paid.update({(315,487):(8739,0),(327,493):(46800,468),(486,487):(13314,0)})
    for t in range(8,15):
        j=t+157
        paid[2*j-1,486+t]=paid[486+t,2*j+1]=(100000,1000)
    assert len(paid)==516
    for i in range(1,501):
        for j in range(1,501):
            assert (g.G[i][j],g.R[i][j])==paid.get((i,j),(0,0))
    return g


def direct(g,w):
    assert len(set(w))==len(w)==500
    pos=[0]*501
    fee=0
    tokens=g.L
    gain=risk=0
    prev=0
    for t,x in enumerate(w,1):
        pos[x]=t
        lo,hi=g.windows[x]
        assert lo<=t<=hi
        fee+=tokens*g.p[x]+g.q[x]*g.O[x]
        tokens+=g.O[x]
        gain+=g.G[prev][x]
        risk+=g.R[prev][x]
        prev=x
    assert all(pos[x]<pos[y] for x,y in g.edges)
    assert fee<=B and (fee-F0)%50000==0
    return (fee-F0)//50000,gain,risk


def item(g,w):
    F,G,R=direct(g,w)
    raw=g.judge(w)
    assert raw.legal and (raw.C,raw.G,raw.R)==(F0+50000*F,G,R)
    free=tuple(w[i] for i in range(1,486,2))+w[486:]
    loc={v:i for i,v in enumerate(free,1)}
    indices=[loc[x] for x in X]
    c=[pos-t for t,pos in enumerate(indices,1)]
    assert c==sorted(c)
    # Cross-check both fee decompositions.
    prices=[0]+[g.p[2*i-1] for i in range(1,244)]
    first=sum(10000*(243-u)+sum(prices[j+1:]) for u,j in zip(c,indices))
    delays=[loc[x]-i for i,x in enumerate(Z,1)]
    assert min(delays)>=0
    second=10000*sum(delays)+sum(sum(prices[i+1:loc[x]+1]) for i,x in enumerate(Z,1))
    assert first==second==F
    tail_arcs=[(u//2,v//2) for u,v in zip(w[485:],w[486:])
               if u in Z[229:] and v in Z[229:] and g.R[u][v]==1000]
    data=(' '.join(map(str,w))+'\n').encode('ascii')
    return dict(fee=raw.C,F=F,gain_milli=G,risk_milli=R,bonus_milli=G-100*R,
                raw=str(raw.score),sha=sha256(data).hexdigest(),c=c,arcs=tail_arcs),data


def formula(e):
    if e==13:
        return 2730000
    r=(e+1)//2
    return 10000*(2*r*r+(23 if e%2 else 27)*r)


def upper_order(g,mask):
    # Equality in the earliest-slot bound. Reverse the order of disjoint
    # runs of the prescribed arcs, avoiding any unrequested join.
    runs=[]
    for i,x in enumerate(TAIL):
        if i and mask>>(i-1)&1:
            runs[-1].append(x)
        elif (mask>>i)&1 or x==243:
            runs.append([x])
    suffix=tuple(x for block in reversed(runs) for x in block)
    subset=set(suffix)
    assert 243 in subset and len(subset)==len(suffix)
    q=iter(X)
    first=tuple(next(q) if i in subset else 2*i for i in range(1,243))
    w=physical(first+tuple(2*i for i in suffix)+tuple(q))
    F,G,R=direct(g,w)
    must=10000*(2*sum(243-i for i in subset)+comb(len(subset),2))
    assert F==must
    got=set(zip(w[485:],w[486:]))
    assert sum(1<<j for j,(x,y) in enumerate(zip(TAIL,TAIL[1:])) if (2*x,2*y) in got)==mask
    assert R==1000*mask.bit_count() and G==100*R+(13314 if mask==0 else 0)
    return F,w


def explicit(g):
    rows={}
    kept={}
    for label,w in zip(('L','E','M','N'),endpoints()):
        row,data=item(g,w)
        rows[label]=row
        kept[label]=data
    assert [rows[q]['F'] for q in 'LEMN']==[0,FE,FM,FM+20000]
    assert [rows[q]['gain_milli'] for q in 'LEMN']==[13314,49900000,17155539,17146800]
    assert [rows[q]['risk_milli'] for q in 'LEMN']==[0,499000,171468,171468]
    best={}
    hits=Counter()
    fingerprint=sha256()
    for mask in range(1<<13):
        F,w=upper_order(g,mask)
        e=mask.bit_count()
        hits[e]+=1
        assert F>=formula(e)>=145000*e
        fingerprint.update(f'{mask} {F}\n'.encode('ascii'))
        if F==formula(e):
            assert e not in best
            assert mask==((1<<(e+1))-2 if e<13 else 8191)
            best[e]=mask
            row,data=item(g,w)
            rows[f'e{e}']=dict(mask=mask,**row)
            kept[f'e{e}']=data
    assert all(hits[e]==comb(13,e) for e in range(14)) and len(best)==14
    origin=list(range(1,501))
    origin[461],origin[486]=origin[486],origin[461]
    assert kept['e1']==(' '.join(map(str,origin))+'\n').encode('ascii')
    # Prefix and tail orders. All combinatorial counts exclude no word by budget.
    counts=[comb(228+h,h)*15**(14-h)*factorial(14)//factorial(14-h) for h in range(15)]
    anchored=comb(243,14)*factorial(14)
    total=sum(counts)
    return dict(input_sha=SHA,cases=rows,thresholds_digest=fingerprint.hexdigest(),
                legal_count=total,anchored_count=anchored,late_count=total-anchored,
                first_229_counts=counts),kept


if __name__=='__main__':
    data,words=explicit(input_data())
    folder=HERE/'words'
    for label,raw in words.items():
        assert (folder/(label+'.txt')).read_bytes()==raw
    assert (HERE/'cases.json').read_bytes()==(json.dumps(data,indent=2)+'\n').encode('ascii')
    print(data['legal_count'],data['anchored_count'],data['late_count'])
    for k,r in data['cases'].items():
        print(k,r['F'],r['fee'],r['gain_milli'],r['risk_milli'],r['raw'][:22])
