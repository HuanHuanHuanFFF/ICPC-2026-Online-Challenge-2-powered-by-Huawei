"""Independent check for the frozen 167-pair family and exact signed bounds."""
from collections import Counter, defaultdict
from decimal import Decimal
from fractions import Fraction as F
from gzip import compress, decompress
from hashlib import sha256
from itertools import combinations, permutations
from math import comb, factorial
from pathlib import Path
import sys


HERE = Path(__file__).resolve().parent
UPSTREAM = HERE.parents[1] / "panel-identification" / "extension"
N = 167
PRICES = (30000, 40000, 39600, 39900, 39984, 49500, 49800, 49920, 49980)


def exp_interval(x):
    # 33/32 terms, alternating, exactly in Q.
    assert 0 <= x <= 1
    term = total = F(1)
    for i in range(1, 33):
        term *= -x/i
        total += term
    return total-term*x/33, total


def display(v, places=18, up=False):
    scale = 10**places
    x = -((-v*scale)//1) if up else (v*scale)//1
    return f"{x//scale}.{x%scale:0{places}}"


def mass(k):
    return F(comb(k-1, (k-1)//2), 2**(k-1)) if k else F(2)


def independent_caps():
    P, D = 10000, 50000
    inv_e = exp_interval(F(1))[1]
    K = F(sum((10**13+2*j)//(2*j+1) for j in range(1, P+1)), 10**13)
    L = {}
    print("harmonic upper", K)
    for r in range(164,168):
        old = (F(1000*r*r, 4587)-r)/2
        a = ((r+F(P,D))**2/K-r-F(P*(P+2),D**2))/2-F(1,D)
        b = (r*r/(K-F(1,30))-r)/2
        L[r] = min(a, b)
        assert old < a < b
        print(f"r={r} old={display(old,9)} small_delta={display(a,9)} big_delta={display(b,9)}")
    oldL = lambda s: (F(1000*s*s,4587)-s)/2
    def oldbound(L):
        hinge = max(F(comb(165,j), 2**165)/(L(167)+j) for j in range(166))
        return 100*(inv_e*(mass(167)+hinge/2)+mass(165)/(4*L(167)*L(166)))
    original = oldbound(oldL)
    assert display(original,16,True) == "2.2751444489818404"
    print("old upper", display(original, up=True))
    print("initial-fee improvement alone", display(oldbound(L.get), up=True))
    caps = []
    for s in (166, 167):
        for sign in (0, 1):
            step, j0 = max((F(comb(s-1, j), 2**(s-1)), j) for j in range(sign, s, 2))
            bend, j1 = max((F(comb(s-2,j), 2**(s-2))/(L[s]+j+1), j)
                           for j in range(sign, s-1, 2))
            atom, j2 = max((F(comb(s-3,j), 2**(s-3)), j) for j in range(sign, s-2, 2))
            rest = (inv_e*atom+1/(2*L[s-2]))/(4*L[s]*L[s-1])
            limit = 100*(inv_e*(step+bend/2)+rest)/2**(167-s)
            print(f"s={s} parity={sign} levels={j0},{j1},{j2} upper={display(limit,up=True)}")
            caps.append((limit,s,sign))
    small = max(100*mass(k)/2**(167-k) for k in range(166))
    assert small < F(1556,1000)
    best, s, sign = max(caps)
    assert s == 167 and sign == 1 and small < best
    print("all faces upper", display(best,up=True))
    smooth = F(200, 2**165*factorial(166))
    print("legal-only Chebyshev cap", f"{Decimal(smooth.numerator)/Decimal(smooth.denominator):.14e}")
    return original, best


def prices(delta):
    divisors = [p for p in range(1, 10001) if delta % p == 0 and delta//p <= 50000]
    parts = []
    for j, p in enumerate(divisors):
        lower = 0 if j == 0 else divisors[j-1]
        w = F(p, lower+p+2)
        if j+1 < len(divisors):
            w -= F(p, p+divisors[j+1]+2)
        parts.append(w)
    amounts, total, cumulative = [], sum(parts), F(0)
    for p, w in zip(divisors, parts):
        cumulative += w
        amounts.extend([p]*(round(N*cumulative/total)-len(amounts)))
    assert len(amounts) == N
    return amounts[::-1]


def make_input(delta):
    jobs, windows = [], []
    for j, p in enumerate(prices(delta)):
        i = len(jobs)+1
        if j:
            jobs.append((0,1))
            windows.append((i,i))
            i += 1
        jobs += [(0,p), (delta//p,1)]
        windows += [(i,i+1)]*2
    assert len(jobs) == 500
    base, prefix = 0, 1
    for o,p in jobs:
        base += prefix*p+o
        prefix += o
    B = base + 84*delta-1
    raw = [f"500 1 {B}"] + [f"0 {o} {p} 1" for o,p in jobs]
    for v in ("100", "0"):
        for i in range(500):
            row = [v]*500
            row[i] = "0"
            raw.append(" ".join(row))
    raw.append("0")
    raw.extend(f"{i} {j}" for i,j in windows)
    return ("\n".join(raw)+"\n").encode("ascii"), base, B


def parse_and_readback(raw, delta, base, B):
    # No import from the generator or other checkers. Use suffix-price fees.
    lines = raw.decode("ascii").splitlines()
    n,L,b = map(int,lines[0].split())
    assert (n,L,b) == (500,1,B) and 1 <= b <= 10**15
    jobs = [tuple(map(int,line.split())) for line in lines[1:n+1]]
    assert all(q == 0 and 0 <= o <= 50000 and 1 <= p <= 10000 and u == 1
               for q,o,p,u in jobs)
    for layer in (1,2):
        for j in range(n):
            row = list(map(int,lines[n*layer+j+1].split()))
            assert len(row)==n and all(t == (100 if layer == 1 and j != k else 0) for k,t in enumerate(row))
    assert lines[3*n+1] == "0"
    windows = [tuple(map(int,row.split())) for row in lines[3*n+2:]]
    assert len(windows)==n and all(1 <= l <= r <= n for l,r in windows)
    for j in range(N):
        a = 3*j
        assert windows[a]==windows[a+1]==(a+1,a+2)
        if j+1 < N:
            assert windows[a+2]==(a+3,a+3)
        assert jobs[a+1][1]*jobs[a][2]-jobs[a][1]*jobs[a+1][2] == delta
    for j in range(N+1):
        word = list(range(n))
        for i in range(j):
            k = 3*i
            word[k],word[k+1] = word[k+1],word[k]
        assert sorted(word) == list(range(n))
        assert all(windows[x][0] <= k <= windows[x][1] for k,x in enumerate(word,1))
        cost, suffix = 0, 0
        for x in reversed(word):
            _,o,p,u = jobs[x]
            cost += p*L + o*(u+suffix)
            suffix += p
        assert cost == base+delta*j and (cost <= b) == (j <= 83)


def lower_examples(original, cap):
    best = {}
    for delta in PRICES:
        raw,c,B = make_input(delta)
        parse_and_readback(raw,delta,c,B)
        if delta==30000:
            assert raw == decompress((UPSTREAM/"charge-gate.in.gz").read_bytes())
        if delta==49920:
            name = HERE / "charge-49920.in.gz"
            if "--record" in sys.argv:
                with name.open("xb") as f:
                    f.write(compress(raw,mtime=0))
            assert raw == decompress(name.read_bytes())
        left = right = F(0)
        for i in range(84):
            lo,hi = exp_interval(F(c+delta*i,B))
            lam = F(100*(-1)**(i+1)*comb(N,i),2**166)
            left += min(lam*lo,lam*hi)
            right += max(lam*lo,lam*hi)
        assert 0 < left <= right < cap
        best[delta] = left, right
        print(f"delta={delta} base={c} B={B} low={display(left)} high={display(right,up=True)} raw={sha256(raw).hexdigest()}")
    assert best[49920][0] > max(v[1] for d,v in best.items() if d!=49920)
    reduction = 1-(cap-best[49920][0])/(original-best[30000][1])
    assert reduction > F(2,3)
    print("gap reduction lower",display(reduction,12))


def signature_pair(n):
    vals = []
    for p in permutations(range(n)):
        rank = [p.index(i) for i in range(n)]
        cost = [(rank[i],1+sum(1<<j for j in p[:rank[i]])) for i in range(n)]
        # Each singleton edge-slot pair gives both labels, hence all named
        # edge frequencies too. Output price and input price are one.
        vals.append(cost + list(p) + list(zip(p,p[1:])) +
                    [rank[i] < rank[j] for i,j in combinations(range(n),2)])
    groups = defaultdict(list)
    words = list(permutations(range(n)))
    for i,j in combinations(range(len(words)),2):
        events = tuple(tuple(sorted(pair)) for pair in zip(vals[i],vals[j]))
        groups[events].append((words[i],words[j]))
    bad = [group for group in groups.values() if len(group)>1]
    assert len(bad) == (0 if n==4 else 30)
    for group in bad:
        assert len(group) == 2
        p = group[0][0]
        expected = {p[:2][::i]+p[2:3]+p[3:][::j] for i in (1,-1) for j in (1,-1)}
        assert set(group[0]+group[1])==expected
    print(f"n={n} first-order matching 2+2 collisions={len(bad)}")


def last_unseen(n):
    m = n//2
    seen = {0}
    # 0-based versions of all omitted pairs (odd before even in 1-based ranks).
    for i,j in combinations(range(n),2):
        if not i%2 and j%2:
            kept = [a for a in range(n) if a not in (i,j)]
            assert all(v == u+1 for u,v in zip(kept[::2],kept[1::2]))
            if i in seen or j in seen:
                seen.update((i,j))
    assert seen==set(range(n))
    buckets = [Counter() for _ in range(m)]
    for p in permutations(range(n)):
        value = (-1)**sum(i > j for i,j in combinations(p,2))
        rank = tuple(p.index(i) for i in range(n))
        # Bill inputs encode the full prefix set by distinct powers of two.
        prefixes = tuple(1+sum(1<<j for j in p[:rank[i]]) for i in range(m-1))
        for k in range(m):
            event = rank[:n-2-k],prefixes[:k]
            buckets[k][event] += value
    assert all(not any(b.values()) for b in buckets)
    print(f"n={n} parity atom counts by bill number", [len(c) for c in buckets])


if __name__ == "__main__":
    assert __debug__
    original, cap = independent_caps()
    lower_examples(original, cap)
    for n in (4,5):
        signature_pair(n)
    for n in (2,4,6,8):
        last_unseen(n)
