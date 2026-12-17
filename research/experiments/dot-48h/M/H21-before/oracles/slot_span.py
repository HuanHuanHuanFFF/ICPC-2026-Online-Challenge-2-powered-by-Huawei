"""UNRUN. Python 3.10+ standard library, synthetic graph only, keep asserts.

python3 -B slot_span.py tiny       # naturally labelled closed DAGs, n=1..5
python3 -B slot_span.py one n mask # bit order (0,1),(0,2),...; 1<=n<=7
python3 -B slot_span.py faces      # selected nontrivial four-face graphs

Independent rational row-space check of T164,165,166,168; also checks the
signed transfer certificate before the final path decomposition. NO budget,
windows, time or score claims. Dense elimination can be slow above n=5.
"""
from itertools import combinations
from collections import Counter
from functools import reduce
from math import gcd
import sys

def norm(row):
    g = reduce(gcd, row.values(), 0)
    if not g:
        return {}
    if row[min(row)] < 0:
        g = -g
    return {j: v // g for j, v in row.items() if v}

def add(row, basis):
    row = norm({i:a for i,a in row.items() if a})
    while row:
        i = min(row)
        if i not in basis:
            basis[i] = row
            return
        x, y = row[i], basis[i][i]
        row = {j:y*v for j,v in row.items()}
        for j,b in basis[i].items():
            row[j] = row.get(j,0) - x*b
            if not row[j]:
                del row[j]
        row = norm(row)

def projected(n, orderings, pairs, indexed):
    # Prefix columns are a constant and either slot or physical-seam features.
    # Elimination in these columns FIRST. Rows left with only pair columns span
    # the exact obstruction space for every two-body price, not a few samples.
    width = 1 + (n**3 if indexed else n*n)
    basis = {}
    for perm in orderings:
        row = {0:1}
        pos = [0]*n
        for t,x in enumerate(perm):
            pos[x] = t
            if not indexed:
                row[1+t*n+x] = 1
            elif t:
                row[1+((t-1)*n+perm[t-1])*n+x] = 1
        for e,(x,y) in enumerate(pairs):
            if pos[x] < pos[y]:
                row[width+e] = 1
        add(row, basis)
    return [{j-width:a for j,a in row.items()} for p,row in basis.items()
            if p >= width]

def same(rows, predicted):
    bases = []
    for coords in (rows,predicted):
        basis = {}
        for row in coords:
            add(row,basis)
        bases.append(basis)
    assert len(bases[0]) == len(bases[1]), (len(bases[0]),len(bases[1]))
    rank = len(bases[0])
    for row in predicted:
        add(row,bases[0])
    assert len(bases[0]) == rank, (rows,predicted)
    return rank

def sign(p):
    return (-1)**sum(a>b for a,b in combinations(p,2))

def pred(n, mask):
    before = [set() for _ in range(n)]
    for i,(x,y) in enumerate(combinations(range(n),2)):
        if mask >> i & 1:
            before[y].add(x)
    for x in range(n):
        for y in tuple(before[x]):
            before[x].update(before[y])
    return tuple(map(frozenset,before))

def words(P, trail=(), used=frozenset()):
    if len(trail)==len(P):
        yield trail
    for x,p in enumerate(P):
        if x not in used and p<=used:
            yield from words(P,trail+(x,),used|{x})

def scan(n, N):
    # Only the witnesses chosen by the two passes, not all triples.
    visited = set()
    for x,y in combinations(range(n),2):
        if y not in N[x]:
            continue
        a = sorted(N[x]&N[y])
        for order in (a,a[::-1]):
            stack = []
            for z in order:
                while stack and stack[-1] not in N[z]:
                    stack.pop()
                if stack:
                    visited.add(tuple(sorted((x,y,z,stack[-1]))))
                stack.append(z)
    return visited

def check(P):
    n = len(P)
    V = set(range(n))
    E = list(combinations(range(n),2))
    eid = {e:i for i,e in enumerate(E)}
    N = [{y for y in V-{x} if x not in P[y] and y not in P[x]} for x in V]
    extension = list(words(P))
    ok = set()
    for perm in extension:
        for k in range(1,n):
            ok.add((frozenset(perm[:k]),perm[k-1],perm[k]))
    def clique(k):
        return (c for c in combinations(range(n),k)
                if all(x in N[y] for x,y in combinations(c,2)))
    def triangle(c, factor=1):
        out = {}
        for x,y in zip(c,c[1:]+c[:1]):
            out[eid[min(x,y),max(x,y)]] = factor*(1 if x<y else -1)
        return out
    def cert(K, sigma, row):
        # Construct signed transitions, not potentials. Independent checks:
        # physical z cancels, all states balance, row coefficients exactly
        # equal the true label differences for every input c.
        outside = frozenset().union(*(P[x] for x in K))
        F = Counter()
        pairs = 0
        for x,y in combinations(K,2):
            z,u = sorted(set(K)-{x,y})
            eps = sign((x,y,z,u))
            def emit(s, base, tail, nxt):
                nonlocal pairs
                if s:
                    pairs += 1
                    F[base|{x},tail,nxt] += s
                    F[base|{y},tail,nxt] -= s
            a,b = eps*sigma.get(u,0), -eps*sigma.get(z,0)
            if a==b:
                emit(a,outside|{z},z,u)
                emit(a,outside|{u},u,z)
                continue
            for factor,i,j in ((a,u,z),(b,z,u)):
                if not factor:
                    continue
                J0 = outside-(P[x]|P[y])
                if J0:
                    w = max(J0)
                    emit(-factor,outside,w,i)
                    emit(factor,outside,w,j)
                    emit(factor,outside|{j},j,i)
                else:
                    w = min((N[x]&N[y])-{i,j})
                    emit(factor,outside|{i},i,j)
                    emit(factor,outside|{i,j},j,w)
                    emit(-factor,outside|{i,j},i,w)
        balances, labels, price = Counter(), Counter(), Counter()
        for (I,a,b),s in F.items():
            assert (I,a,b) in ok, (K,sigma,I,a,b)
            balances[I,a] -= s
            balances[I|{b},b] += s
            labels[len(I),a,b] += s
            for x in I:
                if x < b:
                    price[eid[x,b]] -= s
        assert pairs <= 24 and not any(balances.values()) and not any(labels.values())
        assert price == Counter(row), (K,sigma,price,row)
        return pairs

    unary = [triangle(c) for c in clique(3)]
    seam, reduced = [], []
    witness = scan(n,N)
    count4 = 0
    worst = 0
    for K in clique(4):
        count4 += 1
        G = {u:set() for u in K}
        for x,y in combinations(K,2):
            z,u = sorted(set(K)-{x,y})
            if N[x]&N[y] == {z,u}:
                G[u].add(z)
                G[z].add(u)
        left = set(K)
        while left:
            start = min(left)
            stack = [start]
            sigma = {start:1}
            odd = False
            while stack:
                u = stack.pop()
                for v in G[u]:
                    if v not in sigma:
                        sigma[v] = -sigma[u]
                        stack.append(v)
                    elif sigma[v] == sigma[u]:
                        odd = True
            left.difference_update(sigma)
            if odd:
                continue
            row = Counter()
            for u,s in sigma.items():
                c = tuple(sorted(set(K)-{u}))
                row.update(triangle(c, s*sign(c+(u,))))
            seam.append(row)
            worst = max(worst,cert(K,sigma,row))
            if K in witness:
                reduced.append(row)
    su = same(projected(n,extension,E,False),unary)
    sz = same(projected(n,extension,E,True),seam)
    assert same(seam,reduced) == sz
    if sz==0 and n>=4:
        assert count4 <= (n-2)//2
    return (n,len(extension),su,sz,count4,worst)

def run():
    mode = sys.argv[1]
    if mode=='one':
        n,mask = int(sys.argv[2]),int(sys.argv[3],0)
        assert 1<=n<=7 and 0<=mask<1<<(n*(n-1)//2)
        print(check(pred(n,mask)))
    elif mode=='tiny':
        for n in range(1,6):
            seen = set()
            totals = Counter()
            for mask in range(1<<(n*(n-1)//2)):
                P = pred(n,mask)
                if P in seen:
                    continue
                seen.add(P)
                try:
                    result = check(P)
                except Exception:
                    print('failed n,mask',n,mask,flush=True)
                    raise
                totals[result[2:]] += 1
            print(n,len(seen),sorted(totals.items()),flush=True)
    elif mode=='faces':
        # Last four vertices are an antichain. Earlier tasks are incomparable
        # to exactly the listed pair and below the complementary pair.
        for edges in (((0,1),(2,3)), ((0,1),(0,2),(0,3)),
                      ((0,1),(0,2),(1,2)), ((0,2),(0,3),(1,2),(1,3))):
            m = len(edges)
            P = [frozenset() for _ in edges]
            P += [frozenset(i for i,e in enumerate(edges) if x not in e)
                  for x in range(4)]
            print(edges,check(tuple(P)),flush=True)
    else:
        raise SystemExit('use tiny, one n mask, or faces')
if __name__ == '__main__':
    run()
