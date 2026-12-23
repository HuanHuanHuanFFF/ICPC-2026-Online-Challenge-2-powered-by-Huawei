"""Check the prescribed whole-order upper witness and the boundary identity."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import argparse
import gzip
import json

from ray import Input

HERE = Path(__file__).resolve().parent


def bridge_counts(h, m, mask):
    """The measured prefix as one boundary path, plus signed sibling terms."""
    N = 2**h
    corrections = []
    parents = []
    trans = 0
    def bit(t):
        return mask >> t & 1
    def full(p, height, old):
        nonlocal trans
        if bit(p) != old:
            trans += 1
            corrections.append((bit(p)-old, height))
        if not height:
            return bit(p)
        return full(p+1, height-1, bit(p))+full(p+2**height, height-1, bit(p))
    p = 0
    got = 0
    for d in range(h, 0, -1):
        parents.append(bit(p))
        if m >> (d-1) & 1:
            got += full(p+1, d-1, bit(p))
            p += 2**d
        else:
            p += 1
    base = sum(v*(m >> (h-1-i) & 1)*(1 << (h-1-i)) for i, v in enumerate(parents))
    assert got == base + sum(sign*2**level for sign, level in corrections)
    assert len(corrections) == trans
    def leaf_ids(k, root):
        return ([root] if not k else leaf_ids(k-1, root+1)+leaf_ids(k-1, root+(1 << k)))
    assert got == sum(bit(i) for i in leaf_ids(h, 0)[:m])
    return got


def witness(filename, N, m, removed):
    data = gzip.decompress((HERE/filename).read_bytes())
    g = Input(data, N, m, removed)
    # Group consecutive preorder labels by their leftmost leaf.
    def groups(start, stop):
        result, pending = [], []
        for i in range(start, stop):
            pending.append(i)
            a, b = g.pairs[i]
            if b == a+1:
                result.append(pending)
                pending = []
        assert not pending
        return result
    x = groups(0, 2*N-1)
    y = groups(2*N-1, g.k)
    assert len(x) == N and len(y) == N-removed//2
    assert all(g.flags[t[-1]] == "X" for t in x)
    assert all(g.flags[t[-1]] == "Y" for t in y[:m])
    assert all(t[-1] not in g.flags for t in y[m:])
    order = []
    prev = spare = 0
    for a in range(1, N+1):
        b = (m*a+N-1)//N
        c = ((len(y)-m)*a+N-1)//N
        for s in y[prev:b]+y[m+spare:m+c]+[x[a-1]]:
            order.extend(s)
        prev, spare = b, c
    assert sorted(order) == list(range(g.k))
    mask = 0
    peak = F(0)
    middle = []
    max_bad = 0
    max_lag = 0
    for j, label in enumerate(order, 1):
        mask |= 1 << label
        acc = g.direct(mask)
        assert acc["legal"]
        a, b, t = acc["X_count"], acc["Y_count"], acc["bad_arcs"]
        assert 0 <= m*a <= N*b <= m*a+2*N
        loss = t+max(F(N*j, g.k)-a, b-F(m*j, g.k))
        peak = max(peak, loss)
        max_bad = max(max_bad, t)
        max_lag = max(max_lag, abs(F(j, g.k)-F(a, N)))
        if g.k <= 3*j <= 2*g.k:
            middle.append(loss)
    return dict(n=g.n, k=g.k, sequence=order, max_T=max_bad,
                peak_loss=str(peak), middle_min=str(min(middle)),
                middle_count=len(middle), maximum_progress_drift=str(max_lag))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    tested = 0
    for h in range(1, 4):
        N = 2**h
        for m in range(N//2, N):
            for mask in range(2**(2*N-1)):
                bridge_counts(h, m, mask)
                tested += 1
    rec = dict(exact_path_checks=tested, native=[
        witness("ray-500.in.gz", 64, 47, 4),
        witness("ray-252.in.gz", 32, 23, 0),
    ])
    data = (json.dumps(rec, indent=2)+"\n").encode()
    file = HERE/"ray_route.json"
    if args.create and not file.exists():
        with file.open("xb") as output:
            output.write(data)
    assert file.read_bytes() == data
    print(tested, sha256(data).hexdigest())
    for item in rec["native"]:
        print({k: v for k, v in item.items() if k != "sequence"})


if __name__ == "__main__":
    main()
