"""Given CF2291A routes, 1-based task ids and positions, integer milli-units for Q/G/R."""
from array import array
from dataclasses import dataclass, replace
from decimal import Decimal, localcontext
from hashlib import sha256
from pathlib import Path

from route_sources import CACHE, dev_rows, prepare, probe_rows, require, verified
from native_input import native_file


def route_sha(route):
    return sha256((" ".join(map(str, route)) + "\n").encode("ascii")).hexdigest()


def _milli(token):
    # Only used for the pinned input files on the 0.001 grid.
    if token[-4:-3] == b".":
        return int(token[:-4] + token[-3:])
    whole, _, frac = token.partition(b".")
    require(len(frac) <= 3, "precision")
    return int(whole + frac.ljust(3, b"0"))


@dataclass(frozen=True)
class Score:
    legal: bool
    C: int
    G: int
    R: int
    score: Decimal
    reason: str = "ok"


@dataclass(frozen=True, repr=False)
class Graph:
    n: int
    L: int
    B: int
    Q: int
    quality: tuple
    O: tuple
    p: tuple
    q: tuple
    G: tuple
    R: tuple
    edges: tuple
    windows: tuple

    @classmethod
    def parse(cls, data):
        """Read the original line-based layout after checking the frozen input SHA."""
        rows = iter(data.splitlines())
        n, L, B = map(int, next(rows).split())
        jobs = [(0, 0, 0, 0)]
        for _ in range(n):
            base, o, p, q = next(rows).split()
            jobs.append((_milli(base), int(o), int(p), int(q)))
        quality, opens, prices, extras = zip(*jobs)

        def matrix(code):
            result = [array(code, [0]) * (n + 1)]
            for _ in range(n):
                row = array(code, [0])
                row.extend(map(_milli, next(rows).split()))
                require(len(row) == n + 1, "matrix width")
                result.append(row)
            return tuple(result)

        G, R = matrix("I"), matrix("H")
        edges = tuple(tuple(map(int, next(rows).split())) for _ in range(int(next(rows))))
        windows = ((0, 0),) + tuple(tuple(map(int, row.split())) for row in rows)
        require(len(windows) == n + 1, "window count")
        return cls(n, L, B, sum(quality), quality, opens, prices, extras, G, R, edges, windows)

    def judge(self, route):
        """Price by suffix sums, independently of the archived prefix-length checker."""
        if (len(route) != self.n or any(type(x) is not int for x in route)
                or set(route) != set(range(1, self.n + 1))):
            return Score(False, 0, 0, 0, Decimal(0), "permutation")
        pos = [0] * (self.n + 1)
        for i, x in enumerate(route, 1):
            pos[x] = i
        C = self.L * sum(self.p)
        suffix = 0
        for x in reversed(route):
            C += self.O[x] * (self.q[x] + suffix)
            suffix += self.p[x]
        G = sum(self.G[x][y] for x, y in zip(route, route[1:]))
        R = sum(self.R[x][y] for x, y in zip(route, route[1:]))
        if any(not self.windows[x][0] <= pos[x] <= self.windows[x][1] for x in route):
            return Score(False, C, G, R, Decimal(0), "window")
        if any(pos[x] >= pos[y] for x, y in self.edges):
            return Score(False, C, G, R, Decimal(0), "precedence")
        if C > self.B:
            return Score(False, C, G, R, Decimal(0), "budget")
        with localcontext() as ctx:
            ctx.prec = 60
            den = self.Q + 100_000 * (self.n - 1)
            quality = Decimal(self.Q + G) / den if den else Decimal(1)
            value = 100 * quality * (-Decimal(C) / self.B - Decimal(R) / 500_000).exp()
        return Score(True, C, G, R, value)


@dataclass(frozen=True, repr=False)
class Case:
    name: str
    graph: Graph
    routes: dict
    reports: dict
    path: Path
    sha256: str
    dataset: str

    def native(self):
        """Return the zero-diagonal copy and the two counts of corrected entries."""
        raw = verified(self.path.read_bytes(), self.sha256)
        path, data, changed = native_file(self.path, raw, next(iter(self.routes.values())))
        g = Graph.parse(data)
        require(all(g.G[i][i] == g.R[i][i] == 0 for i in range(1, g.n + 1)), "diagonal")
        return replace(self, graph=g, path=path, sha256=sha256(data).hexdigest()), changed

    def pairs(self, arm=4):
        """Yield (1-based transition number or seed, left route, right route)."""
        if self.dataset == "probes":
            require(arm == 4, "no arm parameter for probes")
            for k in range(1, len(self.routes)):
                yield k, self.routes[str(k - 1)], self.routes[str(k)]
        else:
            require(arm in (4, 6), "choose 4 or 6")
            seeds = sorted({int(key.split(":")[0]) for key in self.routes})
            for k in seeds:
                yield k, self.routes[f"{k}:1"], self.routes[f"{k}:{arm}"]


def panels(dataset, *, archive=None, native=False):
    """Yield the fixed panel. archive overrides CF2291A_PROBES for the optional zip."""
    cases = prepare(dataset)
    rows = probe_rows(cases, archive) if dataset == "probes" else dev_rows(cases)
    for name, entries in rows:
        path = CACHE / dataset / f"{name}.in"
        digest = cases[name]["sha256"]
        graph = Graph.parse(verified(path.read_bytes(), digest))
        require(graph.n == cases[name]["n"], name)
        routes = {k: v[0] for k, v in entries.items()}
        reports = {k: v[1] for k, v in entries.items() if v[1] is not None}
        case = Case(name, graph, routes, reports, path, digest, dataset)
        yield case.native()[0] if native else case
