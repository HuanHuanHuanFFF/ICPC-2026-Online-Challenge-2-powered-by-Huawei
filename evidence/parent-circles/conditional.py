"""Fixed-shape simulation of the old, specified two-reflection intermediate."""
from collections import Counter
from fractions import Fraction as F
from math import factorial, log, sqrt
from pathlib import Path
import json
import subprocess
import sys

from circles import single

ROOT = Path(__file__).resolve().parent
SEED, SIZE = 202612200808, 8192


def run(exe):
    history = json.loads((ROOT / "history.json").read_text(encoding="utf-8"))
    cases = history["transitions"]
    freq = Counter(tuple(r["lengths"]) for r in cases)
    values = sorted(freq)
    data = "".join(f"{j} {len(v)} {SEED+j} {SIZE} " + " ".join(map(str, v)) + "\n"
                   for j, v in enumerate(values))
    raw = subprocess.check_output([str(Path(exe).resolve())], input=data, text=True).splitlines()
    assert len(raw) == len(values)
    rows, hist = [], Counter()
    variance, width, observed_var = 0.0, 0.0, 0.0
    for i, v in enumerate(values):
        j, trials, ok, *count = map(int, raw[i].split())
        a, b = sum((m-1)//2 for m in v), sum(m//2 for m in v)
        exact = sum(v) <= 9
        if exact:
            assert trials == factorial(sum(v)-1) and F(ok, trials) == single(v)
        else:
            assert ok == SIZE
        assert i == j and sum(count) == ok and len(count) == a+1
        assert all((r+b)%2 == 0 or c == 0 for r, c in enumerate(count))
        z = count[0]/ok
        if not exact and b%2 == 0:
            variance += freq[v]**2 * z * (1-z)/(ok-1)
            width += freq[v]**2 / ok
        observed_var += freq[v] * z * (1-z)
        for k, val in enumerate(count, 1):
            hist[k] += freq[v] * val / ok
        rows.append({"shape": v, "multiplicity": freq[v], "exact": exact,
                     "seed": None if exact else SEED+i,
                     "trials": trials, "accepted": ok, "counts_from_one": count,
                     "endpoint_p": str(single(v)),
                     "conditional_single": str(F(count[0], ok)),
                     "unconditional_single": str(F(0) if b%2 else F(1, b+1)),
                     "invalid_independence": str(F(0) if b%2 else F(1, (a+1)*(b+1))/single(v))})
    assert abs(sum(hist.values()) - len(cases)) < 1e-9
    return {"summary": {
        "pairs": len(cases), "distinct_shapes": len(rows),
        "exact_shapes": sum(r["exact"] for r in rows),
        "exact_pairs": sum(r["multiplicity"] for r in rows if r["exact"]),
        "samples_per_nonexact_shape": SIZE,
        "trials": sum(r["trials"] for r in rows),
        "expected_middle_single": hist[1],
        "expected_middle_multiple": len(cases)-hist[1],
        "middle_single_sd_if_independent_estimated": sqrt(observed_var),
        "simulation_standard_error_estimated": sqrt(variance),
        "simulation_hoeffding_99_halfwidth": sqrt(log(200)*width/2),
        "expected_rings_hist": {j: hist[j] for j in sorted(hist) if hist[j]},
    }, "shapes": rows}


if __name__ == "__main__":
    print(json.dumps(run(sys.argv[1]), indent=2))
