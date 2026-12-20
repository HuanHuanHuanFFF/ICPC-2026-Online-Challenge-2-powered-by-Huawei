"""Independent order enumeration, normalized rank couplings and the odd five-cycle."""
from collections import Counter, defaultdict
from itertools import combinations, permutations, product
from fractions import Fraction as F


def orders():
    # With a strict total ordering, the vanishing parity sum is a positive
    # linear combination of successive cumulative parity imbalances.
    possible=set()
    edges=[(a,a^(1<<j)) for a in range(8) if a.bit_count()%2==0 for j in range(3)]
    for order in permutations(range(8)):
        parity=0
        cumulative=[]
        for x in order:
            parity+=1-2*(x.bit_count()%2)
            cumulative.append(parity)
        if max(cumulative)>0>min(cumulative):
            possible.add(tuple(order.index(a)<order.index(b) for a,b in edges))
    special=0
    matching=Counter()
    for row in possible:
        regular=False
        rank={}
        all_edges=[(u,v) if sign else (v,u) for sign,(u,v) in zip(row,edges)]
        for j in range(3):
            ok=True
            local={}
            for value in (0,1):
                face=[a for a in range(8) if a>>j&1==value]
                arrows={(x,y) if sign else (y,x) for sign,(x,y) in zip(row,edges)
                        if x in face and y in face}
                ok &= len({x for x,y in arrows})==3 and len({y for x,y in arrows})==3
                for x in face:
                    local[x]=int(not any(i==x for i,y in arrows))-int(not any(y==x for i,y in arrows))
            if ok and not regular: rank=local
            regular |= ok
        if not regular:
            exceptional=row.count(True)<6
            minority=[pair for bit,pair in zip(row,edges) if bit==exceptional]
            assert len(minority)==3 and len(set.intersection(*(set(e) for e in minority)))==1
            special+=1
        else:
            assert Counter(rank.values())=={-1:2,0:4,1:2}
            candidates=[]
            for singleton in range(3):
                for a,b in product((0,1),repeat=2):
                    def score(u):
                        v=(u>>singleton)&1
                        return (v^a)+((u.bit_count()-v+b)%2)-1
                    if all(score(y)>score(x) for x,y in all_edges):
                        candidates.append((singleton,a,b))
            bad=[(x,y) for x,y in all_edges if rank[x]>=rank[y]]
            assert len(candidates)==(not bad)
            if bad:
                x,y=bad[0]
                adjusted=[-2*rank[u]+(u==x)-(u==y) for u in range(8)]
                assert sum(adjusted)==0 and sum(v*v for v in adjusted)<=18
            matching[bool(candidates)]+=1
    print("distinct strict orders up to edge orientation: regular",len(possible)-special,
          "special",special)
    assert (len(possible)-special,special)==(1148,16)
    print("regular orientations matching a dimer and singleton", dict(matching))
    assert matching=={True:12,False:1136}


def ranks(x,y):
    # Explicitly check both cumulative inequalities on every adjacent total rank.
    n=len(x)+len(y)-1
    sums=[]
    last=None
    for r in range(n):
        parts=[x[i]*y[r-i] if 0<=r-i<len(y) else 0 for i in range(len(x))]
        sums.append(sum(parts))
        cur=[F(sum(parts[:i]),sum(parts)) for i in range(1,len(x)+1)]
        if last is not None:
            assert all((last[i-1] if i else 0)<=cur[i]<=last[i] for i in range(len(x)))
        last=cur
    assert all(b*b>=a*c for a,b,c in zip(sums,sums[1:],sums[2:]))
    return sums


def bound(n):
    qmax=[]
    for inv in range(n+1):
        ans=0
        for included in product((0,1),repeat=n):
            f=[1]
            for i,keep in enumerate(included):
                if keep:
                    f=ranks(f,[3,3,1] if i<inv else [1,3,3])
            ans+=max(f)
        qmax.append(ans)
    # Add the widths for the separate chain choices. If a component is missing
    # an element it is dominated by a 2+2+2+1 chain cover.
    costs=[(3,2,2,1),(3,3,1,1),(2,2,2,1)]
    envelopes=[]
    for shape in combinations_with_replacement3(n):
        value=0
        for choices in product(*(costs[i] for i in shape)):
            f=[1]
            for x in choices: f=ranks(f,[1]*x)
            value+=max(f)
        envelopes.append(value)
    print(f"g={n} mixed chain max={max(envelopes[1:])} all special bounds={qmax}")
    assert max(envelopes[1:])==[0,4,25,168,1200][n]
    assert qmax==[[],[4,4],[25,26,25],[172,171,171,172],[1201,1195,1212,1195,1201]][n]


def combinations_with_replacement3(n):
    for a in range(n,-1,-1):
        for b in range(n-a+1):
            yield (0,)*a+(1,)*b+(2,)*(n-a-b)


def forbidden(words):
    # A direction variable is indexed only by the two neighbors. Two
    # opposite corners at distance 2 impose a parity equation on two signs.
    edges=defaultdict(list)
    pairs=[(i,(i+2)%5) for i in range(5)]
    for w in words:
        def variable(i):
            return 4*i+2*(w>>((i-1)%5)&1)+(w>>((i+1)%5)&1)
        for i,j in pairs:
            if (w^(1<<i)^(1<<j)) in words:
                a,b=variable(i),variable(j)
                t=1^(w>>i&1)^(w>>j&1)
                edges[a].append((b,t))
                edges[b].append((a,t))
    labels={}
    groups=[]
    for start in range(20):
        if start in labels: continue
        labels[start]=0
        seen=[start]
        for v in seen:
            for u,s in edges[v]:
                if u in labels:
                    if labels[u] != (labels[v]^s):
                        return "parity"
                else:
                    labels[u]=labels[v]^s
                    seen.append(u)
        groups.append(seen)
    # A global reversal of signs is immaterial.
    for bits in product((0,1),repeat=len(groups)-1):
        value=[0]*5
        for group,bit in zip(groups,(0,)+bits):
            for x in group:
                value[x//4] |= (labels[x]^bit)<<(x%4)
        if all(v not in (6,9) for v in value): return "open"
    return "affine"


def five():
    even={v for v in range(32) if v.bit_count()%2==0}
    odd=set(range(32))-even
    limit=0
    for size in range(1,9):
        for side in combinations(even,size):
            opposite=odd-{v^(1<<j) for v in side for j in range(5)}
            if opposite:
                limit=max(limit,size+len(opposite))
    stats=Counter(forbidden(set(combo)) for bank in [even,odd] for combo in combinations(bank,13))
    print(f"five-cycle: mixed width={limit} monochrome 13-subsets={dict(stats)}")
    assert limit==12 and not stats["open"]


if __name__=="__main__":
    orders()
    for n in range(1,5):
        bound(n)
    five()
