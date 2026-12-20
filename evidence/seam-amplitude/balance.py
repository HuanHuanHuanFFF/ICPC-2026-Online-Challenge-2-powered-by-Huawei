"""Regrade the specified equal-split controls from their two changed input arcs."""
import argparse
import gzip
import hashlib
import json

from audit import MAX_B, difference, milli, points, show
from terrace import OUT, Physical, frozen, size


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    records = []
    for h in range(1, 5):
        blob = gzip.decompress((OUT/f"unequal-{h}.in.gz").read_bytes())
        g = Physical(h, blob)
        n = g.n
        special = [(0, 1), (n-2, n-1)]
        rows = [line.split() for line in blob.splitlines()]
        for i, j in special:
            assert rows[1+n+i][j] == b"0.001" and rows[1+2*n+i][j] == b"1"
            rows[1+n+i][j] = b"50"
            rows[1+2*n+i][j] = b"0.5"
        new = b"".join(b" ".join(row)+b"\n" for row in rows)
        target = OUT/f"split-{h}.in.gz"
        frozen(target, new, args.create)
        read_back = gzip.decompress(target.read_bytes()).splitlines()
        gain, risk = ([[milli(v, limit) for v in row.split()] for row in
                       read_back[1+c*n:1+(c+1)*n]] for c, limit in ((1, 100000), (2, 1000)))
        for i in range(n):
            for j in range(n):
                if (i, j) in special:
                    assert (gain[i][j], risk[i][j]) == (50000, 500)
                else:
                    assert (gain[i][j], risk[i][j]) == (g.g[i][j], g.r[i][j])
        def ref(t):
            return points(n, MAX_B, (n, (n-1-t)*100000, 1000*t))
        root, full, best = ref(1), ref(0), ref(2)
        visited = set()

        def check(mask):
            account, t, w, arcs = g.score(mask)
            raw = (account[0], sum(gain[i][j] for i, j in arcs), sum(risk[i][j] for i, j in arcs))
            assert raw == (n, 100000*(n-1-t)-50000*w, 1000*t+500*w)
            val = points(n, MAX_B, raw)
            visited.add(mask)
            if mask not in (0, g.full):
                assert val == best or val[1] < best[0]
                assert val[1] < root[0]
            for j in range(1, h+1):
                assert (t+w <= 2*j) == (2*t+w <= 4*j)
            return val

        assert check(0) == root and check(g.full) == full
        assert check(g.full ^ 1) == best
        if h <= 2:
            for m in range(2**size(h)):
                check(m)
        for b in range(1, h+1):
            vals = [check(m) for m in g.route(b)]
            assert min(vals) == ref(2*b)
        rise = difference(full, root)
        drop = difference(root, best)
        if h == 4:
            assert 5*min(rise[0], drop[0]) > 3
        records.append({"h": h, "raw_sha256": hashlib.sha256(new).hexdigest(),
                        "distinct_graded": len(visited), "old": show(root), "new": show(full),
                        "highest_proper": show(best), "rise": show(rise), "drop": show(drop),
                        "sum": show(difference(full, best)), "deepest_drop": show(difference(root, ref(2*h)))})
    out = (json.dumps(records, indent=2)+"\n").encode("ascii")
    frozen(OUT/"split.json", out, args.create)
    print("split sha256", hashlib.sha256(out).hexdigest())
    print(records[-1])


if __name__ == "__main__":
    main()
