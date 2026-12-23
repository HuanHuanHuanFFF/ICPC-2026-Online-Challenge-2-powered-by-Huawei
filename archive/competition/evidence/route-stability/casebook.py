"""Deterministic native inputs and fixed pairs. No route search."""
from pathlib import Path
import gzip
import hashlib
import json

HERE = Path(__file__).resolve().parent
book = {}


def emit(name, op, budget, pairs, risk_a, risk_b, relaxed=()):
    """Build a graph with uniform gain, assigning risk on one exposed edge per word."""
    n = len(op)
    fields = [f"{n} 1 {budget}"] + [f"50 {o} {p} 1" for o, p in op]
    words = list(pairs.values())
    a, b = words[0]
    edges = lambda w: set(zip(w, w[1:]))
    ea, eb = edges(a) - edges(b), edges(b) - edges(a)
    for u, v in words:
        assert edges(u) - edges(v) == ea and edges(v) - edges(u) == eb
    risks = {}
    for e, amt in [(ea, risk_a), (eb, risk_b)]:
        for ij in sorted(e):
            risks[ij] = min(amt, 1000)
            amt -= risks[ij]
        assert amt == 0
    for i in range(1, n + 1):
        fields.append(" ".join("50" if i != j else "0" for j in range(1, n + 1)))
    for i in range(1, n + 1):
        fields.append(" ".join(f"{risks[i, j] / 1000:.3f}" if (i, j) in risks else "0"
                               for j in range(1, n + 1)))
    # The same dag and windows for padded pairs. Pin only the final two filler tasks.
    pad = 2 if name == "matched500" else 0
    fields.extend(["1", "499 500"] if pad else ["0"])
    for i in range(1, n + 1):
        fields.append(f"1 {n-pad}" if i <= n - pad else f"{i} {i}")
    text = ("\n".join(fields) + "\n").encode("ascii")
    path = HERE / "fixtures" / (name + ".in.gz")
    path.parent.mkdir(exist_ok=True)
    path.write_bytes(gzip.compress(text, mtime=0))
    book[name] = dict(input_sha256=hashlib.sha256(text).hexdigest(), pairs=pairs,
                      vary_O_p=relaxed or ["all", "all"])


def hidden(n, boundary):
    # A = left X right [last], B = [last] right X left, order within each block fixed.
    inner = n if boundary else n - 2
    a = inner // 2
    b = inner - a
    left = [1]
    x = list(range(2, a + 2))
    if boundary:
        y = list(range(a + 2, n + 1))
        op = [(0, 2 * len(y))] + [(0, 2)] * (n - 1)
        budget = 250 * a * b
        emit(f"boundary{n}", op, budget, {"one-sided": (left+x+y, y+x+left)},
             0, 1000, [x, left+y])
    else:
        y = list(range(a + 2, n))
        last = [n]
        op = [(2, 2*b+2)] + [(2, 2)] * (a+b) + [(2*a+2, 2)]
        # -Delta C = 4(a^2 + 3ab + b^2 + a + b)
        debt = 4 * (a*a + 3*a*b + b*b + a + b)
        budget = 250 * (2 * debt - a*b)
        emit(f"hidden{n}", op, budget, {"two-sided": (left+x+y+last, last+y+x+left)},
             1000, 0, [x, y])


def twins(m):
    n = 2 * m
    op = [(3*m, 2*m)] + [(2, 2)] * m + [(2, 3)] * (m - 2) + [(4, 6)]
    l, w, h = [1], list(range(2, m + 2)), list(range(m + 2, n + 1))
    pair = {"full": (l+w+h, h+w+l)}
    emit(f"plus{n}", op, 10000*m*m, pair, 0, 1000)
    emit(f"minus{n}", [(p, o) for o, p in op], 10000*m*m, pair, 450, 550)


def matched(d, pad=0):
    # Reassign only interior members between blocks with the same displacement.
    n = 3 * d + pad
    suffix = list(range(3*d + 1, n + 1))

    def split(group, a):
        base = 1 + group*d
        pool = list(range(base+4, base+d))
        return ([base] + pool[:a-2] + [base+1], [base+2] + pool[a-2:] + [base+3])

    def pair(a):
        x1, x2 = split(0, a)
        u1, u2 = split(1, d-a)
        y1, y2 = split(2, a)
        return (x1+u1+y1+x2+u2+y2+suffix, y1+u1+x1+y2+u2+x2+suffix)

    emit(f"matched{n}", [(2, 2)] * n, 500*(9*d*d + 8*(d-2)),
         {"equal": pair(d//2), "skew": pair(2)}, 0, 1000)


if __name__ == "__main__":
    emit("clipped2", [(1,2),(0,2)], 2750, {"minimal": ([1,2],[2,1])}, 0, 1000)
    emit("interior3", [(6,4),(2,2),(4,6)], 31000, {"minimal": ([1,2,3],[3,2,1])}, 0, 1000)
    for n in (3, 500):
        hidden(n, True)
    for n in (4, 500):
        hidden(n, False)
        twins(n//2)
    matched(6)
    matched(166, 2)
    (HERE / "fixtures.json").write_bytes((json.dumps(book, sort_keys=True) + "\n").encode())
