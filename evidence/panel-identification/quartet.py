"""Four fixed historical outputs on dev-risk-coupled-02. No search for new words."""
from collections import Counter
from fractions import Fraction as F
from itertools import combinations
from moments import N, value, sign

CASE = "dev-risk-coupled-02"
LABELS = ("5274812281693154610:1", "8681186804281067399:1",
          "8681186804281067399:6", "9330259598369933578:6")


def physical(case):
    a,b,c,d = [case.routes[k] for k in LABELS]
    x,y = set(range(130,138)), {356,357}
    changed = lambda word: {i for i,(u,v) in enumerate(zip(a,word),1) if u != v}
    if (changed(b), changed(c), changed(d)) != (x, x|y, y):
        raise ValueError("unexpected positions")
    for i in range(1,len(a)+1):
        if c[i-1] != (b[i-1] if i in x else d[i-1]):
            raise ValueError("unexpected block")

    def tasks(word):
        g, ctx = case.graph, case.graph.L
        for pos, u in enumerate(word,1):
            yield u, pos, ctx, ctx*g.p[u]+g.q[u]*g.O[u]
            ctx += g.O[u]

    events = (tasks, lambda w: combinations(w,2), lambda w: enumerate(zip(w,w[1:])))
    for event in events:
        if Counter(event(a))+Counter(event(c)) != Counter(event(b))+Counter(event(d)):
            raise ValueError("different marginal")
    if sum(w[136] == a[136] and w[355] == a[355] for w in (a,b,c,d)) != 1:
        raise ValueError("joint slot test")
    return dict(positions_X=sorted(x), positions_Y=sorted(y),
                joint_137_356=[a[136], a[355]], ordinary_arcs=len(a)-1,
                original_sha=case.sha256)


def algebra(words):
    a,b,c,d = [words[k] for k in LABELS]
    contrast = {a:1,b:-1,c:1,d:-1}
    if not d.C < a.C < c.C < b.C <= a.B:
        raise ValueError("fee order")
    for attr in ("C","H","R"):
        if sum(k*getattr(w,attr) for w,k in contrast.items()):
            raise ValueError("unexpected mean")
    h = a.H
    x,y = b.H-h,h-d.H
    u,v = b.C-a.C,a.C-d.C
    r,s = b.R-a.R,a.R-d.R
    if min(x,y,u,v,r,s) <= 0:
        raise ValueError("orientation")
    upper_u,upper_v = F(r,N)+F(u,d.C), F(s,N)+F(v,d.C)
    # For b' >= d.C, x/(exp(u')-1) + y/(1-exp(-v')) > h.
    gap = x*(1-upper_u)/upper_u + y/upper_v - h
    if upper_u >= 1 or gap <= 0 or (h-y)*(1+F(s,N)) <= h:
        raise ArithmeticError("budget sign proof")
    budgets = sorted({a.B, 11*a.B//10, 10**15, d.C, a.C-1,a.C,c.C-1,c.C,b.C-1,b.C})
    sensitivity = {}
    for budget in budgets:
        diff = value(contrast,budget)
        if sign(diff) != (1 if budget >= c.C else -1):
            raise ArithmeticError("budget check")
        sensitivity[str(budget)] = dict(twice_gap=diff,
                                       pass_counts=[int(a.C<=budget)+int(c.C<=budget),
                                                    int(b.C<=budget)+int(d.C<=budget)])
    return dict(labels=LABELS, contributions_H_C_R=[[w.H,w.C,w.R] for w in contrast],
                upper_u=str(upper_u), upper_v=str(upper_v), gap_lower=str(gap),
                second_cost_difference=-u*v, sensitivity=sensitivity)
