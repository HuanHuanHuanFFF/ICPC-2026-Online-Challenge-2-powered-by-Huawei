"""T422. UNRUN when written; tiny standalone arithmetic checker (Python 3.10+).
No input, files, network, browser, Git, packages, production code or credentials.
Synthetic signed functions on N-cycles only. Does NOT certify the general theorem,
the box-support hypothesis, PI equivalence, priority, or any solver score.
Keep assertions enabled. Loop N=4..6, with integer unnormalised numerators.
"""
from collections import defaultdict
from itertools import combinations, permutations


def norm(f):
    return sum(x*x for x in f.values())


def dot(f, g):
    return sum(x*g.get(p, 0) for p,x in f.items())


def cycle(w):
    t = [0] * len(w)
    for i,x in enumerate(w):
        t[x] = w[(i+1) % len(w)]
    return tuple(t)


def inv(p):
    t = [0] * len(p)
    for i,x in enumerate(p):
        t[x] = i
    return tuple(t)


def rotate(w, s):
    return w[s:] + w[:s]


def size(p, i):
    a, j = 1, p[i]
    while j != i:
        a += 1
        j = p[j]
    return a


def act(f, pairs):
    # Right multiplication: swap the images of the two given sources.
    pairs = list(pairs)
    g = defaultdict(int)
    for p,x in f.items():
        for i,j in pairs:
            t = list(p)
            t[i],t[j] = t[j],t[i]
            g[tuple(t)] += x
    return {p:x for p,x in g.items() if x}


def one_orientation(f, N):
    # Every reported numerator uses denominator N*||f||^2,
    # including T and the full content fourth moment A4.
    n = range(N)
    den = N*norm(f)
    assert den > 0
    P = Q = L = Z = M = 0
    A4 = 0
    for i in n:
        rays = [(i,j) for j in n if i != j]
        h = act(f, rays)
        h2 = act(h, rays)
        h3 = act(h2, rays)
        P += norm(h)
        Q += norm(h2)
        L += sum(x*x for p,x in h2.items() if size(p, i) != N)
        for p,x in h.items():
            t = N-size(p, i)
            assert 1 <= t < N
            M += t*x*x
            Z += t*x*h3.get(p, 0)
        jucys = [(i,j) for j in range(i)]
        A4 += N*norm(act(act(f, jucys), jucys))
    T = N*norm(act(f, combinations(n, 2)))

    words = {w:f.get(cycle(w),0) for w in permutations(n)}
    assert norm(words) == den
    s = sp = H = 0
    words_P = words_M = 0
    U = Up = L2 = Lp = 0
    area = 0
    for w,x in words.items():
        # Prefix and suffix aggregates, including all identity shifts.
        a = [0]
        b = [0]
        y = 0
        for t in range(1,N):
            plus = sum(words[rotate(w[:t],h)+w[t:]] for h in range(t))
            minus = sum(words[w[:-t]+rotate(w[-t:],h)] for h in range(t))
            a.append(a[-1]+plus)
            b.append(b[-1]+minus)
            y += t*plus
        assert a[-1] == b[-1]
        words_P += x*a[-1]
        words_M += x*y
        s += a[-1]**2
        sp += a[-1]*y
        H += sum((a[m]+b[N-1-m]-2*a[-1])**2 for m in n)
        area += sum(d*d for d in a)
        # Use inner products with cyclic projectors, not T421 endpoint counts.
        for u in range(1,N-1):
            for v in range(1,N-u):
                B,C,R = w[:u],w[u:u+v],w[u+v:]
                same = cross = 0
                for p in range(u):
                    for q in range(v):
                        rp,rq = rotate(B,p),rotate(C,q)
                        same += words[rp+rq+R]
                        cross += words[rq+rp+R]
                U += x*same
                Up += (u+v)*x*same
                L2 += x*(same+cross)
                Lp += (u+v)*x*(same+cross)
    assert (P,M,L) == (words_P,words_M,L2)
    assert Q == s+L
    assert A4 == area+N*L-Lp
    assert 6*M == 4*N*P-N*(N-1)*den
    assert 30*A4 == (6*N*Q+2*N*(3*N-5)*P+12*T
                     +N*(N-1)*(2*N-3)*den)
    return den,P,Q,L,Z,T,s,sp,H,U,Up,Lp


def check(f,N):
    rev = {inv(p):x for p,x in f.items()}
    a,b = one_orientation(f,N), one_orientation(rev,N)
    den,P,Q,L,Z,T,s,sp,H,U,Up,Lp = (u+v for u,v in zip(a,b))
    assert 2*Z == 2*sp+Lp
    # T410, equation (star); T416, equation (double star).
    assert 42*N*Q-60*Z == (18*N*L+12*N*U+24*T
        +8*N*(N-2)*P+N*(N-1)*(N-2)*den)
    assert 102*N*Q-60*Z == (30*H+30*N*L+60*Lp+60*Up+96*T
        +N*(28*N-60)*P+N*(N-1)*(N-4)*den)


def main():
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    for N in (4,5,6):
        C = [cycle((0,)+w) for w in permutations(range(1,N))]
        examples = [
            {C[0]:1},
            {p:1 for p in C},
            {p:((13*i*i + 7*i + 3) % 23)-11 for i,p in enumerate(C)},
            {p:(-1)**i*(i+1) for i,p in enumerate(C) if i%5 in (1,2)},
        ]
        for f in examples:
            check(f,N)
        print("N",N,"exact orientation-pair checks",len(examples))


if __name__ == "__main__":
    main()
