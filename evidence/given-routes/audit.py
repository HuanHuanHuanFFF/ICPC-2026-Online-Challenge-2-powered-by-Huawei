"""Independent checks and two prespecified endpoint decompositions. No optimisation."""
import argparse
import csv
import io
import runpy
from collections import Counter
from decimal import Decimal, localcontext
from pathlib import Path

from given_routes import panels, route_sha
from route_sources import STRUCT, require, verified

HERE = Path(__file__).resolve().parent


def check(case, label, reference):
    g, word = case.graph, case.routes[label]
    verdict = g.judge(word)
    ref = reference.judge(" ".join(map(str, word)))
    tag = (case.name, label)
    require(verdict.legal and ref["valid"], tag)
    require((verdict.C, g.B, g.Q + verdict.G, verdict.R) ==
            tuple(ref[k] for k in ("cost", "budget", "quality_milli", "risk_milli")), tag)
    err = abs(ref["score"] - float(verdict.score))
    require(err < 1e-12, tag)
    if case.reports:
        r = case.reports[label]
        expected = dict(legal=True, B=g.B, C=verdict.C, budget_slack=g.B - verdict.C,
                        Q_milli=g.Q, G_milli=verdict.G, R_milli=verdict.R,
                        score=format(verdict.score, ".24f"), order_sha256=route_sha(word))
        require(all(r[k] == v for k, v in expected.items()), tag)
    return verdict, err


def flips(g, a, b):
    # For each given pair, charge only the ordered pairs whose orientation actually changed.
    pos = [0] * (g.n + 1)
    for i, x in enumerate(b):
        pos[x] = i
    up = down = count = 0
    for i, x in enumerate(a):
        for y in a[i + 1:]:
            if pos[x] > pos[y]:
                d = g.O[y] * g.p[x] - g.O[x] * g.p[y]
                up += max(0, d)
                down += max(0, -d)
                count += 1
    return count, up, down


def pair(g, a, b, left, right):
    nflip, up, down = flips(g, a, b)
    require(up - down == right.C - left.C, "inversion accounting")
    with localcontext() as ctx:
        ctx.prec = 55
        t = ((Decimal(g.Q + right.G) / (g.Q + left.G)).ln(),
             Decimal(left.C - right.C) / g.B, Decimal(left.R - right.R) / 500000)
        delta = sum(t)
        require(abs(delta - (right.score / left.score).ln()) < Decimal("1e-50"), "log difference")
        sign = (delta > 0) - (delta < 0)
        require(sign or (left.C, left.G, left.R) == (right.C, right.G, right.R), "unresolved tie")
        parts = [format(x, ".20g") for x in t]
        ten_log = int(bool(sign) and sum(map(abs, t)) >= 10 * abs(delta))
        ten_fee = int(bool(sign) and up + down > 0 and up + down >= 10 * abs(up - down))
    return [sign, *parts, nflip, up, down, ten_log, ten_fee]


def audit(dataset, archive, record):
    judge = STRUCT / "scripts/judge.py"
    verified(judge.read_bytes(), "90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3")
    reference = runpy.run_path(str(judge))["Instance"]
    routes, pairs = io.StringIO(), io.StringIO()
    wr, wp = [csv.writer(f, delimiter="\t", lineterminator="\n") for f in (routes, pairs)]
    wr.writerow("case label word_sha C B Q_milli G_milli R_milli score".split())
    wp.writerow("case k arm direction log_quality minus_fee_ratio minus_risk_penalty flips fee_up fee_down ten_log ten_fee".split())
    cases = ["case\tn\tgraph_sha\trows\tunique\tnative_sha\tG_diag_fixes\tR_diag_fixes"]
    tally, maxerr = Counter(), 0
    for case in panels(dataset, archive=archive):
        native, (fix_g, fix_r) = case.native()
        g, ref = case.graph, reference(native.path)
        size = len(case.routes)
        cases.append(f"{case.name}\t{g.n}\t{case.sha256}\t{size}\t{len(set(case.routes.values()))}"
                     f"\t{native.sha256}\t{fix_g}\t{fix_r}")
        scores = {}
        for label, word in case.routes.items():
            score, err = check(case, label, ref)
            require(native.graph.judge(word) == score, f"zero diagonal changed {case.name}, {label}")
            scores[word] = score
            maxerr = max(maxerr, err)
            wr.writerow([case.name, label, route_sha(word), score.C, g.B,
                         g.Q, score.G, score.R, format(score.score, ".24f")])
        tally["routes"] += size
        for arm in ([4, 6] if dataset == "dev" else [4]):
            for k, left, right in case.pairs(arm):
                result = pair(g, left, right, scores[left], scores[right])
                group = str(arm) if dataset == "dev" else "rec"
                wp.writerow([case.name, k, group, *result])
                tally[group, result[0]] += 1
                tally[group, "ten_log"] += result[-2]
                tally[group, "ten_fee"] += result[-1]
    require(tally["routes"] == (432 if dataset == "dev" else 155), "route count")
    files = {"graphs": "\n".join(cases) + "\n", "routes": routes.getvalue(), "pairs": pairs.getvalue()}
    for suffix, content in files.items():
        dest = HERE / f"{dataset}-{suffix}.tsv"
        if record:
            dest.write_bytes(content.encode())
        else:
            require(dest.read_bytes() == content.encode(), f"reproduction mismatch: {dest.name}")
    print(dataset, dict(tally), "max float difference", maxerr)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("panel", choices=["dev", "probes", "all"])
    parser.add_argument("--archive", type=Path, help="location of the original CF2291A-probes.zip")
    parser.add_argument("--record", action="store_true", help="write reference TSVs instead of checking")
    args = parser.parse_args()
    for panel in (["dev", "probes"] if args.panel == "all" else [args.panel]):
        audit(panel, args.archive, args.record)
