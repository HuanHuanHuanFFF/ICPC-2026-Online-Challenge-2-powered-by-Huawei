"""Witness families for the fixed-length sharp connectivity bounds. Synthetic inputs only."""
from decimal import Decimal, localcontext
import json

from circles import cycles, profile, succ
from verify_moments import shape_partitions
from verify_support import bounds, stats, witness_counts


class Circle:
    def __init__(self, k):
        self.k, self.labels, self.points = k, k, []

    def point(self, vertex):
        label = self.labels
        self.labels += 1
        return (vertex, label), (None, label)

    def gadget(self, u, v, last=None):
        x, y = self.point(u)
        t, z = self.point(v)
        i = len(self.points) if last is None else 1 + max(
            i for i, (w, _) in enumerate(self.points) if w == last)
        self.points[i:i] = [x, t, y, z]

    def forest(self, deg):
        remain = deg.copy()
        stack = []
        while max(remain) > 1:
            x, y = remain.index(max(remain)), remain.index(1)
            stack.append((x, y))
            remain[x] -= 1
            remain[y] = 0
        leaves = [i for i, d in enumerate(remain) if d]
        assert len(leaves)%2 == 0
        for i in range(0, len(leaves), 2):
            self.gadget(leaves[i], leaves[i+1])
        for x, y in reversed(stack):
            self.gadget(x, y, x)

    def ring(self):
        # The two occurrences of each group's pivot meet across a gadget boundary.
        for i in range(self.k):
            x, y = self.point(i)
            t, z = self.point((i+1) % self.k)
            self.points += [x, z, y, t]
        self.points = self.points[-1:] + self.points[:-1]

    def clique(self, vertices):
        pairs = [self.point(i) for i in vertices]
        self.points.extend(p for p, _ in pairs)
        self.points.extend(p for _, p in pairs)

    def endpoints(self, shape):
        vertices, parts = [], [[i] for i in range(self.k)]
        for v, label in self.points:
            if v is None:
                vertices.append(label)
            else:
                if len(parts[v]) == 1:
                    vertices.append(v)
                else:
                    assert vertices[-1] == v
                parts[v].append(label)
        assert tuple(map(len, parts)) == shape
        root = vertices.index(0)
        p = tuple(vertices[root+1:] + vertices[:root])
        assert sorted(p) == list(range(1, sum(shape)))
        old = succ(p)
        new = old.copy()
        for c in parts:
            for x, y in zip(c, c[1:] + c[:1]):
                new[x] = old[y]
        route, = cycles(new)
        assert route[0] == 0
        return p, route[1:]


def construct(shape, low):
    k = len(shape)
    d = [m-1 for m in shape]
    h = sum(d)//2
    odd = [i for i, x in enumerate(d) if x%2]
    circle = Circle(k)
    if not low:
        base = [x%2 for x in d]
        circle.clique(odd)
        for v, x in enumerate(base):
            if x == 0:
                circle.gadget(v, v)
                base[v] = 2
    elif h <= k-1:
        base = d.copy()
        circle.forest(base)
    elif odd:
        base = [1 if x%2 else 2 for x in d]
        for i in range(k):
            base[i] += min(d[i]-base[i], 2*k-2-sum(base))
        assert sum(base) == 2*k-2
        circle.forest(base)
    else:
        base = [2]*k
        circle.ring()
    for i, x in enumerate(d):
        for _ in range((x-base[i])//2):
            circle.gadget(i, i, i)
    return circle.endpoints(shape)


def score(p, q):
    # Explicit problem data, generated separately in both gain directions.
    n = len(p)
    assert n <= 500
    inputs = {"n": n, "L0": 1, "B": n, "Q": [1]*n, "O": [0]*n,
              "p": [1]*n, "q": [1]*n, "DAG": [], "windows": [[1, n]]*n}

    def judge(z, gains):
        assert sorted(z) == list(range(1, n+1))
        pos = {x: j+1 for j, x in enumerate(z)}
        assert all(pos[x] < pos[y] for x, y in inputs["DAG"])
        cost = quality = gain = risk = 0
        tokens = inputs["L0"]
        for j, x in enumerate(z):
            t = x-1
            lo, hi = inputs["windows"][t]
            assert lo <= j+1 <= hi
            quality += inputs["Q"][t]
            cost += tokens * inputs["p"][t] + inputs["O"][t] * inputs["q"][t]
            tokens += inputs["O"][t]
            if j:
                gain += (z[j-1], x) in gains
                risk += 0
        assert cost <= inputs["B"] and cost == n
        with localcontext() as ctx:
            ctx.prec = 40
            points = (100*Decimal(quality+gain)/(quality + 100*(n-1))
                      * (-Decimal(cost)/inputs["B"] - Decimal("0.002")*risk).exp())
        return {"quality": quality, "gain": gain, "risk": risk, "cost": cost,
                "points": str(points)}

    scores = {}
    for name, target in (("first", p), ("second", q), ("tie", ())):
        gains = set(zip(target, target[1:]))
        a, b = judge(p, gains), judge(q, gains)
        cmp = (a["gain"] > b["gain"]) - (a["gain"] < b["gain"])
        assert cmp == {"first": 1, "second": -1, "tie": 0}[name]
        scores[name] = [a, b]
    return {"inputs": inputs, "S": "1 on targeted real adjacencies, 0 elsewhere",
            "R": "all zero", "words": [p, q], "scores": scores}


def test(shape, low):
    p, q = construct(shape, low)
    found, ring = witness_counts(p, q, False)
    assert found == shape
    assert ring == profile(p, q)[4]
    target = bounds(shape)[int(not low)]
    assert tuple(map(len, stats(ring))) == (target, target)
    return {"shape": shape, "bound": "low" if low else "high",
            "p": p, "q": q, "rings": ring}


def run():
    tests = []
    for n in range(3, 17):
        for shape in shape_partitions(n):
            if (n-len(shape))%2 == 0:
                for low in (True, False):
                    tests.append(test(shape, low))
    fixtures = [test((2, 2, 3, 3), True), test((3, 3, 3, 3), True),
                test((2, 2, 3, 3), False), test((2, 2, 2, 4, 5, 7), True)]
    return {"shapes_checked": len(tests)//2,
            "masks_checked": sum(len(r["rings"]) for r in tests),
            "examples": fixtures,
            "independent_scores": [score(r["p"], r["q"]) for r in fixtures[:2]]}


if __name__ == "__main__":
    print(json.dumps(run(), indent=2))
