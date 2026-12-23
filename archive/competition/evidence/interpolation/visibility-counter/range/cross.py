"""Verify the physical tables with an independent input reader and raw permutations."""
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
from collections import Counter
from itertools import product
import gzip
import json
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[2]/"structural-discovery"/"scripts"))
from judge import Instance


def verify(row):
    d, b, i, m = [row[name] for name in ("d", "b", "i", "m")]
    sizes = (1, b, i, m)
    raw = gzip.decompress((ROOT/row["source"]).read_bytes())
    assert sha256(raw).hexdigest() == row["input_sha256"]
    with TemporaryDirectory(dir=ROOT) as directory:
        path = Path(directory)/"table.in"
        path.write_bytes(raw)
        instance = Instance(path)
    n = instance.n
    assert 1 <= n == row["tasks"] <= 500 and instance.L == 1 and instance.B == row["budget"]
    assert instance.Q == row["q_milli"] and not instance.edges
    assert all(0 <= v <= 100000 and 0 <= o <= 50000 and 1 <= p <= 10000 and 1 <= q <= 10000
               for v, o, p, q in instance.items)
    starts = [j for j, w in enumerate(instance.windows) if w == (j+1, j+2)]
    assert len(starts) == sum(sizes) == row["k"]
    assert all(instance.windows[j+1] == instance.windows[j] for j in starts)
    assert all(q == (j+1, j+1) or j in starts or j-1 in starts for j, q in enumerate(instance.windows))
    assert all(y-x == row["spacing"] for x, y in zip(starts, starts[1:]))
    for tab, high in ((instance.R, 1000), (instance.S, 100000)):
        for j, value in enumerate(tab):
            if value:
                x, y = divmod(j, n)
                assert 0 < value <= high and abs(x-y) == 1 and min(x, y) in starts
    counter = Counter()

    def inspect(point, bits=None):
        if bits is None:
            bits = []
            for num, size in zip(point, sizes):
                bits += [1]*num + [0]*(size-num)
        assert len(bits) == len(starts)
        seq = list(range(1, n+1))
        for ix, (bit, start) in enumerate(zip(bits, starts)):
            if bit != int(1 <= ix <= b+i):
                seq[start], seq[start+1] = seq[start+1], seq[start]
        issued = " ".join(map(str, seq)).encode()
        result = instance.judge(issued)
        assert result["valid"]
        for key, meta, base in (("cost", "fee", row["base"]),
                                ("quality_milli", "milli_gain", instance.Q),
                                ("risk_milli", "milli_risk", 0)):
            assert result[key] == base+sum(u*v for u, v in zip(point, row[meta]))
        counter["raw_checks"] += 1
        return result["score"]

    v = (0, b, i, 0)
    threshold = inspect(v)
    assert inspect((1, 0, 0, m)) > threshold
    assert inspect((1, 0, i, 0)) < threshold < inspect((1, 0, i, 1))
    assert inspect((1, 1, i-2, 0)) > threshold
    inspect((0, 0, 0, 0))
    inspect(sizes)
    j = 0
    for g, num in enumerate(sizes):
        for _ in range(num):
            bits = [0]*len(starts)
            bits[j] = 1
            inspect(tuple(int(ix == g) for ix in range(4)), bits)
            j += 1
    for j, interval in enumerate(row["route"]):
        x, y = (0, j) if j < i else (1, i-2)
        for e in set(interval):
            assert inspect((1, x, y, e)) > threshold
    # For each pair of deficits through radius r-1, test both extreme O counts.
    for a, x, y in product(range(2), range(b+1), range(i+1)):
        t = b+1-a-x-y
        if t >= 0:
            for e in {0, t}:
                pt = (a, b-x, i-y, e)
                if pt != v:
                    assert inspect(pt) < threshold
                    counter["local_extremes"] += 1
    return dict(d=d, b=b, k=row["k"], **counter)


if __name__ == "__main__":
    all_rows = json.loads((ROOT/"cases.json").read_text(encoding="utf-8-sig"))
    assert {(t["d"], t["b"]) for t in all_rows} == {
        (d,b) for d in range(3, 9) for b in range(2, 2*d) if b != d
    }
    print(json.dumps([verify(t) for t in all_rows], indent=2))
