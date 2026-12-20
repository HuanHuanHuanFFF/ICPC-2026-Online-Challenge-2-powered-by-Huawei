"""One symbolic price and one zero-price control on supplied switch pairs."""
from decimal import Decimal as D
from fractions import Fraction as F
from itertools import combinations, product
from hashlib import sha256
import gzip
import json

from audit import HERE, Input


def split(word):
    # Each return to the same tree vertex bounds one whole incident branch.
    n = len(word)//2
    if n<=1:
        return [word]
    stack = []
    seen = set()
    returns = {-1:[]}
    for pos,x in enumerate(word):
        returns[stack[-1] if stack else -1].append(pos)
        if x not in seen:
            stack.append(x)
            seen.add(x)
            returns[x] = []
        else:
            assert stack.pop()==x
    assert not stack
    for positions in returns.values():
        end = positions[1:]+[positions[0]+2*n]
        if all(b-a<=2*((n+1)//2) for a,b in zip(positions,end)):
            groups = [(word+word)[a:b] for a,b in zip(positions,end)]
            break
    else:
        raise AssertionError("no edge-balanced centroid")
    while len(groups)>3:
        for i in range(len(groups)):
            a,b = groups[i],groups[(i+1)%len(groups)]
            if len(a)+len(b)<=2*((n+1)//2):
                groups = groups[i:]+groups[:i]
                groups[:2] = [a+b]
                break
        else:
            raise AssertionError("unmergeable ring")
    assert len(groups) in (2,3)
    return groups


def layers(n):
    # Only choose a size bound, before looking at any task data.
    def schedules(size):
        if size<=2:
            yield ()
            return
        for skip in (1,2):
            for sub in schedules((size+(1<<skip)-1)>>skip):
                yield (skip,)+sub
    def charge(steps,size):
        if not steps:
            return (2*size,2*size)
        depth,*rest = steps
        a,b = charge(rest,(size+(1<<depth)-1)>>depth)
        gap = 3**depth-1
        return min(2*size,gap+a),min(2*size,gap+a+b)
    return min((charge(plan,n)[1],plan) for plan in schedules(n))


def merge(word,plan,cost,value):
    ids = sorted(set(word))
    U,V = sum(cost[i] for i in ids),sum(value[i] for i in ids)
    if len(ids)<=2 or not plan:
        return U,V,[(abs(U),{i:F(1) for i in ids})]
    clusters = [word]
    for _ in range(plan[0]):
        clusters = [h for part in clusters for h in split(part)]
    before,after = [],[]
    queues = [[],[]]
    slope = F(V,U) if U else F(0)
    for child in clusters:
        u,v,pieces = merge(child,plan[1:],cost,value)
        if not u:
            (before if v>=0 else after).extend(pieces)
        else:
            queues[int(u>0)].append((F(v-slope*u,abs(u)),pieces))
    if U:
        queues[int(U<0)].append((F(0),[(abs(U),{})]))
    left,right = [[part for _,parts in sorted(q,key=lambda x:-x[0]) for part in parts][::-1]
                  for q in queues]
    segments = before
    while left or right:
        # A plateau on either side consumes no progress of the other side.
        if left and not left[-1][0]:
            segments.append(left.pop())
            continue
        if right and not right[-1][0]:
            segments.append(right.pop())
            continue
        length = min(left[-1][0],right[-1][0])
        inc = {}
        for q in (left,right):
            size,dx = q.pop()
            assert size>0
            for i,step in dx.items():
                inc[i] = F(length,size)*step
            if size>length:
                q.append((size-length,{i:step-inc[i] for i,step in dx.items()}))
        real = sum(cost[i]*x for i,x in inc.items())
        assert real*U>=0 and real.denominator==1
        segments.append((abs(real.numerator),inc))
    segments.extend(after)
    return U,V,segments


def projections(g):
    labels = g.labels
    k = g.n//2
    a,b = [g.read([t]*k) for t in (0,1)]
    cost = []
    gain = [0]*k
    risk = [0]*k
    for i in range(k):
        f = [0]*k
        f[i] = 1
        cost.append(g.read(f)[2]-a[2])
    word = [2*i+int(g.windows[2*i][0]!=p) for p,i in enumerate(labels)]
    low = high = 0
    for x,y in zip(word,word[1:]):
        gain[x//2]+=g.S[x^1][y^1]-g.S[x][y]
        risk[x//2]+=g.R[x^1][y^1]-g.R[x][y]
        values = [g.R[x^i][y^j] for i,j in product((0,1),repeat=2) if i==j or x//2!=y//2]
        low+=min(values)
        high+=max(values)
    assert (sum(gain),sum(risk),sum(cost))==tuple(v-u for u,v in zip(a[:3],b[:3]))
    return (a,b),cost,gain,risk,(low,high)


def price_lines(ends,budget,ranges,L):
    lines = []
    for x,r,c,_ in ends:
        for rr in ranges:
            factor = (-D(c)/budget-D(rr)/500000).exp()
            lines.append(((D(x)/100000-L)*factor,(D(rr-r)/1000-L)*factor))
    return lines


def best(lines):
    values = {D(0)}
    for (x,u),(y,v) in combinations(lines,2):
        if u!=v:
            q = (x-y)/(v-u)
            if q>0:
                values.add(q)
    choose = max(values,key=lambda p:(min(x+p*v for x,v in lines),-p))
    return F(int((choose*10**8).to_integral_value()),10**8)


def test(row):
    g = Input(row)
    k = g.n//2
    L,plan = layers(k)
    assert L<=70
    ends,cost,gain,risk,ranges = projections(g)
    low = min(v[3] for v in ends)
    reference = (g.base+100000*(g.n-1))/D(100000)
    xmin = D(min(v[0] for v in ends))/100000
    lines = price_lines(ends,g.b,ranges,L)
    result = dict(name=row["name"],plan=list(plan),L=L,risk_interval=ranges)
    for label,price in (("price",best(lines)),("zero",F(0))):
        value = [F(dx,100000)-price*F(dr,1000) for dx,dr in zip(gain,risk)]
        U,V,path = merge(g.labels,plan,cost,value)
        x = [F(0)]*k
        bits = [0]*k
        order = []
        paid = F(0)
        val = F(0)
        floor = D(1)
        peak = 0
        def observe(i):
            nonlocal floor
            assert bits[i]==0
            bits[i] = 1
            order.append(i)
            X,R,C,ps = g.read(bits)
            assert C<=ends[0][2]+paid<=g.b
            diff = F(X-ends[0][0],100000)-price*F(R-ends[0][1],1000)
            assert diff>=val-L*(1+price)
            floor = min(floor,ps/low)
        for size,dx in path:
            flags = [2 if i in dx or 0<x[i]<1 else int(x[i]) for i in range(k)]
            count = sum(flags[a]==2 or flags[b]==2 or flags[a]!=flags[b]
                        for a,b in zip(g.labels,g.labels[1:]+g.labels[:1]))
            peak = max(peak,count)
            assert count<=L
            for i in dx:
                if x[i]==0 and cost[i]<0:
                    observe(i)
            old = paid
            for i,step in dx.items():
                assert step>0 and x[i]+step<=1
                x[i]+=step
                paid+=step*cost[i]
                val+=step*value[i]
            assert abs(paid-old)==size
            assert (paid-old)*U>=0
            assert val>=(V*paid/U if U else min(0,V))
            for i in dx:
                if x[i]==1 and cost[i]>=0:
                    observe(i)
        assert all(t==1 for t in x) and sorted(order)==list(range(k))
        p = D(price.numerator)/price.denominator
        lower = 100*max(D(0),min(v+p*s for v,s in lines))/(reference*low)
        assert floor+D("1e-45")>=lower
        result[label]=dict(order=order,lambda_exact=str(price),ratio=f"{floor:.12f}",
                           peak=peak,lower=f"{lower:.12f}",segments=len(path))
    if xmin>L:
        # Uniform tangent certificate, before rounding the line intersection.
        omega = abs(D(U)/g.b)+D(ranges[1]-ranges[0])/500000
        shift = 1-omega/(omega.exp()-1) if omega else D(0)
        rho = (1-shift)*shift.exp()
        lower = rho*(1-D(L)/xmin)*(-D(L)/500).exp()
        first = min((D(v[0])/100000-L)*(-D(v[2])/g.b-D(v[1])/500000-D(L)/500).exp()
                    for v in ends)
        xi = D(min(v[2] for v in ends))/g.b+D(ranges[0])/500000
        tangent = first*(xi+shift).exp()/500
        guaranteed = 100*min(v+tangent*s for v,s in lines)/(reference*low)
        assert guaranteed+D("1e-45")>=lower
        assert lower>=D("0.53")*(1-D(70)/xmin)
        if not U:
            assert lower>=D("0.76")*(1-D(70)/xmin)
    return result


if __name__=="__main__":
    assert __debug__
    blob = gzip.decompress((HERE/"pressure.json.gz").read_bytes())
    data = json.loads(blob)
    size_costs = [layers(k)[0] for k in range(1,251)]
    assert max(size_costs)<=70
    panel = [test(row) for row in data["front"]]
    output = dict(input_sha256=sha256(blob).hexdigest(),size_costs=size_costs,panel=panel,
                  equal_endpoints=test(data["back"][-1]))
    print("bounds",max(size_costs),"samples",len(panel))
    print("price",sum(v["price"]["lambda_exact"]!="0" for v in panel))
    packed = (json.dumps(output,separators=(",",":"))+"\n").encode()
    (HERE/"price.json.gz").write_bytes(gzip.compress(packed,mtime=0))
