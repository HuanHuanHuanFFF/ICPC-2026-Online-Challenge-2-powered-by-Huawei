#!/usr/bin/env python3
"""M T266–267,270–275. UNRUN tiny independent verifier; keep asserts.
No solver or input files. Direct slot, chain, integer fee and archive checks.
A single requested manufactured example per invocation:
python3 -B archive_budget_audit.py --case 13
python3 -B archive_budget_audit.py --case 19
python3 -B archive_budget_audit.py --case chain --k 5
python3 -B archive_budget_audit.py --case pulse --k 4 --bits 3
"""
from argparse import ArgumentParser
from itertools import combinations, product
from math import comb


def fee(word, task):
    z = 1
    ans = 0
    for x in word:
        p, o = task[x]
        assert 1 <= p <= 10000 and 0 <= o <= 50000
        ans += p*z + o
        z += o
    return ans


def archive(root):
    return {frozenset(root[:t]) for t in range(len(root)+1)}


def radius(w, old):
    s = set()
    now = best = 0
    for x in w:
        assert x not in s
        s.add(x)
        now = 0 if frozenset(s) in old else now+1
        best = max(best, now)
    return best


def linear_tasks(names, independent, cells, windows, arcs):
    # Enumerate only one side's linear extensions under the actual slot
    # constraints. Intersecting the direct arcs suffices for the two examples:
    # both cuts are ideals (checked before calling).
    remaining = set(names)
    pred = {x: {u for u, v in arcs if v == x and u in remaining}
            for x in names}
    def gen(w, left):
        if not left:
            yield tuple(w)
            return
        i = cells[len(w)]
        for x in sorted(left):
            if pred[x] & left or not windows[x][0] <= i <= windows[x][1]:
                continue
            yield from gen(w+[x], left-{x})
    assert independent.isdisjoint(remaining)
    return list(gen([], remaining))


def build_pressure(n):
    m = (n-3)//2
    left = tuple('L'+str(i) for i in range(1,m+1))
    right = tuple('R'+str(i) for i in range(1,m+1))
    root = left+('y','x','z')+right
    win = {x:(1,n) for x in root}
    win['x'] = (m+1,m+3)
    task = {}
    if n == 19:
        task.update(z=(1,202), x=(1,200), y=(1,198))
        p = [5,4,7,0,100,-1,100,-2,-3]
        for i in range(m):
            d = p[i+1]-p[i]
            task[left[-1-i]] = (1,202-d)
            task[right[i]] = (1,198+d)
        arcs = list(zip(left,left[1:]))+list(zip(right,right[1:]))
        r,extra = 11,1
        six = [(-2,5),(-1,4),(0,3),(2,-1),(5,-2),(4,-4)]
    else:
        assert n == 13
        task.update(z=(9,92), x=(1,7), y=(9,34))
        task.update(zip(left,[(4,41)]*3+[(1,11),(1,10)]))
        task.update(zip(right,[(1,4),(1,3)]+[(4,15)]*3))
        win['L4'] = (1,5)
        win['R2'] = (9,13)
        arcs = [('L1','L2'),('L2','L3'),('L3','L4'),('L3','L5'),
                ('R1','R3'),('R2','R3'),('R3','R4'),('R4','R5')]
        r,extra = 7,573
        six = [(1,5),(2,4),(3,3),(4,-1),(6,-2),(5,-4)]
    return root,task,win,arcs,r,fee(root,task)+extra,six


def pressure(n):
    root,task,win,arcs,r,B,six = build_pressure(n)
    t = (n-3)//2+1
    old = archive(root)
    I = frozenset(root[:t-1]+('z',))
    J = I|{'x'}

    def feasible(w):
        assert len(set(w)) == len(w) == n and set(w) == set(task)
        pos = {x:k for k,x in enumerate(w,1)}
        assert all(pos[x]<pos[y] for x,y in arcs)
        assert all(win[x][0]<=pos[x]<=win[x][1] for x in w)
        return fee(w,task)<=B and radius(w,old)<=r

    assert feasible(root)
    pairs = []
    for cut in (I,J):
        assert not any(x not in cut and y in cut for x,y in arcs)
        rem = set(root)-cut
        hist = linear_tasks(cut,rem,range(1,len(cut)+1),win,arcs)
        tail = linear_tasks(rem,cut,range(len(cut)+1,n+1),win,arcs)
        pairs.append({(h,q):feasible(h+q) for h,q in product(hist,tail)})
    A, D = pairs
    # Shared labels. Name L4,L5 (or R1,R2) swap independently of the
    # proposed corner-price derivation.
    H = {h for h,q in A}
    T = {q for h,q in D}
    assert all((h+('x',),q) in D and A[h,('x',)+q] == D[h+('x',),q]
               for h,q in product(H,T))

    def cost_left(h):
        alt = h[-1]=='z' and n==13 and h[3]=='L5'
        if n==13:
            return 4 if alt else [5,7,0,-1,-2,-3][t-h.index('z')-1]
        return [5,4,7,0,100,-1,100,-2,-3][t-h.index('z')-1]
    def cost_right(q):
        alt = q[0]=='y' and n==13 and q[1]=='R2'
        if n==13:
            return 4 if alt else [5,7,0,-1,-2,-3][q.index('y')]
        return [5,4,7,0,100,-1,100,-2,-3][q.index('y')]

    def point(word,rev):
        shifted = 'x' in word and word[0 if rev else -1]!='x'
        stripped = tuple(x for x in word if x!='x')
        i = (stripped.index('y')+1 if rev else t-stripped.index('z'))
        y = cost_right(stripped) if rev else cost_left(stripped)
        if shifted:
            y -= (29 if n==13 else 2) if i==1 else 3
        return (i if n==13 else i-4,y)

    def mirror(z):
        return ((7 if n==13 else 3)-z[0], 3-z[1])

    def leq(p,q):
        return all(x<=y for x,y in zip(p,q,strict=True))

    for j,G in enumerate(pairs):
        chosen = six if j else [mirror(z) for z in six]
        for (h,q),yes in G.items():
            p,b = point(h,False),mirror(point(q,True))
            assert yes == leq(p,b), (n,h,q,p,b,yes)
            assert yes == any(leq(p,c) and leq(c,b) for c in chosen)
    # Verify the two 6-clique lower bounds from real word incidences, then
    # force the shared middle pair to occupy named states.
    def only_one(words,fn):
        z = [w for w in words if fn(w)]
        assert len(z)==1, z
        return z[0]
    left = {c:only_one(H,lambda w:cost_left(w)==c)
            for c in (5,4,7,0,-1,-2,-3)}
    right = {c:only_one(T,lambda w:cost_right(w)==c)
             for c in (5,4,7,0,-1,-2,-3)}
    def shift_right(q):
        return q[:1]+('x',)+q[1:]
    def shift_left(h):
        return h[:-1]+('x',)+h[-1:]
    side_i = [(5,-3,0),(4,-1,0),(0,0,0),(-1,7,1),(-3,5,0),(7,-1,1)]
    def entry(triple,rev):
        i,j,sh = triple
        if rev:
            return (shift_left(left[j]) if sh else left[j]+('x',), right[i])
        return left[i], (shift_right(right[j]) if sh else ('x',)+right[j])
    def compatible(G,p,q):
        return G[p[0],q[1]] and G[q[0],p[1]]
    for j,G in enumerate(pairs):
        E = [entry(v,j) for v in side_i]
        assert all(G[e] for e in E)
        assert all(not compatible(G,p,q) for p,q in combinations(E,2))
        extra = entry((-2,7,1),j)
        fixed = entry((-1,0,0),j)
        assert G[extra] and G[fixed]
        assert [k for k,p in enumerate(E) if compatible(G,p,extra)] == [3]
        assert [k for k,p in enumerate(E) if compatible(G,p,fixed)
                and (k!=3 or compatible(G,extra,fixed))] == [2]
    donor = left[-1]+('x',)+right[-1]
    assert fee(donor,task)<=B and radius(donor,old)==r+1
    assert not feasible(donor)
    assert len({q for (h,q),ok in D.items() if ok})==7
    print(dict(n=n,r=r,root_fee=fee(root,task),budget=B,
               full_incidence_sizes=[len(g) for g in pairs],
               accepted=[sum(g.values()) for g in pairs],false_join=donor,
               false_join_fee=fee(donor,task),local=(6,6),joint=13))


def insert(s,x,i):
    return s[:i]+(x,)+s[i:]


def serial(k,j):
    pulse = j>0
    B1 = tuple('B'+str(i) for i in range(k-1))
    D = tuple('D'+str(i) for i in range(k-1))
    task = {x:(1,0) for x in B1+D+('x',)}
    size = 2**j
    task['y']=(1,size)
    if pulse:
        def bank(z,m,b):
            out = ()
            for bit in range(m):
                x,y = z+'x'+str(bit), z+'y'+str(bit)
                task[x],task[y] = (1,0),(1,1<<bit)
                out += (y,x) if b>>bit&1 else (x,y)
            return out
        heads = [bank('p',j+1,i) for i in range(2*size)]
        tails = [bank('s',j,i) for i in range(size)]
    else:
        A = tuple('A'+str(i) for i in range(k))
        task.update({x:(1,0) for x in A})
        task['z']=(1,1)
        heads = [insert(A,'z',i) for i in range(k,-1,-1)]
        tails = [()]
    root = heads[0]+B1+('y','x')+D+tails[0]
    B = fee(root,task)+size-1
    old = archive(root)
    expected = set()
    labels = {}
    for c,head in enumerate(heads):
        for a in range(1,k+1):
            h = head+insert(B1,'x',k-a)
            feasible = set()
            for b,tail in product(range(k),range(len(tails))):
                w = h+insert(D,'y',b)+tails[tail]
                ok = fee(w,task)<=B and radius(w,old)<=k
                if pulse:
                    assert ok == (b<=k-a and (b>0 or c+tail<=2*size-1))
                else:
                    assert ok == (c-1<=b<=k-a)
                if ok:
                    feasible.add((b,tail))
            if feasible:
                labels[c,a] = frozenset(feasible)
                expected.add(frozenset(feasible))
    assert len(expected)==(k*size if pulse else comb(k+1,2))
    if pulse:
        witness = [((2*size-1-i,k),(0,i)) for i in range(size)]
        witness += [((2*size-1,k-b),(b,0)) for b in range(1,k)]
    else:
        witness = [((b+1,k-b),(b,0)) for b in range(k)]
    assert all(t in labels[h] for h,t in witness)
    assert all(u not in labels[h] or t not in labels[v]
               for (h,t),(v,u) in combinations(witness,2))
    print(dict(k=k,bits=j,n=len(root),distinct_rows=len(expected),
               fooling_size=len(witness)))


if __name__=='__main__':
    ap = ArgumentParser()
    ap.add_argument('--case',choices=['13','19','chain','pulse'],required=True)
    ap.add_argument('--k',type=int,default=5,choices=range(1,9))
    ap.add_argument('--bits',type=int,default=3,choices=range(1,5))
    args = ap.parse_args()
    if args.case in ('13','19'):
        pressure(int(args.case))
    else:
        serial(args.k,args.bits if args.case=='pulse' else 0)
