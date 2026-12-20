"""Small independent finite checks of the signed-increment and budget claims."""
from itertools import combinations_with_replacement, permutations, product


def fee(order, out, p):
    tokens, C = 1, 0
    for x in order:
        C += tokens*p[x]+out[x]
        tokens += out[x]
    return C


def shortest(w, t):
    if all(t[x] == i for i,x in enumerate(w)):
        yield ()
    for i,(x,y) in enumerate(zip(w,w[1:])):
        if t[x] > t[y]:
            for suffix in shortest(w[:i]+(y,x)+w[i+2:],t):
                yield ((x,y),)+suffix


def extensions(t):
    # Independent event-chain construction using no permutation transitions.
    edges = {(x,y) for y in range(len(t)) for x in range(y) if t[x] > t[y]}
    pred = {e:set() for e in edges}
    for x in range(len(t)):
        right = sorted(e for e in edges if e[0]==x)
        left = sorted((e for e in edges if e[1]==x),reverse=True)
        assert not (left and right)
        seq = left+right
        for a,b in zip(seq,seq[1:]):
            pred[b].add(a)

    def visit(missing):
        if not missing:
            yield ()
        for e in missing:
            if not pred[e] & missing:
                for rest in visit(missing-{e}):
                    yield (e,)+rest
    return set(visit(edges))


def audit_words():
    for n in range(1,7):
        s = tuple(range(n))
        words, no321 = 0, 0
        for t in permutations(s):
            avoids = not any(t[x]>t[y]>t[z] for z in s for y in range(z)
                             for x in range(y))
            if n==6 and not avoids:
                continue
            raw = set(shortest(s,t))
            if avoids:
                assert raw == extensions(t)
                no321 += 1
            words += len(raw)
            out = [((i+2)*(t[i]+3)+i)%17 for i in s]
            p = [1+((3*i+1)*(t[i]+2))%11 for i in s]
            for path in raw:
                w = list(s)
                start = C = peak = fee(w,out,p)
                rise = fall = 0
                for x,y in path:
                    i = w.index(x)
                    assert w[i+1]==y
                    w[i],w[i+1] = y,x
                    delta = out[y]*p[x] - out[x]*p[y]
                    rise += max(0,delta)
                    fall += max(0,-delta)
                    C += delta
                    assert C == fee(w,out,p)
                    peak = max(peak,C)
                assert peak-max(C,start) <= min(rise,fall)
        print(f"n={n} word_count={words} no321={no321}",
              "all targets" if n<6 else "only 321-avoiding targets")


def audit_rectangles():
    checked = 0
    for n in range(2,7):
        s = tuple(range(n))
        for r in range(1,n):
            k = n-r
            rows = [i+j for i in reversed(range(r)) for j in range(k)]
            cols = [i+j for j in range(k) for i in reversed(range(r))]
            for data in product(((0,1),(0,2),(1,1),(1,2)),repeat=n):
                out,p = zip(*data)
                U,V = max(out),max(p)
                checked += 1
                start = fee(s,out,p)
                end = fee(s[r:]+s[:r],out,p)
                excess = []
                for order in (rows,cols):
                    w = list(s)
                    top = start
                    for i in order:
                        w[i],w[i+1] = w[i+1],w[i]
                        top = max(top,fee(w,out,p))
                    assert tuple(w)==s[r:]+s[:r]
                    excess.append(top-max(start,end))
                assert 4*min(excess) <= (r+1)*(k+1)*U*V
                if U:
                    wa = sum(y*V+x*U for y,x in data[:r])
                    wb = sum(y*V+x*U for y,x in data[r:])
                    assert 4*wa*excess[0] <= (r+1)**2*wb*U*V
                    assert 4*wb*excess[1] <= (k+1)**2*wa*U*V
    print("rectangular row/column checks",checked)


def direct_budget_distances(m):
    # The four colors are equal inside each class (full windows, no edges).
    # Every color word lifts by stable internal order. Swapping equal colors
    # does nothing in the quotient, and therefore cannot shorten the route.
    M = m*m
    full = (1<<(M+1))-1
    s = bytes([0]*m+[1]*m+[2]*m+[3]*m)
    goal = s[2*m:]+s[:2*m]
    out,p = (1,0,1,0),(1,1,1,1)
    start = fee(s,out,p)
    assert fee(goal,out,p)==start
    layer, visited = {s:full}, {s:full}
    dist = [None]*(M+1)
    # Bit sigma measures reachability with budget start + sigma.
    for length in range(1,8*M+1):
        future = {}
        for w,mask in layer.items():
            for i,(x,y) in enumerate(zip(w,w[1:])):
                if x==y:
                    continue
                v = w[:i]+w[i:i+2][::-1]+w[i+2:]
                if v not in visited:
                    short = max(0,fee(v,out,p)-start)
                    visited[v] = (1<<short)-1
                new = mask & ~visited[v]
                if new:
                    visited[v] |= new
                    if v==goal:
                        for sigma in range(M+1):
                            if new>>sigma & 1:
                                dist[sigma] = length
                        if visited[v]==full:
                            return dist
                    future[v] = future.get(v,0)|new
        layer = future
    raise AssertionError("all budgets should reach the endpoint")


def rectangle_distances(m):
    # For m<=4 evaluate the exact condition of §7 on every pair of profiles
    # and every downward-closed subtable. Bit r*m+c represents a positive pair.
    M = m*m
    queue = sorted(combinations_with_replacement(range(m+1),m),key=sum)
    rect = [[sum(1 << (x*m+y) for x in range(a) for y in range(b))
             for b in range(m+1)] for a in range(m+1)]
    members, previous = [], []
    for heights in queue:
        members.append([(heights[i]-1,m-1-i) for i in range(m) if heights[i]])
        previous.append([queue.index((*heights[:i],h-1,*heights[i+1:]))
                         for i,h in enumerate(heights)
                         if h>(heights[i-1] if i else 0)])
    dist = [8*M]*(M+1)
    for a,b in product(queue,repeat=2):
        K = 2*M-sum(a)-sum(b)
        if K>M:
            continue
        peaks = [0]
        for i in range(1,len(queue)):
            need = 0
            for row,col in members[i]:
                need |= rect[a[row]][b[col]]
            now = need.bit_count()-sum(queue[i])+1
            peaks.append(max(now,min(peaks[j] for j in previous[i])))
        for s in range(max(0,peaks[-1]-K),M+1):
            dist[s] = min(dist[s],4*M+2*K)
    return dist


def audit_bounds():
    T = lambda x:x*(x+1)//2
    for m in range(1,4):
        distances = direct_budget_distances(m)
        assert distances == rectangle_distances(m)
        print(f"m={m} exact distances by slack",distances)
        M = m*m
        for s,d in enumerate(distances):
            lo = next(k for k in range(M+1) if M*k >= T(max(M-s-k,0)))
            hi = min(max(T(r),M-s-m*r) for r in range(m+1))
            assert 4*M+2*lo<=d<=4*M+2*hi
            if m==3 and s in (2,3):
                print("m=3 slack, lower, actual, upper",s,4*M+2*lo,d,4*M+2*hi)
    # Second proposed integer formula (two simultaneous triangular profiles).
    m,s = 4,1
    assert min(max(T(r)+T(t),m*m-s-m*r-t) for r in range(m+1)
               for t in range(r+1)) == 6
    assert T(16-1-4)>16*4
    four = rectangle_distances(m)
    assert four[s]==74
    print("m=4 rectangle distances",four)
    print("m=4 slack=1 predicted 76, lower 74, see witness.py for 74")


def examples():
    def validate(seq, windows, links=()):
        for w in seq:
            assert sorted(w) == sorted(seq[0])
            assert all(a<=w.index(str(x))+1<=b for x,(a,b) in windows.items())
            assert all(w.index(str(x))<w.index(str(y)) for x,y in links)
        for v,w in zip(seq,seq[1:]):
            assert any(w==v[:i]+v[i:i+2][::-1]+v[i+2:] for i in range(len(v)-1))
    validate("1234 1324 3124 3142 3412 4312 4321 4231".split(),{2:(2,4),3:(1,3)})
    validate("1234 2134 2314 2341 2431 4231 4321".split(),{2:(1,3),3:(2,3)})
    for seq in ["123 213 231".split(),"123 132 312 321 231".split()]:
        validate(seq,{})
        print("three-task witness",seq,
              [fee([int(x)-1 for x in w],(1,2,0),(1,1,1)) for w in seq])
    assert all(fee(nxt,(1,2,0),(1,1,1))>10 or nxt.index(1)>nxt.index(2)
               for nxt in ((1,0,2),(0,2,1)))


if __name__ == "__main__":
    examples()
    audit_words()
    audit_rectangles()
    audit_bounds()
