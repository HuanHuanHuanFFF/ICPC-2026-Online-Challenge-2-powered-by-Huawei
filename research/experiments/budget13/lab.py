"""Fixed-work paired trajectories; one process at a time, development inputs only."""
import argparse
import csv
import io
import os
import pathlib
import random
import subprocess

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parents[2]
DATA = ROOT / "build/cf2291"
OUT = DATA / "budget13"
V5 = ROOT / "research/solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"
V6 = ROOT / "research/solvers/CF2291A-Legacy-Start-Unknown-V6.cpp"


def compile_cpp(src, name):
    OUT.mkdir(parents=True, exist_ok=True)
    cpp = OUT / (name + ".cpp")
    cpp.write_text(src, encoding="utf-8")
    exe = cpp.with_suffix(".exe")
    subprocess.run(["g++", "-std=c++23", "-O3", "-DNDEBUG", cpp.name, "-o", exe.name],
                   check=True, cwd=OUT, env={**os.environ, "TMPDIR": str(OUT), "TMP": str(OUT), "TEMP": str(OUT)})
    return exe


def harness(native=False):
    # Pivot::run is replaced; otherwise reuse V6's kernel, including multiplier = 1 for A.
    source = V6.read_text(encoding="utf-8")
    source = source[:source.index("void optimizeRoute()")]
    source = source[:source.index("void run(double until, int phase")] + source[source.index("} // namespace pivot"):]
    h = "for (int it = 0; elapsed() < until; ++it) {"
    assert source.count(h) == 2
    source = source.replace(h, "for (int it = 0; it < until; ++it) {")
    # Extract the exact V5/V6 proposal mixture.
    v5 = V5.read_text(encoding="utf-8")
    step = v5[v5.index("        for (int i = 0; i < 256; ++i)"):]
    step = step[:step.index("\n    }\n}")]
    adapter = (HERE / "fixed.hpp").read_text(encoding="utf-8")
    if native:
        # Exercise the V5 implementation's scaled denominator, rather than the V6 kernel.
        from build import solver
        native_v5 = solver("Y")
        native_v5 = native_v5[:native_v5.index("void optimizeRoute()")]
        native_v5 = (native_v5[:native_v5.index("void run(double until, int phase")] +
                     native_v5[native_v5.index("} // namespace pivot"):])
        assert native_v5.count(h) == 2
        native_v5 = native_v5.replace(h, "for (int it = 0; it < until; ++it) {")
        source = (native_v5 + "\ndouble multiplierCost=1.;\nvector<Route> pool;\n" +
                  source[source.index("namespace forest {"):])
        adapter = adapter.replace("    readInput();", "    readInput(); softBudget=double(budget);")
        step = """        softBudget=budget/multiplierCost;
        if(penalty>0 && multiplierCost!=1.) penalty=.35;
""" + step
    return source + adapter.replace("// KERNEL", step)


def inputs(group):
    shapes = sorted(DATA.glob("bind[0-3]-*.in"))
    ordinary = sorted(DATA.glob("bench0-*.in"))
    return {"dev": shapes + ordinary, "bind": shapes, "ordinary": ordinary,
            **{str(k): [p for p in shapes if p.stem.endswith("-" + str(k))] for k in (20, 100, 300)}}[group]


def run():
    ap = argparse.ArgumentParser()
    ap.add_argument("tag", help="directory under build/cf2291/budget13")
    ap.add_argument("--group", default="bind")
    ap.add_argument("--filter", default="")
    ap.add_argument("--rounds", type=int, default=4096, help="batches of 256")
    ap.add_argument("--seeds", default="0")
    ap.add_argument("--modes", default="A,B,C,D,E,H")
    ap.add_argument("--circuits", type=int, default=400)
    ap.add_argument("--relink", type=int, default=600)
    ap.add_argument("--verify", default="", help="all or comma-separated modes")
    ap.add_argument("--exe", default="fixed")
    ap.add_argument("--native", action="store_true")
    ap.add_argument("--built", action="store_true")
    ap.add_argument("--resume", action="store_true", help="append only missing input-seed pairs after interruption")
    args = ap.parse_args()
    assert all(c.isalnum() or c in "_-" for c in args.tag + args.exe)
    exe = OUT / (args.exe + ".exe") if args.built else compile_cpp(harness(args.native), args.exe)
    folder = OUT / args.tag
    folder.mkdir(exist_ok=True)
    if not args.resume:
        (folder / "options.txt").write_text(repr(vars(args)), encoding="utf-8")
    cases = [x for x in inputs(args.group) if args.filter in x.stem]
    assert cases
    rng = random.Random(319)
    columns = None
    complete = set()
    if args.resume:
        with (folder / "log.csv").open(newline="") as old:
            rows = csv.DictReader(old)
            columns = rows.fieldnames
            for row in rows:
                assert int(row["rounds"]) == args.rounds
                complete.add((row["case"], row["seed"], row["mode"]))
    with (folder / "log.csv").open("a" if args.resume else "w", newline="") as log:
        if columns:
            writer = csv.DictWriter(log, fieldnames=columns)
        for seed in args.seeds.split(","):
            rng.shuffle(cases)
            for inp in cases:
                modes = args.modes.split(",")
                rng.shuffle(modes)
                modes.sort(key=lambda mode: "@" in mode)
                if all((inp.stem, seed, mode) in complete for mode in modes):
                    continue
                command = [exe, str(args.rounds), seed, str(args.circuits), str(args.relink), *modes]
                with inp.open("rb") as f:
                    result = subprocess.run(command, cwd=folder, stdin=f, stdout=subprocess.PIPE,
                                            text=True, check=True)
                scores = {}
                for row in csv.DictReader(io.StringIO(result.stdout)):
                    row["case"], row["seed"] = inp.stem, seed
                    mode = row["mode"]
                    if (inp.stem, seed, mode) in complete:
                        scores[mode] = float(row["P"])
                        continue
                    out = folder / (inp.stem + "-" + seed + "-" + mode + ".out")
                    out.write_text(row.pop("route") + "\n", encoding="ascii")
                    scores[mode] = float(row["P"])
                    row["verified"] = ""
                    if args.verify == "all" or mode in args.verify.split(","):
                        check = subprocess.check_output([DATA / "score.exe", inp, out], text=True)
                        assert "valid: yes" in check and abs(float(check.split()[-1]) - scores[mode]) < 1e-8
                        row["verified"] = check.split()[-1]
                    if columns is None:
                        columns = list(row)
                        writer = csv.DictWriter(log, fieldnames=columns)
                        writer.writeheader()
                    writer.writerow(row)
                assert len(scores) == len(modes)
                log.flush()
                print(inp.stem, seed, " ".join(f"{k}={v:.4f}" for k, v in sorted(scores.items())), flush=True)


if __name__ == "__main__":
    run()
