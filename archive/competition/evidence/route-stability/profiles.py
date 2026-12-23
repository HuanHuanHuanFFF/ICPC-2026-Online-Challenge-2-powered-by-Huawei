"""Exact analysis of fixed, supplied words. All exposed task numbers start at one."""
from decimal import Decimal as D, getcontext
from fractions import Fraction as F
from itertools import combinations, product
from pathlib import Path
import gzip
import hashlib
import json
import re

HERE = Path(__file__).resolve().parent
HISTORY = HERE.parent / "controlled-reconnection/landing-mechanisms/helm/evidence"
getcontext().prec = 50


def sha(data):
    return hashlib.sha256(data).hexdigest()


def sign(x):
    return int(x > 0) - int(x < 0)


def logsign(a, b, toll):
    """Compare a*exp(-toll) with b. Rational series bounds after range reduction."""
    if a == 0 or b == 0:
        return sign(a-b)
    if a == b:
        return -sign(toll)
    if a < b:
        return -logsign(b, a, -toll)
    s = 0
    while a >= 2*b:
        b *= 2
        s += 1
    z, h = F(a-b, a+b), F(1, 3)
    p, q, t, lo = z, h, 1, F(0)
    while t < 129:
        lo += 2 * (p + s*q) / t
        p, q, t = p*z*z, q*h*h, t+2
        hi = lo + 2 * (p/(1-z*z) + s*q/(1-h*h)) / t
        if lo > toll:
            return 1
        if hi < toll:
            return -1
    raise ArithmeticError("no separated rational interval")


def first_true(maximum, test):
    if not test(maximum):
        return None
    lo, hi = 0, maximum
    while lo < hi:
        mid = (lo + hi) // 2
        if test(mid):
            hi = mid
        else:
            lo = mid + 1
    return lo


def milli(tok):
    a, _, b = tok.partition(b".")
    return 1000*int(a) + int(b.ljust(3, b"0"))


def clip(x, l, h):
    return min(h, max(l, x))


def zero_diagonals(text):
    n = int(text.split(None, 1)[0])
    positions = {3 + 4*n + m*n*n + i*(n+1): m for m in range(2) for i in range(n)}
    pos, chunks, counts = 0, [], [0,0]
    for idx, token in enumerate(re.finditer(rb"\S+", text)):
        if idx in positions and milli(token.group()):
            counts[positions[idx]] += 1
            chunks.extend((text[pos:token.start()], b"0"))
            pos = token.end()
    return b"".join(chunks + [text[pos:]]), counts


class Graph:
    def __init__(self, path):
        text = gzip.decompress(path.read_bytes())
        self.input_sha256 = sha(text)
        text, self.corrected = zero_diagonals(text)
        self.normalized_sha256 = sha(text)
        it = iter(text.split())
        self.n, self.L, self.B = (int(next(it)) for _ in range(3))
        n = self.n
        rows = [(milli(next(it)), int(next(it)), int(next(it)), int(next(it))) for _ in range(n)]
        self.Q, self.O, self.p, self.q = map(list, zip(*rows))
        self.S, self.R = ([[milli(next(it)) for _ in range(n)] for _ in range(n)] for _ in range(2))
        self.arrows = [(int(next(it))-1, int(next(it))-1) for _ in range(int(next(it)))]
        self.windows = [(int(next(it)), int(next(it))) for _ in range(n)]
        assert next(it, None) is None

    def fee(self, w, O, p):
        tail, c = 0, 0
        for i in reversed(w):
            c += O[i] * (self.q[i] + tail)
            tail += p[i]
        return c + self.L * tail

    def state(self, w):
        assert sorted(w) == list(range(self.n))
        rank = {i:k for k, i in enumerate(w, 1)}
        geometry = all(rank[i] < rank[j] for i, j in self.arrows)
        geometry &= all(l <= rank[i] <= r for i, (l, r) in enumerate(self.windows))
        c = self.fee(w, self.O, self.p)
        x = sum(self.Q) + sum(self.S[i][j] for i, j in zip(w, w[1:]))
        u = sum(self.Q) + 100000*(self.n-1)
        r = sum(self.R[i][j] for i, j in zip(w, w[1:]))
        valid = geometry and c <= self.B
        score = (D(x)/u if u else D(1)) * 100 * (-D(c)/self.B-D(r)/500000).exp()
        return dict(C=c, X=x, R=r, valid=valid, score10=f"{score if valid else D(0):.10f}")


class Pair:
    def __init__(self, g, a, b, vary=("all", "all")):
        self.g, self.a, self.b = g, a, b
        self.A, self.B = g.state(a), g.state(b)
        assert self.A["valid"] and self.B["valid"] and a != b
        self.dC = self.A["C"] - self.B["C"]
        self.dR = self.A["R"] - self.B["R"]
        self.sign = self.compare(self.dC)
        self.vary = [set(range(g.n)) if v == "all" else {i-1 for i in v} for v in vary]
        da, db = set(zip(a, a[1:])), set(zip(b, b[1:]))
        self.exclusive = (da-db, db-da)
        self.shared = da & db
        self.K = [[] for _ in a]
        rank = {i:k for k, i in enumerate(b)}
        for i, j in combinations(a, 2):
            if rank[i] > rank[j]:
                self.K[i].append((j, 1))
                self.K[j].append((i, -1))

    def compare(self, fee):
        return logsign(self.A["X"], self.B["X"], F(fee, self.g.B) + F(self.dR, 500000))

    def qualities(self, k, mode):
        # Return the least comparison sign. Both endpoint choices are needed at zero quality.
        g, (ea, eb) = self.g, self.exclusive
        sq = k if mode in ("same", "split") else 0
        ss = k if mode != "R" else 0
        sr = k if mode != "S" else 0
        options = []
        for common in (-1, 1):
            qa = qb = sum(clip(q+common*sq, 0, 100000) for q in g.Q)
            sa = sb = sum(clip(g.S[i][j]+common*ss, 0, 100000) for i, j in self.shared)
            ra = rb = 0
            if mode == "split":
                qa, qb = (sum(clip(q+t*sq, 0, 100000) for q in g.Q) for t in (-1, 1))
                sa, sb = (sum(clip(g.S[i][j]+t*ss, 0, 100000) for i,j in self.shared)
                          for t in (-1, 1))
                ra, rb = (sum(clip(g.R[i][j]+t*sr, 0, 1000) for i,j in self.shared)
                          for t in (1, -1))
            ua, ub = qa+100000*(g.n-1), qb+100000*(g.n-1)
            x = qa + sa + sum(max(0, g.S[i][j]-ss) for i,j in ea)
            y = qb + sb + sum(min(100000, g.S[i][j]+ss) for i,j in eb)
            r = ra-rb + sum(min(1000, g.R[i][j]+sr) for i,j in ea)
            r -= sum(max(0, g.R[i][j]-sr) for i,j in eb)
            s = logsign(x*ub, y*ua, F(self.dC, g.B) + F(r, 500000))
            options.append(dict(k=k, sign=s, common=common, X=[x, y], dR=r, U=[ua, ub]))
        left, right = options
        if left["sign"] != right["sign"]:
            return min(options, key=lambda v: v["sign"])
        (a,b), (c,d) = left["X"], right["X"]
        return right if c*b < a*d else left

    def quality_radius(self, mode):
        maximum = 1000 if mode == "R" else 100000
        k = first_true(maximum, lambda t: self.qualities(t, mode)["sign"] < 0)
        return dict(strict=k, checks=[self.qualities(i, mode)
                                    for i in ([k-1, k] if k else [maximum])])

    def ceiling(self, k):
        g = self.g
        O, p = ([min(h, z + (k if i in self.vary[d] else 0)) for i, z in enumerate(row)]
                for d, (row, h) in enumerate(((g.O, 50000), (g.p, 10000))))
        return [g.fee(w, O, p) for w in (self.a, self.b)]

    def fees(self, k):
        g, K = self.g, self.K
        # Work in actual integer coordinates. Taking an adverse endpoint never hurts
        # the unconstrained difference when the entire coefficient interval has one sign.
        base = [g.O, g.p]
        bounds = [[(max(l,z-k), min(h,z+k)) if i in self.vary[d] else (z,z)
                   for i,z in enumerate(base[d])] for d,(l,h) in enumerate(((0,50000),(1,10000)))]
        tangent = self.dC
        invisible = True
        for d in range(2):
            for i, (lo, hi) in enumerate(bounds[d]):
                coeff = (1-2*d) * sum(t*base[1-d][j] for j,t in K[i])
                tangent += coeff * ((hi if coeff > 0 else lo) - base[d][i])
                invisible &= (lo == hi or coeff == 0)
        # With zero linear terms and no inversions among the active rows,
        # all their signs within each column agree. Check saturation directly.
        saturated = False
        if invisible and all(g.O[i] + k <= 50000 for i in self.vary[0]):
            yp = {}
            for j in self.vary[1]:
                s = {-t for i,t in K[j] if i in self.vary[0]}
                if len(s) > 1:
                    break
                y = g.p[j] + k * next(iter(s), 0)
                if not (1 <= y <= 10000):
                    break
                yp[j] = y
            else:
                saturated = True
                for j, y in yp.items():
                    bounds[1][j] = (y,y)
        changed = True
        while changed:
            changed = False
            for d in range(2):
                other = bounds[1-d]
                for i,(lo, hi) in enumerate(bounds[d]):
                    if lo == hi:
                        continue
                    low = high = 0
                    for j,t in K[i]:
                        u, v = other[j]
                        if (1-2*d)*t > 0:
                            low += u
                            high += v
                        else:
                            low -= v
                            high -= u
                    if low < 0 < high:
                        continue
                    x = hi if high > 0 else lo
                    bounds[d][i] = (x, x)
                    changed = True
        free = [[i for i,(l,h) in enumerate(row) if l < h] for row in bounds]
        d = int(len(free[0]) > len(free[1]))
        count = len(free[d])
        cap = self.ceiling(k)
        out = dict(k=k, tangent=tangent, tangent_sign=self.compare(tangent),
                   ceiling=cap, box_safe=max(cap) <= g.B, free=list(map(len,free)),
                   invisible_saturation=saturated)
        if count > 12:
            out.update(exact=False)
            return out
        best = None
        for mask in product((0, 1), repeat=count):
            vals = [[l for l,h in row] for row in bounds]
            for i,v in zip(free[d], mask):
                vals[d][i] = bounds[d][i][v]
            for i in free[1-d]:
                coeff = (2*d-1)*sum(t*vals[d][j] for j,t in K[i])
                vals[1-d][i] = bounds[1-d][i][int(coeff > 0)]
            ca, cb = (g.fee(w, *vals) for w in (self.a, self.b))
            if best is None or (ca-cb, -ca) > best[:2]:
                best = (ca-cb, -ca, vals)
        diff, neg, vals = best
        directions = ["".join("0+-"[sign(z-v)] for z,v in zip(row, old))
                      for row,old in zip(vals,base)]
        out.update(exact=True, maximum=diff, mixed_error=diff-tangent, C=[-neg,-neg-diff],
                   directions=directions, witness_safe=max(-neg, -neg-diff) <= g.B,
                   algebraic_sign=self.compare(diff))
        return out


def fixtures():
    output = {}
    for name, meta in json.loads((HERE / "fixtures.json").read_text()).items():
        g = Graph(HERE / "fixtures" / (name+".in.gz"))
        assert g.input_sha256 == meta["input_sha256"]
        out = output[name] = {}
        for label, pair in meta["pairs"].items():
            u, v = ([i-1 for i in w] for w in pair)
            obj = Pair(g, u, v, meta["vary_O_p"])
            assert obj.sign == 1
            data = [obj.fees(1)]
            if data[0]["algebraic_sign"] >= 0:
                data.append(obj.fees(2))
            out[label] = dict(A=obj.A, B=obj.B, dC=obj.dC, dR=obj.dR, trials=data)
    return output


def histories():
    out = {}
    for path in sorted(HISTORY.rglob("case.in.gz")):
        g = Graph(path)
        group = out.setdefault(g.input_sha256, dict(n=g.n, budget=g.B, source=[], files={},
                                                   normalized_sha256=g.normalized_sha256,
                                                   corrected_diagonals=g.corrected,
                                                   distinct={}, pairs=[]))
        group["source"].append(path.relative_to(HERE.parent).as_posix())
        words = {}
        for z in sorted(path.parent.glob("*.out")):
            raw = z.read_bytes()
            w = tuple(int(t)-1 for t in raw.split())
            key = words.setdefault(w, z.stem)
            group["files"][z.name] = dict(sha256=sha(raw), label=key)
            group["distinct"][key] = g.state(w)
        valid = [w for w in words if group["distinct"][words[w]]["valid"]]
        for a,b in combinations(valid, 2):
            obj = Pair(g,a,b)
            if obj.sign < 0:
                obj = Pair(g,b,a)
            item = dict(A=words[obj.a], B=words[obj.b], nominal_sign=obj.sign,
                        exclusive_per_word=len(obj.exclusive[0]), shared=len(obj.shared))
            if obj.sign:
                item["quality"] = {m:obj.quality_radius(m) for m in ("same","split","R","S")}
                item["budget_unsafe"] = first_true(50000, lambda k: max(obj.ceiling(k)) > g.B)
                item["fee"] = [obj.fees(k) for k in (1,10)]
            group["pairs"].append(item)
        print(path.parent.name, g.n, len(words), len(valid), len(group["pairs"]))
        assert len(group["source"]) == 1  # never pool duplicate data as separate cases
    return out


if __name__ == "__main__":
    for fname, fn in [("fixed",fixtures), ("history",histories)]:
        (HERE / (fname+".json")).write_bytes((json.dumps(fn(), sort_keys=True,
                                              indent=1)+"\n").encode())
