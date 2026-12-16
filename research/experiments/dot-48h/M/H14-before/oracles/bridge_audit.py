"""Standalone offline checker for T113--T125. M has not executed this file.
Synthetic arrays only, no external data or writes. Python >=3.10; do not use -O.
Entry points and evidence limits are described in H14_INDEX.md.
"""
from argparse import ArgumentParser
from fractions import Fraction
from itertools import combinations
from math import ceil, floor, inf


class Bridge:
    """Chains U=AC and V=BD; only extra arc U[a-1] -> V[b].
    All windows full. Jobs are (p,O) with L0=q=1. IDs are distinct.
    """
    def __init__(self, A, B, C, D):
        self.U = A + C
        self.V = B + D
        self.a, self.b = len(A), len(B)
        self.n = len(self.U) + len(self.V)
        assert 1 <= self.a < len(self.U) and 1 <= self.b < len(self.V)
        assert self.n <= 500
        assert all(1 <= p <= 10000 and 0 <= o <= 50000 for p, o in self.U+self.V)

    def eval(self, w):
        """Rebuild length and charge job by job, not via flip formulas."""
        assert len(w) == self.n
        i = j = cost = 0
        length, ids = 1, []
        for c in w:
            if c == 'U':
                ids.append(i)
                p, o = self.U[i]
                i += 1
            else:
                assert c == 'V'
                ids.append(len(self.U)+j)
                p, o = self.V[j]
                j += 1
                assert j <= self.b or i >= self.a
            cost += p * length + o
            length += o
        assert (i, j) == (len(self.U), len(self.V))
        assert len(set(ids)) == self.n
        return cost, frozenset(zip(ids, ids[1:]))

    def top(self, keep=3):
        """Smallest distinct costs and exact multiplicities via chain prefix DP."""
        su, sv = [0], [0]
        for p, o in self.U:
            su.append(su[-1]+o)
        for p, o in self.V:
            sv.append(sv[-1]+o)
        prev = None
        for i in range(len(self.U)+1):
            row = [[] for _ in sv]
            for j in range(len(self.V)+1):
                if i == j == 0:
                    row[0] = [(0, 1)]
                    continue
                if j > self.b and i < self.a:
                    continue
                vals = {}
                for take_u in (True, False):
                    if (i if take_u else j) == 0:
                        continue
                    if take_u:
                        src, (p, o) = prev[j], self.U[i-1]
                    else:
                        src, (p, o) = row[j-1], self.V[j-1]
                    add = p * (1+su[i]+sv[j]-o) + o
                    for cost, ways in src:
                        vals[cost+add] = vals.get(cost+add, 0) + ways
                row[j] = sorted(vals.items())[:keep]
            prev = row
        return prev[-1]

    def allsmall(self):
        assert self.n <= 10
        for loc in combinations(range(self.n), len(self.U)):
            w = ['V']*self.n
            for k in loc:
                w[k] = 'U'
            w = ''.join(w)
            if w[:self.a+self.b].count('U') < self.a:
                continue
            yield w

    def barriers(self, root, goal):
        """Exhaustive minimax on all original words, capped at n<=10."""
        words = list(self.allsmall())
        x, y = words.index(root), words.index(goal)
        c, ed = zip(*(self.eval(w) for w in words))
        d = [[len(E-F) for F in ed] for E in ed]
        order = sorted(range(len(words)), key=c.__getitem__)
        ans = []
        for k in range(self.n):
            p = list(range(len(words)))
            def find(i):
                while p[i] != i:
                    p[i] = p[p[i]]
                    i = p[i]
                return i
            for h, i in enumerate(order):
                for j in order[:h]:
                    if d[i][j] <= k:
                        p[find(i)] = find(j)
                if find(x) == find(y):
                    ans.append(c[i]-c[x])
                    break
            else:
                ans.append(inf)
        return ans


def pair_check(graph, root, goal, expected_dist):
    x, ex = graph.eval(root)
    y, ey = graph.eval(goal)
    assert x <= 10**15 and y < x and len(ex-ey) == expected_dist
    top = graph.top()
    assert top[:2] == [(y, 1), (x, 1)], (x, y, top)
    return top


def balanced(weighted):
    m = 125
    if weighted:
        A = [(1, 851+2*i) for i in range(1, m+1)]
        B = [(1, 850+2*i) for i in range(1, m+1)]
        C = [(1, 300+2*i) for i in range(1, m+1)]
        D = [(1, 299+2*i) for i in range(1, m+1)]
        B[0], C[-1], A[-1], D[0] = (50,42600), (50,27500), (1,32101), (81,3301)
    else:  # T113, strict variant epsilon=1
        L, G, H = 24000, 460, 23479
        A = [(1, L+G+2*i+1) for i in range(1, m+1)]
        B = [(1, L+G+2*i) for i in range(1, m+1)]
        C = [(1, L+2*i) for i in range(1, m+1)]
        D = [(1, L+2*i-1) for i in range(1, m+1)]
        A[-1], D[0] = (1, A[-1][1]+H-1), (1, D[0][1]-H)
    top = pair_check(Bridge(A, B, C, D), 'VU'*(2*m), 'U'*(2*m)+'V'*(2*m), 499)
    if weighted:
        assert top[1][0] == 178056545
    assert top[1][0]-top[0][0] == (400352 if weighted else 125)
    return top


def trigger(a=249):
    A = [(1, 83+2*i) for i in range(1, a+1)]
    B = [(1, 82+2*i) for i in range(1, a+1)]
    B[0] = (595,49980)
    C = [(6250,50000)]
    if a == 249:
        D = [(9973,2)]
    else:
        assert 1 <= a <= 4
        other = sum((74+2*i)*6250-(a+1-i)**2 for i in range(2, a+1))
        D = [((other+12500)//50000+1,2)]
    return Bridge(A, B, C, D)


def xs(a, s):
    return 'VU'*s+'U'*(a-s+1)+'V'*(a-s+1)


def squares(n):
    return n*(n+1)*(2*n+1)//6


def trigger_path2(g):
    """Construct a real 2-cut path and reevaluate every step from scratch."""
    a = g.a
    root, goal = 'VU'*(a+1), xs(a, 0)
    base, ed = g.eval(root)
    peak = 0
    for j in range(1, a+1):
        w = 'U'*j+'V'*j+'VU'*(a-j+1)
        cost, new = g.eval(w)
        assert len(ed-new) <= 2
        peak, ed = max(peak, cost-base), new
        if j < a:
            w = 'V'*(j+1)+'U'*(j+1)+'VU'*(a-j)
            cost, new = g.eval(w)
            assert len(ed-new) <= 2
            peak, ed = max(peak, cost-base), new
    cost, new = g.eval(goal)
    assert len(ed-new) <= 2 and cost < base
    assert peak == 595*a*a+squares(a-1)
    return peak


def trigger_segment(g):
    """Re-solve T116 by weighted segment DP, without T117's marginal formula.
    At large n this checks the reduced optimization, not the reduction proof.
    """
    a = g.a
    root = 'VU'*(a+1)
    base = g.eval(root)[0]
    G = [g.eval(xs(a, s))[0]-base for s in range(a)]
    assert G[0] < 0 and all(x > 0 for x in G[1:])
    W, X, Y = [0], [0], [0]
    for i in range(a):
        p = g.V[i][0]
        W.append(W[-1]+p)
        X.append(X[-1]+p*i)
        Y.append(Y[-1]+p*i*i)
    def loss(l, r, c):
        return (Y[r]-Y[l])-2*c*(X[r]-X[l])+c*c*(W[r]-W[l])
    seg = [[0]*(a+1) for _ in range(a)]
    for l in range(a):
        for r in range(l+1, a+1):
            c = (X[r]-X[l])//(W[r]-W[l])
            seg[l][r] = min(loss(l, r, c), loss(l, r, min(a-1, c+1)))
    prev = [loss(l, a, a) for l in range(a+1)]
    H = [inf]*(2*a+2)
    for q in range(a):
        k = 2+2*q
        H[k] = min(max(prev[s], G[s]) for s in range(a))
        H[k+1] = min(Y[r]+prev[r] for r in range(1, a+1))
        cur = prev[:]
        for l in range(a):
            cur[l] = min(cur[l], min(seg[l][r]+prev[r] for r in range(l+1, a+1)))
        prev = cur
    # At k>=3 even a 2-cut crossing can use 3-cut approaches on each side.
    # The actual k=2 barrier itself needs a different argument.
    for k in range(3, len(H)):
        H[k] = min(H[k], H[k-1])
    H[2] = trigger_path2(g)
    return H


def water(t, c):
    q, r = divmod(t, c)
    return c*squares(q)+r*(q+1)**2


def trigger_closed():
    H = [inf, inf, 42005719]
    for k in range(3, 500):
        m = (k-2)//2
        if k % 2:
            H.append(water(248-m, 2*m+2))
        elif k == 4:
            H.append(561495)
        else:
            H.append(min(water(249-m, 2*m), max(2624, water(248-m, 2*m+1))))
    return H


def divisor(m):
    z = 183783600
    g = [x for x in range(8008,120121) if z % x == 0]
    assert len(g) == 296 and max(y-x for x,y in zip(g,g[1:])) <= 10000
    B, C = [], []
    for i in range(1, m+1):
        p, v = g[i]-g[i-1], z//g[i-1]-z//g[i]
        B.append((p, 3*p+v))
        C.append((p, 3*p-v))
    B.reverse()
    B[0] = (B[0][0], B[0][1]-1)
    graph = Bridge([(8008,46974)], B, C, [(8008,1074)])
    top = graph.top()
    examples = [graph.eval('V'*(m-j)+'U'*(j+1)+'V'*(j+1)+'U'*(m-j)) for j in range(m)]
    assert top[0] == (examples[0][0], m) and top[0][0] <= 10**15
    for i, (x, ex) in enumerate(examples):
        assert x == top[0][0]
        for y, ey in examples[:i]:
            assert len(ex-ey) == 5
    return top


def arms(a, b, c, d):
    assert min(a,b,c,d) >= 1 and a+b+c+d <= 500
    r, s = min(a,b), min(c,d)
    N = 6000
    u, v = (s+3)//4, (r+3)//4
    h = u+v
    def correction(k, z, other):
        J = Fraction((k+1)*(2*k+1), 6)
        a0 = floor(Fraction(h*other+1, 2)-z*J/N)
        b0 = ceil(J+N*(a0-Fraction(h*other,2))/z)
        return a0, b0
    al, x = correction(r, u, s)
    be, y = correction(s, v, r)
    x += 1
    def job(p, off):
        return p, 4*p+off
    A, B, C, D = [], [], [], []
    for i in range(r,0,-1):
        f = N+2*i-r-1
        B.append(job(f, u))
        A.append(job(f-1+x, u+al) if i == 1 else job(f-1, u))
    for j in range(1,s+1):
        f = N+2*j-s-1
        C.append(job(f, -v))
        D.append(job(f-1+y, -v-be) if j == 1 else job(f-1, -v))
    g = Bridge([(4000,1)]*(a-r)+A, [(4000,1)]*(b-r)+B,
               C+[(4000,48000)]*(c-s), D+[(4000,48000)]*(d-s))
    head, tail = 'U'*(a-r)+'V'*(b-r), 'U'*(c-s)+'V'*(d-s)
    k = 2*(r+s)-1+(a != b)+(c != d)
    top = pair_check(g, head+'VU'*(r+s)+tail, head+'U'*(r+s)+'V'*(r+s)+tail, k)
    return k, top


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('check', choices=['one', 'walls', 'tiny', 'arms'])
    parser.add_argument('lengths', nargs='*', type=int)
    args = parser.parse_args()
    if not __debug__:
        raise SystemExit("checks require Python without -O")
    if args.check == 'arms':
        if len(args.lengths) != 4 or min(args.lengths) < 1 or sum(args.lengths) > 500:
            parser.error("arms requires four positive lengths with total <=500")
        print('T125', args.lengths, arms(*args.lengths))
        return
    if args.lengths:
        parser.error("extra lengths are valid only for arms")
    if args.check == 'one':
        print('T113', balanced(False))
        print('T114', balanced(True))
        top = pair_check(trigger(), 'VU'*250, xs(249,0), 499)
        assert top[:2] == [(3305965840,1), (3551697621,1)]
        assert top[2][0] == 3551697622
        print('T115', top)
        print('T122', divisor(249))
    elif args.check == 'walls':
        H = trigger_segment(trigger())
        assert H == trigger_closed()
        print('T116 reduced DP agrees with T117, T118 witness only', H[:8], H[-4:])
    else:
        for a in range(1,5):
            g = trigger(a)
            exact = g.barriers('VU'*(a+1), xs(a,0))
            assert exact == trigger_segment(g)
            print('T116 small original minimax', a, exact)
            print('T122 small', a, divisor(a))
        for lengths in [(1,1,1,1),(2,1,3,2),(3,2,2,3),(1,1,4,4),(4,4,1,1)]:
            print('T125 small', lengths, arms(*lengths))


if __name__ == '__main__':
    main()

