"""Use the repository's independent CF input reader and permutation scorer."""
from hashlib import sha256
from itertools import product
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parents[2]/"structural-discovery"/"scripts"))
from judge import Instance


def one(entry):
    d, k = entry["d"], entry["k"]
    raw = gzip.decompress((ROOT/f"d{d}.in.gz").read_bytes())
    assert sha256(raw).hexdigest() == entry["raw_sha256"]
    with TemporaryDirectory(dir=ROOT) as tmp:
        path = Path(tmp)/"sample.in"
        path.write_bytes(raw)
        inst = Instance(path)
    starts = [j for j, w in enumerate(inst.windows) if w == (j+1, j+2)]
    assert len(starts) == k and not inst.edges and inst.n == entry["tasks"]
    q, c0, r0 = entry["base"]
    assert q == r0 == 0
    steps = entry["gain_milli_fee_risk_milli"]
    m = k-1-2*d

    def audit(x, y, z, e):
        perm = list(range(1, inst.n+1))
        flip = [x]+[0]*y+[1]*(d-y)+[0]*z+[1]*(d-z)+[1]*e+[0]*(m-e)
        assert len(flip) == k
        for j, bit in zip(starts, flip):
            if bit:
                perm[j], perm[j+1] = perm[j+1], perm[j]
        res = inst.judge(" ".join(map(str, perm)).encode())
        assert res["valid"]
        expected = [a+sum(b*w[j] for b, w in zip((x, y, z, e), steps))
                    for j, a in enumerate((inst.Q, c0, r0))]
        actual = [res["quality_milli"], res["cost"], res["risk_milli"]]
        assert expected == actual
        return res["score"]

    threshold = audit(0, d, d, 0)
    checked = 0
    shell = []
    for x, missing_b, missing_i in product(range(2), range(d+1), range(d+1)):
        for e in range(d+3-x-missing_b-missing_i):
            if x+missing_b+missing_i+e == 0:
                continue
            score = audit(x, d-missing_b, d-missing_i, e)
            checked += 1
            if score >= threshold:
                shell.append([x, missing_b, missing_i, e])
                assert x+missing_b+missing_i+e == d+2
    assert shell == entry["shell"]
    for j, pair in enumerate(entry["route_intervals"]):
        b, i = (0, j) if j < d else (1, d-2)
        for e in range(pair[0], pair[1]+1):
            assert audit(1, b, i, e) > threshold
            checked += 1
    base = 0
    for g in (1, 2):
        base += d*steps[g][0]
    assert inst.Q + base > 0 and audit(1, 0, d, 0) < threshold < audit(1, 0, d, 1)
    return dict(d=d, k=k, scored_permutations=checked+3,
                threshold_1e10=round(threshold*10**10), nearest_layer_types=len(shell))


if __name__ == "__main__":
    summary = json.loads((ROOT/"four.json").read_text(encoding="utf-8-sig"))
    print(json.dumps([one(entry) for entry in summary["physical"]], indent=2))
