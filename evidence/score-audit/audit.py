"""Regenerate the fixed-instance score audit from the repository root."""

from __future__ import annotations

import hashlib
import os
import re
import subprocess
from decimal import Decimal as D, localcontext
from fractions import Fraction
from itertools import permutations
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EVIDENCE = Path("evidence/score-audit")
BUILD = Path("build/score-audit")
BASE = Path("solvers/search-dynamics/caravan-quay/CaravanQuayGale.cpp")
EXPECTED = "c441cbc2fc8ef93c38d7b291cf892f8c7edbce3826a7ca02626088c7ee0c2d43"
COMPILER = os.environ.get("CXX", "g++")
EXECUTABLE = BUILD / ("audit.exe" if os.name == "nt" else "audit")


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def compile_gale() -> None:
    assert sha(BASE) == EXPECTED, "baseline file changed"
    macros = re.findall(r"^#define (\w+)", BASE.read_text(encoding="ascii"), re.M)
    header = (
        "#define main original_entry\n"
        f'#include "../../{BASE.as_posix()}"\n'
        "#undef main\n" + "".join(f"#undef {name}\n" for name in macros)
    )
    (BUILD / "gale.hpp").write_text(header, encoding="ascii", newline="\n")
    # Renaming the C++ entry removes its implicit zero return. It is never called.
    subprocess.run(
        [
            COMPILER, "-std=c++23", "-O2", "-Wno-return-type",
            f"-I{BUILD.as_posix()}", EVIDENCE / "audit.cpp", "-o", EXECUTABLE,
        ],
        check=True,
    )


def large(size: int, family: str) -> Path:
    """Deterministic stress data. Every family admits the identity ordering."""
    full = family == "max"
    edges = 5000 if family == "dense" else 0
    l0 = 200000 if full else 999
    tasks = []
    total = 0
    tokens = l0
    for i in range(size):
        row = ("100.000", 50000, 10000, 10000) if full else (
            ("000", "001.2", "99.999", "13.07", "100")[i % 5],
            (0, 50000, 12345, 1)[i % 4],
            (10000, 1, 555, 829)[i % 4],
            1 + (313 * i) % 10000,
        )
        tasks.append(" ".join(map(str, row)))
        total += row[2] * tokens + row[1] * row[3]
        tokens += row[1]
    path = BUILD / f"{family}-{size}.in"
    with path.open("w", encoding="ascii", newline="\n") as f:
        f.write(f"{size}\t{l0}   {total if family != 'wide' else 10**15}\r\n")
        f.write("\t".join(tasks) + "\n")
        for values in (
            ("100.000",) if full else ("0", "99.9", "1.12", "8.063", "100.000"),
            ("1.000",) if full else ("0", "0.1", "0.19", "0.763", "1.000", "0.999"),
        ):
            for i in range(size):
                f.write(("  " if i % 2 else "\t").join(
                    "0" if i == j else values[(3 * i + 7 * j + i * j) % len(values)]
                    for j in range(size)
                ) + ("\r\n" if i % 3 else "\t"))
        f.write(f"{edges}\n")
        # Acyclic, distinct pairs, with many transitive edges.
        remaining = edges
        for gap in range(1, size):
            if not remaining:
                break
            for i in range(1, min(size - gap, remaining) + 1):
                f.write(f"{i} {i+gap}\n")
                remaining -= 1
        assert not remaining
        for i in range(1, size + 1):
            if family == "dense":
                f.write(f"{max(1, i-37)} {min(size, i+41)}\n")
            else:
                f.write(f"1 {size}\n")
    return path


def certify_rounding(q: D, upper: D, cost: int, budget: int, risk: D, value: D) -> None:
    """Consecutive alternating Taylor sums bound exp(-x) for 0 <= x <= 2."""
    x = Fraction(cost, budget) + Fraction(risk) / 500
    assert 0 <= x <= 2
    scale = 100 * (Fraction(q) / Fraction(upper) if upper else 1)
    term = high = Fraction(1)
    for j in range(1, 31):
        term *= -x/j
        high += term
    low = high - term*x/31
    rounded = Fraction(f"{value:.10f}")
    # Require the entire enclosure to lie strictly inside one rounding cell.
    half = Fraction(1, 2*10**10)
    assert rounded-half < low*scale <= high*scale < rounded+half


def original_formula(path: Path, output: str) -> list[str]:
    """Tiny witness check, directly in original units and independent of C++."""
    items = iter(path.read_text(encoding="ascii").split())
    n, l0, budget = (int(next(items)) for _ in range(3))
    agents = [(D(next(items)), *[int(next(items)) for _ in range(3)]) for _ in range(n)]
    gain, risk = [[[D(next(items)) for _ in range(n)] for _ in range(n)] for _ in range(2)]
    dag = [(int(next(items))-1, int(next(items))-1) for _ in range(int(next(items)))]
    window = [(int(next(items)), int(next(items))) for _ in range(n)]
    assert next(items, None) is None
    q = sum(agent[0] for agent in agents)
    upper = q + 100 * (n-1)
    lines = []
    values = []
    rows = {}
    observed = [line for line in output.splitlines() if line.startswith("start=")]
    with localcontext() as ctx:
        ctx.prec = 75
        for index, order in enumerate(permutations(range(n))):
            word = "".join(str(x+1) for x in order)
            tokens, cost = l0, 0
            for x in order:
                _, o, p, out = agents[x]
                cost += p*tokens + out*o
                tokens += o
            g = q + sum(gain[x][y] for x, y in zip(order, order[1:]))
            r = sum(risk[x][y] for x, y in zip(order, order[1:]))
            valid = (
                sorted(order) == list(range(n)) and cost <= budget
                and all(order.index(x) < order.index(y) for x,y in dag)
                and all(window[x][0] <= t <= window[x][1] for t,x in enumerate(order, 1))
            )
            value = D(0)
            if valid:
                quality = g / upper if upper else D(1)
                value = 100 * quality * (-D(cost)/budget).exp() * (-D("0.002")*r).exp()
                certify_rounding(g, upper, cost, budget, r, value)
            fields = dict(x.split("=") for x in observed[index].split())
            assert fields["order"] == word
            assert (int(fields["C"]), int(fields["g"]), int(fields["e"]), int(fields["valid"])) == (
                cost, int(1000*g), int(1000*r), int(valid),
            )
            values.append((float.fromhex(fields["value"]), value, int(fields["selected"])))
            lines.append(f"reference={word} points={value} recorded={value:.10f}")
            if valid:
                rows[word] = (g, r, cost, value)
    if path.stem == "linear":
        assert set(rows) == {"123", "132", "312"}
        g0, r0, c0, points = rows["123"]
        # Exact arithmetic on three fixed routes, not a solver invocation.
        linear = {}
        for word, (g, r, cost, value) in rows.items():
            linear[word] = Fraction(g-g0)/Fraction(g0) - Fraction(r-r0)/500 - Fraction(cost-c0,budget)
            lines.append(f"fixed={word} linear_delta={linear[word]} points_delta={value-points:.12f}")
        assert linear["312"] > linear["132"] > 0
        assert rows["132"][-1] > points > rows["312"][-1]
    if path.stem in ("inversion", "tie"):
        first, second = values
        assert first[1] < second[1] and f"{first[1]:.10f}" != f"{second[1]:.10f}"
        # libm may differ, retain the measured ordering on each platform.
        cmp = "tie" if first[0] == second[0] else "inversion" if first[0] > second[0] else "ordered"
        lines.append(f"measured_double={cmp} selected_start={second[2]}")
    return lines


def main() -> None:
    os.chdir(ROOT)
    BUILD.mkdir(parents=True, exist_ok=True)
    compile_gale()
    log = [
        subprocess.check_output([COMPILER, "-dumpfullversion"], text=True).strip(),
        subprocess.check_output([COMPILER, "-dumpmachine"], text=True).strip(),
    ]
    for p in (BASE, EVIDENCE/"audit.cpp", EVIDENCE/"audit.py", EVIDENCE/"PREDICTIONS.md"):
        log.append(f"sha256 {p.as_posix()} {sha(p)}")
    log.append(subprocess.check_output([EXECUTABLE], text=True).strip())
    tiny = BUILD / "tiny-stream.txt"
    log.append(f"sha256 {tiny.name} {sha(tiny)}")
    data = sorted(EVIDENCE.glob("*.in"))
    data += [large(n, "wide") for n in (31,32,33,63,64,65,500)]
    data += [large(500, "dense"), large(500, "max")]
    for p in data:
        log.append(f"sha256 {p.name} {sha(p)}")
        output = subprocess.check_output([EXECUTABLE, p], text=True).strip()
        log.append(output)
        if p.parent == EVIDENCE:
            log.extend(original_formula(p, output))
    log.append("integer_and_feasibility_checks=PASS tiny_rational_rounding_bounds=PASS")
    report = BUILD / "audit.txt"
    report.write_text("\n".join(log)+"\n", encoding="ascii", newline="\n")
    print(report, sha(report))


if __name__ == "__main__":
    main()
