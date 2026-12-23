"""Check the sharp leave-one-out variant and ten-place corollaries."""
from fractions import Fraction as F
from itertools import product
from math import comb
import argparse
import gzip
import hashlib
import json

from audit import (HOME, MAX_B, check_budget, difference, exp_minus, grade_raw,
                   orbit, points, read, rounded, show)


def move_first_output(blob):
    lines = blob.splitlines()
    n = int(lines[0].split()[0])
    assert lines[2] == b"0 1 1 1"
    lines[2] = b"0 0 1 1"
    assert lines[n-2] == b"0 0 1 1"
    lines[n-2] = b"0 1 1 1"
    return b"\n".join(lines)+b"\n"


def formula(n, base, one_extra):
    # Direct formula (1a). The highest proper grade uses base+1 if one_extra.
    full = tuple(100*x for x in exp_minus(F(base+2, MAX_B)))
    root = tuple(F(100*(n-3), n-1)*x for x in
                 exp_minus(F(base+int(one_extra), MAX_B)+F(1, 250)))
    return difference(full, root)


def evaluate(blob, k, rightmost):
    chart = read(blob)
    n, _, budget, *_ = chart
    assert n == 2*k
    base, slopes = check_budget(chart)
    charged = (k-2, k-1) if rightmost else (0, k-1)
    assert base == (n+4 if rightmost else 2*n)
    assert slopes == [int(i in charged) for i in range(k)]
    seen = set()
    table = {}

    def grade(bits):
        p, h = orbit(bits)
        f = sum(bits[i] for i in charged)
        raw = grade_raw(chart, bits)
        assert raw == (base+f, 100000*(n-3+p-h), 1000*(2-p+h))
        seen.add(bits)
        if raw not in table:
            table[raw] = points(n, budget, raw)
        return table[raw]

    # The same adjacent quadratic interpolation as the independent reader.
    root = grade((0,)*k)
    full = grade((1,)*k)
    assert full[0] > root[1]
    for length in (1, 2):
        for i in range(k-length+1):
            grade((0,)*i+(1,)*length+(0,)*(k-i-length))
    first = grade((1,)+(0,)*(k-1))
    if rightmost and k > 2:
        assert first == root
    else:
        assert first[1] < root[0]
    omitted = [grade((1,)*i+(0,)+(1,)*(k-1-i)) for i in range(k)]
    cutoff = omitted[-1]
    for val in omitted:
        assert val[1] < root[0]
        assert val == cutoff or val[1] < cutoff[0]
    if k <= 10:
        for bits in product((0, 1), repeat=k):
            val = grade(bits)
            if min(bits) != max(bits) and not rightmost:
                assert val == cutoff or val[1] < cutoff[0]
    if not rightmost:
        # Every proper class has an explicitly graded representative.
        multiplicity = 0
        for h in range(1, k):
            for start in (0, 1):
                val = grade(tuple(start ^ (min(h, i) & 1) for i in range(k)))
                assert val == cutoff or val[1] < cutoff[0]
                multiplicity += comb(k-1, h)
        assert multiplicity == 2**k-2
    assert difference(full, root) == formula(n, base, False)
    assert difference(full, cutoff) == formula(n, base, True)
    return {
        "k": k, "positive_slopes_1based": [i+1 for i in charged],
        "native_sha256": hashlib.sha256(blob).hexdigest(),
        "base_fee": base, "orders_graded": len(seen),
        "first_singleton_ties": first == root, "strict_omissions": len(omitted),
        "full_minus_base": show(difference(full, root)),
        "full_minus_best_omission": show(difference(full, cutoff)),
    }


def rounding_checks():
    # Compare the independently rounded endpoints to integer bounds.
    gain = formula(500, 1000, False)
    gap = formula(500, 1000, True)
    unit = F(1, 10**10)
    for interval in (gain, gap):
        assert 7984026645*unit < interval[0] <= interval[1] < 7984026646*unit
    for name, target in (("show", 7984026645), ("record", 7984026646)):
        chart = read(gzip.decompress((HOME/"cases"/f"{name}-250.in.gz").read_bytes()))
        def digits(bits):
            return rounded(points(500, MAX_B, grade_raw(chart, bits)), 10)
        base = digits((0,)*250)
        assert digits((1,)*250)-base == target
        assert digits((1,)+(0,)*249)-base == (-1 if name == "show" else 0)
    return {"true_gain": show(gain), "true_gap": show(gap),
            "strict_real_record_limit": "0.7984026646", "strict_record_limit": "0.7984026645"}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--create", action="store_true")
    args = parser.parse_args()
    assert __debug__
    folder = HOME/"extra"
    if args.create:
        folder.mkdir(exist_ok=True)
    report = {"record": rounding_checks(), "original": [], "rightmost": []}
    for k in (2, 3, 4, 10, 25, 250):
        original = gzip.decompress((HOME/"cases"/f"opt-{k}.in.gz").read_bytes())
        report["original"].append(evaluate(original, k, False))
        if k not in (2, 3, 10, 250):
            continue
        alternate = move_first_output(original)
        name = folder/f"rightmost-{k}.in.gz"
        if args.create and not name.exists():
            with name.open("xb") as stream:
                stream.write(gzip.compress(alternate, mtime=0))
        blob = gzip.decompress(name.read_bytes())
        assert blob == alternate
        report["rightmost"].append(evaluate(blob, k, True))
    frozen = (json.dumps(report, indent=2)+"\n").encode("ascii")
    name = folder/"summary.json"
    if args.create and not name.exists():
        with name.open("xb") as stream:
            stream.write(frozen)
    assert name.read_bytes() == frozen
    print("extension sha256", hashlib.sha256(frozen).hexdigest())
    print(report["record"])


if __name__ == "__main__":
    main()
