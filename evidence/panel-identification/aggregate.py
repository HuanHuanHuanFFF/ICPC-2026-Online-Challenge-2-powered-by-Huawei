"""Integer enclosures for the ten fixed budget multipliers across the whole panel."""
from fractions import Fraction as F
from functools import lru_cache
from moments import value, score, sign


def times(a, b):
    products = [x*y for x in a for y in b]
    return min(products), max(products)


def signed(interval, k):
    a, b = interval
    return (a*k, b*k) if k >= 0 else (b*k, a*k)


def total(intervals):
    a = b = 0
    for x,y in intervals:
        a += x
        b += y
    return a,b


def certify_total(graphs, dependencies, digits=180):
    """Order the columns by case then by the stored basis order."""
    basis = []
    for name, words in sorted(graphs.items()):
        for v in dependencies[name]:
            basis.append((name, {words[label]: k for label,k in v.items()}))
    if len(basis) != 10:
        raise ValueError("expected ten directions")
    for words in graphs.values():
        if not all(1 <= w.C <= w.B <= 10**14 for w in words.values()):
            raise ValueError("every score in this panel must be legal under every multiplier")
    mat = [[value(v, j*next(iter(v)).B, digits) for _, v in basis] for j in range(1,11)]

    @lru_cache(maxsize=None)
    def minor(cols):
        # Laplace expansion along the last row. The first len(cols) rows are used.
        if not cols:
            return 1,1
        r = len(cols)-1
        return total(signed(times(mat[r][j], minor(cols[:p]+cols[p+1:])), (-1)**(r+p))
                     for p,j in enumerate(cols))

    allcols = tuple(range(10))
    det = minor(allcols)
    if not sign(det):
        raise ArithmeticError("singular aggregate observations")
    cofs = [signed(minor(allcols[:j]+allcols[j+1:]), (-1)**(9+j)) for j in allcols]
    # Use positive and negative parts of the last cofactor vector lifted to the original
    # words. The graph with greatest positive mass will have TV distance exactly 1/2.
    unique = {}
    directions = {}
    for name, words in graphs.items():
        by_sha = {}
        for w in words.values():
            by_sha.setdefault(w.sha, w)
        unique[name] = tuple(by_sha.values())
        directions[name] = [total(signed(c,v.get(w,0))
                                  for c,(g,v) in zip(cofs,basis) if name == g) for w in unique[name]]
    def positive(v):
        return max(0,v[0]), max(0,v[1])
    mass = {name:total(positive(v) for v in row) for name,row in directions.items()}
    low, high = [max(v[i] for v in mass.values()) for i in (0,1)]
    largest = max(mass, key=mass.get)
    if low <= 0 or any(mass[g][1] >= low for g in mass if g != largest):
        raise ArithmeticError("inconclusive mass")
    denominator = 2*10**digits
    delta = times(det, (F(1,denominator*high), F(1,denominator*low)))
    if max(map(abs,delta)) >= F(1,10**10):
        raise ArithmeticError("difference outside declared limit")
    # Enclose the two aggregate scores at 10B, including the unchanged graphs.
    rounding = []
    for polarity in (1,-1):
        intervals = []
        for name, words in unique.items():
            n = len(words)
            remaining = 2*low-mass[name][1], 2*high-mass[name][0]
            for w,v in zip(words,directions[name]):
                vplus = positive(signed(v,polarity))
                raw = total((signed(vplus,n), remaining))
                a,b = times(raw, score(w,10*w.B,digits))
                intervals.append((F(a,denominator*high*n), F(b,denominator*low*n)))
        lo,hi = total(intervals)
        rounding.append([(s*10**10+F(1,2))//1 for s in (lo,hi)])
    if len({x for row in rounding for x in row}) != 1:
        raise ArithmeticError("rounded aggregate not certified equal")
    return dict(digits=digits, column_cases=[g for g,_ in basis], det=det,
                det_scale_power=digits*10, max_positive_mass=[low, high],
                largest_graph=largest, mass_scale_power=digits*9,
                difference_10B=[str(x) for x in delta], rounded_10B_units=rounding)
