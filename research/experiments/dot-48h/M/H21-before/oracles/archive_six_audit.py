#!/usr/bin/env python3
"""M T276. UNRUN, Python 3.10+, no input, keep assertions.
One exact synthetic 13-task witness: python3 -B archive_six_audit.py
Enumerate every structural past and future at I and J, directly from
permutations. Recompute fee/layer indices without the shifted-cost tables.
No solver, compiler, third-party modules, external test or benchmark.
"""
from itertools import combinations, permutations, product

W = 'abcdezxyABCDE'
X = dict(zip(W,[(1,50000),(1,95),(4,420),(1,110),(2,215),
                (1,100),(20,2130),(1,113),(2,211),(1,103),
                (4,432),(1,118),(10000,0)],strict=True))
H = ['ab','bc','cd','ce','AC','BC','CD','DE']
win = dict(x=(4,10),d=(1,6),B=(8,13))
donors = ['abcdeAxyBCDEz','abcedAxyBCDEz','yabcdzxeABCDE','yabcdzxeBACDE']


def fee(w):
    z,ans = 1,0
    for i in w:
        p,o = X[i]
        ans += p*z+o
        z += o
    return ans


def structural(w,start=1):
    k = {x:t for t,x in enumerate(w,start)}
    return (all(u not in k or v not in k or k[u]<k[v] for u,v in H)
            and all(x not in k or l<=k[x]<=r for x,(l,r) in win.items()))


def layers(w):
    return [frozenset(w[:i]) for i in range(14)]


def run(w):
    best = g = 0
    for I in layers(w):
        g = 0 if I in old else g+1
        best = max(best,g)
    return best


base = fee(W)
B = base-40
assert 0<B<10**15
assert all(sorted(w)==sorted(W) and structural(w) and fee(w)<=B for w in donors)
old = set().union(*(set(layers(w)) for w in donors))
assert all(I not in old for I in layers(W)[6:8])
def split(k):
    assert not any(u in W[k:] and v in W[:k] for u,v in H)
    past = [''.join(h) for h in permutations(W[:k]) if structural(h)]
    future = [''.join(q) for q in permutations(W[k:]) if structural(q,k+1)]
    return past,future


def sigma(p):
    return (6-p[0],8-p[1])


def cmp(a,b):
    return a[0]<=b[0] and a[1]<=b[1]


def sideprice(w):
    t,e = divmod(fee(w)-base,5)
    assert not e
    return 8+t


def check(k):
    points = [(5,0),(4,1),(3,3),(2,5),(1,8)]
    if k==6:
        points = list(map(sigma,points))
    past,future = split(k)
    G = {}
    for h,q in product(past,future):
        w = h+q
        V = layers(w)
        assert structural(w) and sorted(w)==sorted(W)
        l = max(i for i in range(k+1) if V[i] in old)
        r = min(i for i in range(k,14) if V[i] in old)
        assert all((I not in old)==(l<i<r) for i,I in enumerate(V))
        P = (6-l,sideprice(h+W[k:]))
        Q = sigma((r-7,sideprice(W[:k]+q)))
        ok = run(w)<=6 and fee(w)<=B
        assert run(w)==P[0]+sigma(Q)[0]
        assert fee(w)==base+5*(P[1]+sigma(Q)[1]-16)
        assert ok == cmp(P,Q)
        assert ok == any(cmp(P,z) and cmp(z,Q) for z in points)
        G[h,q] = ok
    # Construct a real-word fooling set at the two cuts. Left histories,
    # in order, stand for r', r0, a, l, l', l'', and the extra row (4,1).
    L = ['azbcde','abzcde','abczde','abcdze','abcedz','abcdez','abzxcde']
    dual = str.maketrans(W,W[::-1])
    def turn(h):
        return h[::-1].translate(dual)
    def edge(i,j):
        h = L[i]
        q = turn(L[j])
        if 'x' not in q:
            q = 'x'+q
        if k==6:
            return (h,q)
        return (turn(q),turn(h))
    clique = [edge(0,5),edge(1,3),edge(2,2),edge(3,6),edge(5,0)]
    extra = edge(4,6)
    forced = edge(3,2)
    def mix(p,q):
        return G[p[0],q[1]] and G[q[0],p[1]]
    assert all(G[e] for e in clique+[extra,forced])
    assert all(not mix(i,j) for i,j in combinations(clique,2))
    assert [i for i,e in enumerate(clique) if mix(e,extra)]==[3]
    assert [i for i,e in enumerate(clique) if mix(e,forced)
            and (i!=3 or mix(extra,forced))]==[2]
    double = L[3]+'x'+turn(L[3])
    assert structural(double) and run(double)==4 and fee(double)==B+10
    colclasses = {frozenset(h for h in past if G[h,q]) for q in future}
    if k==7:
        assert len(colclasses-{frozenset()})==6
    print(dict(k=k,rows=len(past),cols=len(future),accepted=sum(G.values()),
               local=5,joined_wrong=double,excess=fee(double)-B))
    return G


if __name__=='__main__':
    I,J = check(6),check(7)
    for (h,q),ok in I.items():
        if q.startswith('x'):
            assert J[h+'x',q[1:]]==ok
    print(dict(budget=B,archive_costs=list(map(fee,donors)),joint=11))
