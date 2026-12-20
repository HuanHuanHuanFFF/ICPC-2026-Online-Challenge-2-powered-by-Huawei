"""Independent geometric checks for the carrier proof, using exact tree cuts.

A run of |n| unit leaves with common sign may be represented by one node.
The verifier splits it lazily as an ordinary binary tree. These abstract
large trees exercise lemmas, not the competition's N<=500 inputs.
"""
import argparse
from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from hashlib import sha256
from itertools import product
import json
from pathlib import Path

from trigger_clock import Carrier, Clock

HERE = Path(__file__).resolve().parent
TALLY = Counter()


class Tree:
    def __init__(self, source):
        if isinstance(source, int):
            self.u = source
            self.n = max(1, abs(source))
            self.children = None
        else:
            self.children = tuple(v if isinstance(v, Tree) else Tree(v) for v in source)
            assert len(self.children) == 2
            self.u = sum(v.u for v in self.children)
            self.n = sum(v.n for v in self.children)

    def split(self):
        if self.children is None:
            assert self.n > 1
            left = self.u//2
            self.children = Tree(left), Tree(self.u-left)
        return self.children

    def vertices(self):
        yield self
        for child in self.children or ():
            yield from child.vertices()

    def atoms(self):
        return {x for x in self.vertices() if not x.children}

    def retain(self, selected):
        if self.children is None:
            return self if self in selected else None
        a, b = [c.retain(selected) for c in self.children]
        return Tree((a, b)) if a and b else a or b

    def strength(self):
        # For a not-yet-expanded homogeneous run, both absolute extrema
        # occur at the endpoints of its mass interval.
        return max(1, *(max(abs(v.u), abs(self.u-v.u)) for v in self.vertices()))


def boundary(t, groups):
    # Independently count edges needed for a given fixed partition by
    # extending the possible incident colors upward (Fitch intersection).
    color = {v: i for i, g in enumerate(groups) for v in g.atoms()}
    assert len(color) == sum(len(g.atoms()) for g in groups) == len(t.atoms())
    assert set(color) == t.atoms()

    def count(node):
        if not node.children:
            return {color[node]}, 0
        (a, p), (b, q) = [count(x) for x in node.children]
        return (a & b, p+q) if a & b else (a | b, p+q+1)
    return count(t)[1]


def side(t, s):
    a = t.retain(s)
    b = t.retain(t.atoms()-s)
    return a, b


def orient(u):
    return -1 if u < 0 else 1


def smallest(t, sign, threshold):
    assert sign*t.u >= threshold > 1
    # A direct child may be below threshold while hiding a larger grandchild.
    t = min((u for u in t.vertices() if sign*u.u >= threshold), key=lambda u: u.n)
    while True:
        larger = [v for v in t.split() if sign*v.u >= threshold]
        if not larger:
            return t
        t = larger[0]


def positive(t, a, sign=1):
    """Section 2.3, including multiple large negative twigs."""
    r = smallest(t, sign, a)
    terminal = set()

    def mark(u):
        if sign*u.u <= -a:
            u.split()
        flags = [mark(v) for v in u.children or ()]
        if any(flags):
            return True
        if sign*u.u <= -a:
            terminal.add(u)
            return True
        return False

    mark(r)
    TALLY["terminal_"+str(len(terminal))] += 1
    if not terminal:
        result = r
    else:
        paths = [[]]

        def follow(u, path):
            if u in terminal:
                return
            a, b = u.children
            touches = [any(v in terminal for v in c.vertices()) for c in (a, b)]
            if all(touches):
                for c in (a, b):
                    p = []
                    paths.append(p)
                    follow(c, p)
            else:
                assert any(touches)
                path.append(b if touches[0] else a)
                follow(a if touches[0] else b, path)
        follow(r, paths[0])
        assert len(paths) <= 2*len(terminal)-1
        line = next(p for p in paths if sign*sum(v.u for v in p) > a/2)
        chosen = next(line[i:i+n] for n in range(1, len(line)+1)
                      for i in range(len(line)+1-n) if sign*sum(v.u for v in line[i:i+n]) >= a/2)
        result = t.retain(set().union(*(v.atoms() for v in chosen)))
    assert a/2 <= sign*result.u <= 2*a and result.strength() <= 4*a
    rest = t.retain(t.atoms()-result.atoms())
    assert not rest or boundary(t, [result, rest]) <= 2
    return result


def regular(t):
    q = abs(t.u)
    assert q >= 1000 and t.strength() <= 8*q
    ptr = t
    while 3*ptr.n > 2*t.n:
        ptr = max(ptr.split(), key=lambda v: v.n)
    assert 3*ptr.n >= t.n
    chosen = set()
    for major, block in enumerate(side(t, ptr.atoms())):
        sign, cur, target = orient(block.u), block, F(abs(block.u), 2)
        selected = set()
        depth = 0
        while abs(cur.u)*20 > q:
            step = smallest(cur, sign, F(abs(cur.u), 3))
            if sign*step.u >= target:
                cur = step
            else:
                selected |= step.atoms()
                target -= sign*step.u
                cur = cur.retain(cur.atoms()-step.atoms())
            depth += 1
        assert depth <= 16
        whole = block.atoms()
        pieces = sorted([selected, whole-selected], key=lambda p: -sum(v.n for v in p))
        chosen |= pieces[major]
    parts = side(t, chosen)
    assert boundary(t, parts) <= 33
    assert all(4*q <= 10*orient(t.u)*v.u <= 6*q and 6*v.n >= t.n for v in parts)
    TALLY["ordinary"] += 1
    return parts


def opposite(t):
    strength = t.strength()
    assert strength >= 10000 and strength > 8*abs(t.u)
    anchor = next(v for v in t.vertices()
                  if max(abs(v.u), abs(t.u-v.u)) == strength)
    a, b = sorted(side(t, anchor.atoms()), key=lambda v: v.n)
    if a.n*8 < t.n:
        c, d = regular(b)
        a, b = t.retain(a.atoms() | c.atoms()), d
        TALLY["resize"] += 1
    assert a.u*b.u < 0 and boundary(t, (a, b)) <= 34
    assert all(v.n*8 >= t.n and strength <= 5*abs(v.u) <= 5*strength for v in (a, b))
    TALLY["opposite"] += 1
    return a, b


def compile_stream(t, label):
    q = abs(t.u)
    f = t.strength()
    assert q and (f <= 1000*q or (q < 10000 and f <= 10**7))
    if q < 10000:
        TALLY["end"] += 1
        return Carrier(q)
    if f <= 8*q:
        a, b = regular(t)
        return Carrier(q, a=compile_stream(a, label+"a"), b=compile_stream(b, label+"b"))
    sign = orient(t.u)
    anchor = next(x for x in t.vertices() if max(abs(x.u), abs(t.u-x.u)) == f)
    pool = next(c for c in side(t, anchor.atoms()) if c.u*sign >= f)
    normal = []
    for upper in (35, 85):
        left = F(upper*q, 100)
        group = []
        while left > F(q, 20):
            pick = positive(pool, left/2, sign)
            group.append(pick)
            pool = pool.retain(pool.atoms()-pick.atoms())
            left -= sign*pick.u
        assert len(group) <= 10
        block = t.retain(set().union(*(x.atoms() for x in group)))
        assert block.strength() <= 8*abs(block.u)
        normal.append(block)
    a, b = normal
    rest = t.retain(t.atoms()-a.atoms()-b.atoms())
    assert rest.u*sign < 0 and rest.strength() <= 43*f
    if rest.strength() > 8*abs(rest.u) and rest.strength() >= 10000:
        w, n = sorted(opposite(rest), key=lambda v: -sign*v.u)
        assert w.u*sign > 0 and n.u*sign < 0
    else:
        w, n = None, rest
    pieces = [a, b, n]+([w] if w else [])
    assert boundary(t, pieces) <= 75
    assert all(100*v.n**128*abs(v.u) <= 85*t.n**128*q for v in pieces)
    TALLY["conflict"] += 1
    return Carrier(q, label, compile_stream(a, label+"a"), compile_stream(b, label+"b"),
                   compile_stream(n, label+"n"), compile_stream(w, label+"w") if w else None)


@lru_cache(None)
def shapes(n):
    if n == 1:
        return (None,)
    return tuple((a, b) for m in range(1, n) for a in shapes(m) for b in shapes(n-m))


def leafify(shape, values):
    return next(values) if not shape else tuple(leafify(v, values) for v in shape)


def comb(source, amount):
    for _ in range(amount):
        source = (source, 1)
    return source


def run():
    local = 0
    for n in range(2, 7):
        for shape in shapes(n):
            for row in product((-1, 0, 1), repeat=n):
                if sum(row) < 2:
                    continue
                t = Tree(leafify(shape, iter(row)))
                for k in range(3, 2*sum(row)+1):
                    positive(t, F(k, 2))
                    local += 1
    for source in [(comb(-12, 15), 3), (comb(-13, 16), comb(-14, 17)),
                   ((comb(-7, 8), comb(-9, 11)), (comb(-12, 14), comb(-8, 9)))]:
        t = Tree(source)
        assert t.u == 6
        positive(t, F(6))
    assert all(TALLY["terminal_"+str(k)] for k in (1, 2, 4))
    # A very unbalanced volume on the initial cut, with a large genuinely
    # positive region and an almost equally large opposite one.
    neutral = (5000, -5000)
    for _ in range(4):
        neutral = (neutral, neutral)
    opposite(Tree((10000, (-10000, neutral))))
    assert TALLY["resize"]
    results = []
    for name, source in [
        ("regular", (50000, 70000)),
        ("repeated", ((500000, -490000), (640000, -630000))),
        ("ragged", (((-380000, 695000), -282311), ((108111, -108123), 201))),
        ("dilute", ((191000, -161000), (51000, -51000))),
    ]:
        tree = Tree(source)
        left = compile_stream(tree, name)
        result = Clock(left, Carrier(abs(tree.u))).run()
        results.append(dict(name=name, leaf_count=tree.n, net=tree.u, max_side=tree.strength(),
                            compressed=len(tree.atoms()), requests=result["requests"],
                            depth=result["nested_calls"], peak_open=result["peak_open"]))
    return dict(signed_small_cases=local, checks=dict(sorted(TALLY.items())), symbolic=results)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    data = run()
    raw = (json.dumps(data, indent=2)+"\n").encode()
    file = HERE/"geometry.json"
    if args.create and not file.exists():
        with file.open("xb") as fh:
            fh.write(raw)
    assert file.read_bytes() == raw
    print(data)
    print("geometry", sha256(raw).hexdigest())
