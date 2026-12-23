"""Independent fixed-endpoint audit. No imports from slots, valleys or their scoring code."""
from collections import Counter, defaultdict
import csv
from decimal import Decimal as D, getcontext
from functools import lru_cache
from hashlib import sha256
from itertools import combinations
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
REFERENCE = HERE.parent
getcontext().prec = 78


def positions(word):
    pos = [None] * (len(word)+1)
    for i, x in enumerate(word):
        assert 1 <= x <= len(word) and pos[x] is None
        pos[x] = i
    return pos


def split(a, b):
    """Merge the task slots joined by assignment or a forbidden mixed precedence."""
    target = positions(b)
    end = [target[x] for x in a]
    changed = [i for i,p in enumerate(end) if p != i]
    eq = list(range(len(a)))

    def root(i):
        while eq[i] != i:
            eq[i] = eq[eq[i]]
            i = eq[i]
        return i

    def same(i, j):
        eq[root(i)] = root(j)

    for i in changed:
        same(i, end[i])
    raw = len({root(i) for i in changed})
    # i<j in a. If also end[i]<end[j], consensus forbids either cross order
    # putting j before i. Assignments already account for equal positions.
    for i,j in combinations(changed, 2):
        if end[i] < end[j] and (end[i] > j or end[j] < i):
            same(i,j)
    labels = {}
    groups = [-1]*len(a)
    for i in changed:
        groups[i] = labels.setdefault(root(i),len(labels))
    # A jointly completed prefix is precisely a prefix closed under end[].
    prefix = 0
    bound = -1
    for i,j in enumerate(end):
        bound = max(bound,j)
        prefix += (bound == i and j != i)
    return groups, raw, prefix


def check_edges(k, pairs):
    # For each specific seam, omit just that edge and count alternative
    # simple paths between its endpoints. This handles parallel occurrences.
    for z, (start, goal) in enumerate(pairs):
        adj = [[] for _ in range(k)]
        for i,(a,b) in enumerate(pairs):
            if z != i:
                adj[a].append(b)
                adj[b].append(a)
        todo = [(start,(start,))]
        paths = 0
        while todo:
            x,visited = todo.pop()
            for y in adj[x]:
                if y == goal:
                    paths += 1
                    assert paths <= 1
                elif y not in visited:
                    todo.append((y,visited+(y,)))


def direct(g, word):
    """Original positions, original edges and forward token propagation."""
    at = positions(word)
    assert len(word) == g.n
    assert all(at[x] < at[y] for x,y in g.edges)
    prev, tokens, cost, gain, risk = 0, g.L, 0, 0, 0
    for t,x in enumerate(word,1):
        l,r = g.windows[x]
        assert l <= t <= r
        cost += tokens*g.p[x] + g.q[x]*g.O[x]
        tokens += g.O[x]
        gain += g.quality[x]
        if prev:
            gain += g.G[prev][x]
            risk += g.R[prev][x]
        prev = x
    return cost,2*gain,2*risk


def mix_variants(matrix, a0,a1,b0,b1, cap, counters, field):
    # Mixed entries a0->b1 and b0->a1 must sum to the two pure entries.
    # Twice the adjusted entries are S+d and S-d, with |d|<=range.
    S = matrix[a0][a1] + matrix[b0][b1]
    x,y = matrix[a0][b1],matrix[b0][a1]
    extent = min(S,2*cap-S)
    diff = x-y
    d = min(abs(diff),extent) * (1 if diff >= 0 else -1)
    counters['clip_'+field] += diff != d
    counters['half_'+field] += (S+d)%2
    counters['changed_'+field] += S != x+y
    counters['mixed_'+field] += abs(S-x-y)
    def bound(t):
        return max(-extent,min(extent,t))
    variants = (d,diff,0,-extent,extent,
                d-(S+d)%2,d+(S+d)%2,bound(2*x-S),bound(S-2*y))
    for j, v in enumerate(variants):
        assert j == 1 or abs(v)<=extent
    return [(S+v-2*x,S-v-2*y) for v in variants]


MODES = ('add','unclipped','symmetric','low','high','floor','ceil','keep_ab','keep_ba')
REFERENCE_FIELDS = ('real','free','add','free_add','chord','free_chord','add_chord','free_add_chord')


def ledger(g,a,b,ids,k):
    arcs = []
    affected = set()
    frozen = set(zip(a,a[1:])) | set(zip(b,b[1:]))
    detail = []
    count = Counter()
    for j in range(1,len(a)):
        u,v = ids[j-1],ids[j]
        if u<0 or v<0 or u==v:
            continue
        arcs.append((u,v))
        for entry in ((a[j-1],b[j]),(b[j-1],a[j])):
            assert entry not in affected and entry not in frozen and entry[0]!=entry[1]
            affected.add(entry)
        both = [mix_variants(mat,a[j-1],a[j],b[j-1],b[j],cap,count,field)
                for mat,cap,field in ((g.G,100000,'gain'),(g.R,1000,'risk'))]
        detail.append((u,v,*both))
    check_edges(k,arcs)
    assert len(affected)==2*len(arcs)
    count['seams'] = len(arcs)
    table = []
    for m in range(1<<k):
        w = tuple(b[i] if t>=0 and m & (1<<t) else a[i] for i,t in enumerate(ids))
        c,h,r = direct(g,w)
        alt = [[h,r] for _ in MODES]
        for u,v,dh,dr in detail:
            if bool(m & (1<<u)) == bool(m & (1<<v)):
                continue
            side = int(bool(m & (1<<u)))
            for i in range(len(alt)):
                alt[i][0] += dh[i][side]
                alt[i][1] += dr[i][side]
        assert min(h for h,r in alt)>0 and h>0
        assert all(0<=r<=2000*(g.n-1) for i,(h,r) in enumerate(alt) if i!=1)
        assert all(2*g.Q<=h<=2*g.Q+200000*(g.n-1) for i,(h,r) in enumerate(alt) if i!=1)
        table.append((c,h,r,*[v for pair in alt for v in pair]))
    assert max(table[0][0],table[-1][0]) <= g.B
    # Full finite-difference transform on these frozen masks. Only degree 0/1
    # terms survive for C and all projected metrics. G/R may have seam pairs.
    width = len(table[0])
    for m in (0,len(table)-1):
        assert all(table[m][i:i+2] == table[m][1:3] for i in range(3,width,2))
    basis = table.copy()
    for bit in range(k):
        step = 1<<bit
        for i in range(len(basis)):
            if i & step:
                basis[i] = tuple(x-y for x,y in zip(basis[i],basis[i-step]))
    arc_ids = {(1<<u)+(1<<v) for u,v in arcs}
    nonzero = 0
    for m,coeff in enumerate(basis):
        if m.bit_count() < 2:
            continue
        assert coeff[0]==0 and not any(coeff[3:])
        if coeff[1:3] != (0,0):
            assert m in arc_ids
            nonzero += 1
    return table, arcs, count, nonzero


@lru_cache(None)
def logarithm(h):
    return D(h).ln()


def levels(table,B,j,chord=False):
    # Keep both penalties as one integer numerator. For a zero-length chord,
    # combine tangent and penalty into one rational before any rounding.
    den = 1_000_000*B
    x,y = table[0][j],table[-1][j]
    lx,ly=logarithm(x),logarithm(y)
    out=[]
    for row in table:
        h = row[j]
        p = 1_000_000*row[0] + B*row[j+1]
        if chord and x==y:
            z = lx + D((h-x)*den-x*p)/(den*x)
        elif chord and h not in (x,y):
            z = ((y-h)*lx+(h-x)*ly)/(y-x)-D(p)/den
        else:
            z = logarithm(h)-D(p)/den
        out.append(z)
    return out


@lru_cache(None)
def flips(k):
    # Matrix of all one-coordinate adjacencies, encoded by source bitsets.
    all_words = (1 << (1<<k))-1
    return tuple((d,all_words//((1<<d)+1)) for d in (1<<i for i in range(k)))


def reachable(k, allowed, monotone, order=None):
    full = 1 << ((1<<k)-1)
    active = 1 & allowed
    if not active or not allowed & full:
        return False
    rules = flips(k)
    if order is None:
        rules = [(step,mask,mask<<step) for step,mask in rules]
    else:
        sign = 1 if order[-1]>=order[0] else -1
        edges=[]
        for step,mask in rules:
            up=back=0
            for source in range(1<<k):
                if source & step:
                    continue
                dest=source+step
                change=sign*(order[dest]-order[source])
                if change>=0: up |= 1<<source
                if change<=0: back |= 1<<dest
            edges.append((step,up,back))
        rules=edges
    while not active & full:
        extended = active
        for step,up,back in rules:
            extended |= (active & up)<<step
            if not monotone: extended |= (active & back)>>step
        extended &= allowed
        if extended == active: return False
        active = extended
    return True


def mask_of(valid):
    return sum(1<<i for i,ok in enumerate(valid) if ok)


def barrier(k, heights, permitted, monotone):
    # Binary-search the recorded levels using fixed finite adjacency matrices.
    ceiling = min(heights[0],heights[-1])
    def ok(t):
        active = mask_of(v>=t for v in heights) & permitted
        return reachable(k,active,monotone)
    if ok(ceiling): return ceiling
    low = sorted(set(v for j,v in enumerate(heights) if v<ceiling and permitted & (1<<j)))
    assert low and ok(low[0])
    i,j=0,len(low)
    while i+1<j:
        mid=(i+j)//2
        if ok(low[mid]): i=mid
        else: j=mid
    return low[i]


def word_sha(w):
    return sha256((' '.join(str(x) for x in w)+'\n').encode('ascii')).hexdigest()
