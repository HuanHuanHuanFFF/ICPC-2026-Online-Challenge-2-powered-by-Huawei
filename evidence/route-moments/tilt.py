"""Direct full-path tilt versus the input-only response and hard-gate bounds."""
from bisect import bisect_right
from itertools import permutations
from math import comb, exp, fsum, sqrt, tanh
from random import Random

L = .002
q = 1-exp(-L)
beta = L*(exp(3*L)-1)+L*L/2+exp(3*L)*q*q/(1-q)
eta = 5*L*tanh(3*L)+4.5*L*L*exp(3*L)
xi = eta*exp(3*L)


def group_terms(out, p, R, S, Q):
    """Risk input R in thousandths. Each row stores weight, D_e, m, m*1000*r_e,
    2*m*1000*gamma_e. No per-edge traversal of the other blocks."""
    n = len(p)
    D = [[o*b-a*c for a, b in zip(out, p)] for o, c in zip(out, p)]
    T = sum(map(sum, R))
    J = sum(x*y for a, b in zip(D, R) for x, y in zip(a, b))
    RT = list(zip(*R))

    def mv(A, x):
        return [sum(a*b for a, b in zip(row, x)) for row in A]
    rv, cv = list(map(sum, R)), list(map(sum, RT))
    rp, ro, cp, co = mv(R, p), mv(R, out), mv(RT, p), mv(RT, out)
    groups = {None: (n*Q, 0, n, T, J)}
    for i, j in permutations(range(n), 2):
        v = T - rv[i] - cv[j] + R[i][j] - R[j][i]
        u = (J + D[i][j]*(R[i][j]+R[j][i])
             + out[i]*(rp[j]-rp[i]) - p[i]*(ro[j]-ro[i])
             + out[j]*(cp[j]-cp[i]) - p[j]*(co[j]-co[i]))
        groups[i, j] = (S[i][j], D[i][j], n-1, v+(n-1)*R[i][j], u)
    return D, groups


def direct(out, p, R, S, Q, groups):
    n = len(p)
    data = []
    by_edge = {key: [] for key in groups}
    for path in permutations(range(n)):
        invoice, tokens, risk, qual = 0, 19, 0, Q
        for i in path:
            invoice += p[i]*tokens + 7*out[i]
            tokens += out[i]
        assert 0 < invoice <= 10**15
        for i, j in zip(path, path[1:]):
            qual += S[i][j]
            risk += R[i][j]
        row = (invoice, risk, exp(-L*risk/1000))
        by_edge[None].append(row)
        for edge in zip(path, path[1:]):
            by_edge[edge].append(row)
        data.append((invoice, qual*row[2]))
    return sorted(data), by_edge


def gates(data, row_abs, has_gain, U):
    """All budget breakpoints, plus expectations under the real point factors."""
    n, size = len(row_abs), len(data)
    shifts = [(sum(row_abs[:k+int(has_gain)]), comb(n-1, k)*q**k*(1-q)**(n-1-k))
              for k in range(n)]
    C, weights = zip(*data)
    mass = fsum(weights)
    count, worst, widest = 0, 0, 0
    score_err, score_bound = 0, 0
    for B in sorted({b for c in C for b in [c, c-1] if b >= C[0]}):
        count += 1
        r = bisect_right(C, B)
        actual, ref = fsum(weights[:r])/mass, r/size
        assert r > 0 and C[r-1] <= B and (r == size or B < C[r])
        lo = fsum(w*bisect_right(C, B-a) for a, w in shifts)/size
        hi = fsum(w*bisect_right(C, B+a) for a, w in shifts)/size
        assert lo-1e-12 <= actual <= hi+1e-12
        worst = max(worst, abs(actual-ref))
        widest = max(widest, hi-lo)
        smooth = fsum(w*min(1-exp(-1), a/B) for a, w in shifts)
        bound = smooth + exp(-1)*max(hi-ref, ref-lo)
        err = abs(fsum((w/mass-1/size)*exp(-c/B) for c, w in data[:r]))
        assert err <= bound + 1e-12
        scale = 100*mass/(size*U)
        score_err, score_bound = max(score_err, scale*err), max(score_bound, scale*bound)
    return f"budgets={count} max_cdf_delta={worst:.8g} max_cdf_width={widest:.8g} " \
           f"max_point_delta={score_err:.8g} max_point_bound={score_bound:.8g}"


def check(n, mode, seed):
    rng = Random(seed)
    p = [rng.randint(1, 9) for _ in range(n)]
    out = [rng.randrange(70) for _ in range(n)]
    if mode == "extreme":
        p[0], out[-1] = 10000, 50000
    if mode == "flat":
        out = [c*3 for c in p]
    R = [[0]*n for _ in range(n)]
    S = [[0]*n for _ in range(n)]
    Q = 0 if mode == "edge" else n*20
    for i, j in permutations(range(n), 2):
        R[i][j] = rng.randrange(1001)
        if mode in ["step", "risk"]:
            R[i][j] = 1000*int(out[i]*p[j] > out[j]*p[i])
        if mode not in ["risk", "edge"]:
            S[i][j] = rng.randrange(101)
    if mode == "edge":
        S[n-1][0] = 100
    D, groups = group_terms(out, p, R, S, Q)
    data, blocks = direct(out, p, R, S, Q, groups)
    size = len(data)
    mean2 = 2*sum(c for c, w in data)//size
    assert mean2*size == 2*sum(c for c, w in data)
    abs_rows = sorted((sum(map(abs, row)) for row in D), reverse=True)
    M = sum(abs_rows)//2
    scale = sqrt(sum((2*c-mean2)**2 for c, w in data)/(4*size)) or 1
    assert M <= sqrt(12*n)*scale
    A = fsum(w for c, r, w in blocks[None])/size
    vals, plain, fit = [], [], []
    exact_shift = fsum((2*c-mean2)*w/2 for c, w in data)/fsum(w for c, w in data)
    for edge, (weight, d, m, t, j) in groups.items():
        rows = blocks[edge]
        k = len(rows)
        assert sum(2*c-mean2 for c, r, w in rows) == d*k
        assert m*sum(r for c, r, w in rows) == t*k
        assert m*sum((2*c-mean2-d)*r for c, r, w in rows) == j*k
        a = fsum(w for c, r, w in rows)/k
        rho_hat = exp(-L*(t/m-groups[None][3]/n)/1000)
        assert abs(a/A-rho_hat) <= eta + 1e-13
        b = d/2 - L*j/(2000*m)
        diff = fsum((2*c-mean2)*w/2 for c, r, w in rows)/(k*a)-b
        assert abs(diff) <= beta*M/m + scale*1e-13
        if weight:
            vals.append(b)
            fit.append((weight*rho_hat, b))
            plain.append((weight, d/2))
    def average(rows):
        return fsum(w*x for w, x in rows)/fsum(w for w, x in rows)
    has_gain = any(any(row) for row in S)
    bound = beta*M/(n-int(has_gain)) + xi/(1-xi)*(max(vals)-min(vals))/2
    assert abs(exact_shift-average(fit)) <= bound + scale*1e-13
    print(f"n={n} mode={mode} seed={seed} sd={scale if M else 0:.8g} "
          f"shift/sd={exact_shift/scale:.8g} plain_error/sd={abs(exact_shift-average(plain))/scale:.8g} "
          f"fit_error/sd={abs(exact_shift-average(fit))/scale:.8g} bound/sd={bound/scale:.8g}")
    print("  "+gates(data, abs_rows, has_gain, Q+100*(n-1)))


if __name__ == "__main__":
    print(f"beta={beta:.12g} eta={eta:.12g} xi={xi:.12g}")
    print("n=500 sd units, risk error <=", beta*sqrt(6000)/500,
          "full H error <=", beta*sqrt(6000)/499+xi/(1-xi)*(sqrt(6)+L*sqrt(6000)/499)/2)
    for j, mode in enumerate(["risk", "edge", "step", "dense", "extreme", "flat"]):
        for n in [2, 3, 5, 6]:
            check(n, mode, 112270+10*j+n)
    print("All means, conditional responses and hard-gate enclosures OK.")
