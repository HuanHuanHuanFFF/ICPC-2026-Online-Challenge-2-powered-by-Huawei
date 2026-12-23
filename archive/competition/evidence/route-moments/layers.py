"""Exact population moments under independent shuffles in arbitrary slot sets."""
from fractions import Fraction as F
from itertools import product


def dot(x, y):
    return sum(a*b for a, b in zip(x, y))


def center(x):
    mean = F(sum(x), len(x))
    return [a-mean for a in x]


def transpose(x, m, n):
    return [x[i*n+j] for j in range(n) for i in range(m)]


def margin(x, m, n):
    return [sum(x[i*n:(i+1)*n]) for i in range(m)]


def split(x, m, n, internal):
    """Grand mean, additive row and column coefficients, and residual."""
    mean = F(sum(x), m*(n-int(internal)))
    r = center(margin(x, m, n))
    c = center(margin(transpose(x, m, n), n, m))
    if not internal:
        u = [a/n for a in r]
        v = [b/m for b in c]
    elif m == 2:
        u, v = r, [0, 0]
    else:
        u = [((m-1)*a+b)/(m*(m-2)) for a, b in zip(r, c)]
        v = [(a+(m-1)*b)/(m*(m-2)) for a, b in zip(r, c)]
    residual = [0 if internal and i == j else x[i*n+j]-mean-u[i]-v[j]
                for i in range(m) for j in range(n)]
    assert not any(margin(residual, m, n))
    assert not any(margin(transpose(residual, m, n), n, m))
    return mean, u, v, residual


def symmetric(x, m, sign):
    return [(a+sign*b)*F(1, 2) for a, b in zip(x, transpose(x, m, m))]


def project(x, directions):
    """Rational Gram-Schmidt, returns projection vector."""
    result, basis = [0]*len(x), []
    for v in directions:
        for w in basis:
            f = F(dot(v, w), dot(w, w))
            v = [a-f*b for a, b in zip(v, w)]
        if any(v):
            basis.append(v)
            f = F(dot(x, v), dot(v, v))
            result = [a+f*b for a, b in zip(result, v)]
    return result


def moments(word, out, price, gains, risks, base):
    """Task i is assigned to layer word[i], with that same set of physical slots."""
    layers = sorted(set(word))
    slots = {a: [r for r, t in enumerate(word) if t == a] for a in layers}
    labels = range(3)  # variable part of C, G, E
    first = {a: [[0]*len(slots[a])**2 for _ in labels] for a in layers}
    directions = {a: [] for a in layers}
    mean = [base, 0, 0]
    terms = {}
    for a, b in product(layers, repeat=2):
        A, B = slots[a], slots[b]
        m, n = len(A), len(B)
        same = a == b
        if same and m == 1:
            continue
        order = [int(i < j) for i in A for j in B]
        adjacent = [int(i+1 == j) for i in A for j in B]
        directions[a].append(center(margin(adjacent, m, n)))
        directions[b].append(center(margin(transpose(adjacent, m, n), n, m)))
        for t in labels:
            x = order if t == 0 else adjacent
            y = [(0 if i == j else out[i]*price[j]) if t == 0
                 else (gains if t == 1 else risks)[i][j] for i in A for j in B]
            mu, u, v, y0 = split(y, m, n, same)
            x0 = split(x, m, n, same)[3]
            mean[t] += mu*sum(x)
            for layer, rates, values in (
                (a, margin(x, m, n), u),
                (b, margin(transpose(x, m, n), n, m), v)
            ):
                add = [s*w for s in center(rates) for w in values]
                first[layer][t] = [i+j for i, j in zip(first[layer][t], add)]
            if same:
                for sign, dim in [(1, m*(m-3)//2), (-1, (m-1)*(m-2)//2)]:
                    if dim > 0:
                        key = (a, a, sign, dim)
                        entry = terms.setdefault(key, [[], [], []])
                        entry[t].append((symmetric(x0, m, sign), symmetric(y0, m, sign)))
            elif min(m, n) > 1:
                if b < a:
                    x0, y0 = transpose(x0, m, n), transpose(y0, m, n)
                key = (min(a, b), max(a, b), 0, (m-1)*(n-1))
                terms.setdefault(key, [[], [], []])[t].append((x0, y0))

    cov = [[F(0) for _ in labels] for _ in labels]
    parts = {name: [0, 0] for name in ["single", "within", "across"]}
    for a in layers:
        m = len(slots[a])
        if m <= 1:
            continue
        L = first[a]
        for i, j in product(labels, repeat=2):
            cov[i][j] += F(dot(L[i], L[j]), m-1)
        parts["single"][0] += F(dot(L[0], L[0]), m-1)
        for col in range(m):
            px = project(L[0][col::m], directions[a])
            parts["single"][1] += F(dot(px, px), m-1)
    for (a, b, _, dim), pieces in terms.items():
        for i, j in product(labels, repeat=2):
            for x, y in pieces[i]:
                for u, v in pieces[j]:
                    cov[i][j] += F(dot(x, u)*dot(y, v), dim)
        part = parts["within" if a == b else "across"]
        shapes = [x for x, _ in pieces[1]]
        for x, y in pieces[0]:
            for u, v in pieces[0]:
                part[0] += F(dot(x, u)*dot(y, v), dim)
                part[1] += F(dot(project(x, shapes), u)*dot(y, v), dim)
    assert sum(p[0] for p in parts.values()) == cov[0][0]
    assert all(0 <= projected <= total for total, projected in parts.values())
    fraction = sum(p[1] for p in parts.values())/cov[0][0] if cov[0][0] else None
    return mean, cov, fraction, parts
