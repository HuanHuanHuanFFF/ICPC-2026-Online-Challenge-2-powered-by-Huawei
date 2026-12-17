"""M / T208–211: independent tiny exhaustive oracle. Written but NOT run.
Python 3.10+, assertions required; no file/network I/O. One synthetic input per call.
Examples planned: python3 -B chart_audit.py --kind ring --n 6
                  python3 -B chart_audit.py --kind planted --n 7 --seed 902
All labels and positions are zero-based. No budget filtering.
"""
from argparse import ArgumentParser
from collections import Counter, deque
from itertools import combinations, permutations, product
from math import isqrt, prod
from random import Random


def edge(x,y):
    return (x,y) if x < y else (y,x)


def adj(vs, es):
    a = {i:set() for i in vs}
    for i,j in es:
        a[i].add(j)
        a[j].add(i)
    return a


def distances(a, s):
    d = {s:0}
    q = deque([s])
    while q:
        i = q.popleft()
        for j in a[i]:
            if j not in d:
                d[j] = d[i]+1
                q.append(j)
    return d


def components(a):
    left = set(a)
    while left:
        c = set(distances(a,min(left)))
        left -= c
        yield c


def fundamental(vs, es):
    """Spanning forest followed by a simple cycle for every omitted edge."""
    parent = {x:x for x in vs}
    tree = adj(vs,[])
    def root(x):
        while parent[x] != x:
            x = parent[x]
        return x
    for x,y in sorted(es):
        a,b = root(x),root(y)
        if a != b:
            parent[a] = b
            tree[x].add(y)
            tree[y].add(x)
            continue
        d = distances(tree,x)
        path = [y]
        v = y
        while v != x:
            v = next(i for i in tree[v] if d[i] == d[v]-1)
            path.append(v)
        yield (x,y),tuple(path)


def pairs(word):
    return list(zip(word,word[1:]+word[:1]))


def require_cycle_lattice(chords, circuits):
    """Primitive full rank in fundamental-cycle coordinates, using integer row ops."""
    if not chords:
        return
    rows = set()
    for word in circuits:
        coeff = Counter()
        for x,y in pairs(word):
            coeff[edge(x,y)] += 1 if x < y else -1
        rows.add(tuple(coeff[e] for e in chords))
    rows = [list(r) for r in rows if any(r)]
    for j in range(len(chords)):
        while True:
            candidates = [i for i,r in enumerate(rows) if r[j]]
            assert candidates, ('no pivot', j, chords)
            k = min(candidates,key=lambda i:abs(rows[i][j]))
            p = rows[k]
            if len(candidates) == 1:
                assert abs(p[j]) == 1, ('nonprimitive',j,p)
                rows.pop(k)
                break
            for i in candidates:
                if i != k:
                    u = rows[i][j]//p[j]
                    rows[i] = [a-u*b for a,b in zip(rows[i],p)]


def gen(n, kind, rng):
    dag = set()
    lo,hi = [0]*n,[n-1]*n
    op,pr = [rng.randrange(10) for _ in range(n)],[rng.randrange(1,12) for _ in range(n)]
    if kind == 'ring':
        assert n%2 == 0 and n >= 4
        k = n//2
        dag = {(i,k+j) for i,j in product(range(k),repeat=2)
               if i not in (j,(j+1)%k)}
        hi[:k],lo[k:] = [k]*k,[k-1]*k
        op,pr = [0]*n,[1]*n
        op[k],pr[0] = 1,2
    elif kind == 'planted':
        dag = {(a,b) for a,b in combinations(range(n),2) if rng.randrange(9) < 2}
        lo = [rng.randint(0,i) for i in range(n)]
        hi = [rng.randint(i,n-1) for i in range(n)]
    elif kind == 'twochains':
        dag = {(i,i+2) for i in range(n-2)}
    elif kind == 'nested':
        for i in range(1,n-1):
            lo[i],hi[i] = 1,n-2
    else:
        assert kind == 'open'
    return dag,lo,hi,op,pr


def verify(n, data):
    dag,lo,hi,op,pr = data
    def feasible(w):
        if any(not lo[i] <= k <= hi[i] for k,i in enumerate(w)):
            return False
        pos = {x:i for i,x in enumerate(w)}
        return all(pos[x] < pos[y] for x,y in dag)
    def cost(w):
        size,ans = 1,0
        for i in w:
            ans += size*pr[i]+op[i]
            size += op[i]
        return ans
    def d(i,j):
        return op[j]*pr[i]-op[i]*pr[j]
    def walk(c):
        return sum(d(i,j) for i,j in pairs(c))
    def shorten(c,es):
        assert walk(c)
        for i,j in combinations(range(len(c)),2):
            if j-i not in (1,len(c)-1) and edge(c[i],c[j]) in es:
                u,v = c[i:j+1],c[j:]+c[:i+1]
                assert walk(u)+walk(v) == walk(c)
                return shorten(u if walk(u) else v,es)
        return c

    words = {w for w in permutations(range(n)) if feasible(w)}
    assert tuple(range(n)) in words
    support = {(i,t) for w in words for t,i in enumerate(w)}
    modules = list(components(adj(range(n),support)))
    stats = Counter(words=len(words),modules=len(modules))
    bound = max(6,2*min(n//2,1+isqrt(len(dag)+1)))
    cart = 1
    for mod in modules:
        slots = sorted(mod)
        m = len(mod)
        local = {tuple(w[t] for t in slots) for w in words}
        cart *= len(local)
        def lift(w):
            u = list(range(n))
            for t,x in zip(slots,w):
                u[t] = x
            assert tuple(u) in words
            return tuple(u)
        def witness(left,right):
            assert len(left) == len(right) and 2*len(left) <= bound
            assert all(w in words for w in left+right)
            for i in range(n):
                assert Counter(w[i] for w in left) == Counter(w[i] for w in right)
            assert sum(map(cost,left)) != sum(map(cost,right))
            stats['witnesses'] += 1
            stats['max_size'] = max(stats['max_size'],2*len(left))
        low = {x:min(w.index(x) for w in local) for x in mod}
        high = {x:max(w.index(x) for w in local) for x in mod}
        dirs = {x:set() for x in mod}
        for i,j in dag:
            if i in mod and j in mod:
                dirs[i].add(j)
        reach = {x:distances(dirs,x) for x in mod}
        for a in range(m):
            for b in range(a,m):
                q = sum(low[i] >= a and high[i] <= b for i in mod)
                if (a,b) != (0,m-1):
                    assert q < b-a+1
        for t in range(1,m):
            charts = {}
            for w in sorted(local):
                charts.setdefault(frozenset(w[:t]),[]).append(w)
            nodes = list(charts)
            h = adj(nodes,[(i,j) for i,j in combinations(nodes,2) if len(i-j)==1])
            stats['charts'] += len(nodes)
            # T208 horizontal folding for every I,J and root.
            for r in nodes:
                dist = distances(h,r)
                assert dist == {i:len(r-i) for i in nodes}
                down = {i:{u for u in h[i] if dist[u] < dist[i]} for i in nodes}
                for i,j in combinations(nodes,2):
                    if j not in h[i] or dist[i] != dist[j]:
                        continue
                    stats['same_depth_edges'] += 1
                    if down[i] & down[j]:
                        continue
                    stats['parallel_required'] += 1
                    assert any(i-a == j-b and a-i == b-j and b in h[a]
                               for a,b in product(down[i],down[j]))
            e,live,left,right = {},{},{},{}
            examples = {}
            circuits = []
            local_cycles = []
            for i,ws in charts.items():
                left[i] = {w[t-1] for w in ws if high[w[t-1]] >= t}
                right[i] = {w[t] for w in ws if low[w[t]] < t}
                e[i] = set()
                for w in ws:
                    a,b = w[t-1:t+1]
                    u = w[:t-1]+(b,a)+w[t+1:]
                    if u in local:
                        e[i].add(edge(a,b))
                        examples[(a,b)] = w,u
                assert e[i] == {edge(a,b) for a,b in product(left[i],right[i])
                                if b not in reach[a] and a not in reach[b]}
                live[i] = {v for xy in e[i] for v in xy}
                for chord,path in fundamental(mod,e[i]):
                    circuits.append(path)
                    local_cycles.append((i,path))
            jset = set().union(*e.values())
            # Shared-label and triangle claims of T209.
            for i,j in combinations(nodes,2):
                if j not in h[i]:
                    continue
                x,y = next(iter(i-j)),next(iter(j-i))
                la,ra = x in left[i],y in right[i]
                assert la == (y in left[j]) and ra == (x in right[j])
                assert live[i]&live[j]
                stats['flags_'+str(int(la))+str(int(ra))] += 1
                if not la:
                    assert left[i] == left[j] and left[i]
                    if ra:
                        assert all(edge(a,b) in jset for a,b in combinations(left[i],2))
                if not ra:
                    assert right[i] == right[j] and right[i]
                    if la:
                        assert all(edge(a,b) in jset for a,b in combinations(right[i],2))
                if not la and not ra:
                    assert e[i] == e[j]
            for x in mod:
                z = {i for i in nodes if x in live[i]}
                if z:
                    sub = {i:h[i]&z for i in z}
                    assert set(distances(sub,next(iter(z)))) == z
            tris = [p for p in combinations(sorted(mod),3)
                    if all(edge(a,b) in jset for a,b in pairs(p))]
            circuits.extend(tris)
            full = list(fundamental(mod,jset))
            require_cycle_lattice([c for c,_ in full],circuits)
            stats['global_rank'] += len(full)
            bad = any(walk(p) for c,p in full)
            if not bad:
                continue
            # Extract a literal witness in full physical coordinates, independently
            # enumerating charts rather than using T212's descending oracle.
            tri = next((p for p in tris if walk(p)),None)
            if tri:
                lr = [examples[xy] for xy in pairs(tri)]
                witness([lift(a) for a,b in lr],[lift(b) for a,b in lr])
            else:
                i,path = next((i,p) for i,p in local_cycles if walk(p))
                ring = shorten(path,e[i])
                a = set(ring)&i
                b = set(ring)-i
                assert len(a) == len(b)
                assert all((x,y) in dag for x,y in product(a,b) if edge(x,y) not in e[i])
                l = {x:next(w[:t-1] for w in charts[i] if w[t-1] == x) for x in a}
                r = {y:next(w[t+1:] for w in charts[i] if w[t] == y) for y in b}
                chosen = []
                for x,y in pairs(ring):
                    if x not in a:
                        x,y = y,x
                    chosen.append(lift(l[x]+(y,x)+r[y]))
                witness(chosen[::2],chosen[1::2])
    assert cart == len(words)
    return stats


if __name__ == '__main__':
    cmd = ArgumentParser()
    cmd.add_argument('--n',type=int,default=6)
    cmd.add_argument('--seed',type=int,default=93)
    cmd.add_argument('--kind',choices=['ring','planted','open','nested','twochains'],default='ring')
    a = cmd.parse_args()
    assert 2 <= a.n <= 8
    instance = gen(a.n,a.kind,Random(a.seed))
    print('synthetic',vars(a),instance,flush=True)
    print('OK',dict(verify(a.n,instance)))
