"""Offline V44.3 measurements on frozen development inputs. No network or model calls."""
import argparse
import csv
import hashlib
import json
import math
from pathlib import Path
import subprocess as sp
import time
from concurrent.futures import ThreadPoolExecutor

BASE = "CF2291A-EvoX-Relay55-Astra-V44.3.cpp"
EXPECTED = "94652e2183710c6650b06a783d46b5c0b76f142799c4974d4f1c2d0e23d4d679"
CASES = ("wide", "fixed", "chains", "tight")
FIRST = (172944199, 76312013)


def sha(file):
    return hashlib.sha256(file.read_bytes()).hexdigest()


def prepare(cp, build, target):
    target.mkdir(exist_ok=False)
    files = [cp / "solvers" / BASE, cp / "experiments/reference15/longrun.py",
             cp / "experiments/evo15/inputs.csv", build / "score.exe", build / "sample1.in"]
    files += [build / f"bench0-{case}.in" for case in CASES]
    for path in files:
        (target / path.name).write_bytes(path.read_bytes())


def instrument(original):
    changes = [
        ("int main() {", """int main(int argc,char** argv) {
    if(argc!=3) return 2;
    const double budgetSeconds=atof(argv[1]);
    seed=strtoul(argv[2],nullptr,10);
    if(!(budgetSeconds>0 && budgetSeconds<=3600) || !seed) return 2;"""),
        ("double end=min(TIME_LIMIT,.55+.046*n);", "double end=budgetSeconds;"),
        ("static int stamp,blocked[N];", "static unsigned stamp,blocked[N];"),
        ("void keep(const Route& t) {", r"""
// All records are printed only on strict improvement. Include enough data for independent replay.
unsigned long long treeCalls=0;
int origin=0; // 0: construction, 1: early, 2: middle, 3: burst, 4: recombination, 5: paired insert
void capture(const Route& t) {
    char row[4096],*p=row;
    auto put=[&](auto value){p=to_chars(p,row+sizeof(row),value).ptr;*p++=' ';};
    put(ll(seconds()*1e6));put(treeCalls);put(origin);put(t.c);put(t.g);put(t.e);
    for(int i=1;i<=n;i++)put(t.a[i]);
    p[-1]='\n';fwrite(row,1,p-row,stderr);
}
void keep(const Route& t) {"""),
        ("best=t,record=t.value();", "{best=t;record=t.value();capture(t);}"),
        ("bool did=(!hot && !pick(9))?joinPair(h):tree(h,depth);",
         """bool pairMove=!hot && !pick(9);
            origin=pairMove?5:hot?1:burst?3:2;
            if(!pairMove)++treeCalls;
            bool did=pairMove?joinPair(h):tree(h,depth);"""),
        ("Ideal::blend(end);", "{origin=4;Ideal::blend(end);}"),
        ("Route& ans=record<0 || !legal(best)?cheap:best;",
         r'''fprintf(stderr,"END %.9f %llu\n",seconds(),treeCalls);
    Route& ans=record<0 || !legal(best)?cheap:best;''')
    ]
    for old, new in changes:
        if original.count(old) != 1:
            raise ValueError(old)
        original = original.replace(old, new)
    return original


def execute(paths, jobs, extra):
    root = Path.cwd()
    source = paths / BASE
    if sha(source) != EXPECTED:
        raise ValueError("unexpected V44.3")
    with (paths/"inputs.csv").open(encoding="utf-8-sig") as f:
        expected = {r["file"]: r["sha256"] for r in csv.DictReader(f)}
    names = ["score.exe", *(f"bench0-{case}.in" for case in CASES)]
    if any(sha(paths/name) != expected[name] for name in names):
        raise ValueError("input or scorer changed")
    variant = root/"probe.cpp"
    with variant.open("x", encoding="utf8", newline="\n") as f:
        f.write(instrument(source.read_text(encoding="utf8")))
    exe = root/"probe.exe"
    scorer = paths/"score.exe"
    flags = ["-O2", "-std=gnu++23"]
    low = getattr(sp, "BELOW_NORMAL_PRIORITY_CLASS", 0)
    sp.run(["g++", *flags, variant, "-o", exe], check=True, timeout=120, creationflags=low)
    manifest = dict(solver=BASE, sha256=EXPECTED, probe=sha(variant), binary=sha(exe),
                    compiler=sp.check_output(["g++","-dumpfullversion"],text=True).strip(),
                    flags=flags, inputs={k:expected[k] for k in names}, jobs=jobs, extra=extra)
    (root/"run.json").write_text(json.dumps(manifest, indent=2))

    def run(case, group, index, seconds):
        seed = FIRST[group] if index == 0 else FIRST[group] + 100003 * index
        stem = f"{case}-{group}-{index}-{seconds}"
        inp = paths / ("sample1.in" if case == "sample" else f"bench0-{case}.in")
        out = root/(stem+".out")
        trace = root/(stem+".log")
        with inp.open("rb") as data, out.open("xb") as dst, trace.open("xb") as log:
            start = time.perf_counter()
            sp.run([exe, str(seconds), str(seed)], stdin=data, stdout=dst, stderr=log,
                   timeout=seconds+18, check=True, creationflags=low)
            wall = time.perf_counter()-start
        raw = sp.check_output([scorer, inp, out], text=True, timeout=15)
        score = float(raw.split()[-1])
        lines = trace.read_text().splitlines()
        tag, elapsed, trees = lines[-1].split()
        if tag!="END" or not math.isfinite(score) or "valid: yes" not in raw:
            raise ValueError((stem, raw))
        if case != "sample" and not seconds-.01 <= float(elapsed) <= seconds+3:
            raise ValueError((stem, elapsed))
        if lines[-2].split()[6:] != out.read_text().split():
            raise ValueError(stem+" final permutation mismatch")
        row = dict(case=case, group=group, restart=index, seed=seed, budget=seconds,
                   elapsed=float(elapsed), wall=round(wall,4), trees=int(trees),
                   records=len(lines)-1, score=score, output=sha(out), trace=sha(trace))
        (root/(stem+".json")).write_text(json.dumps(row))
        print(stem, round(score,6), round(wall,3), flush=True)
        return row

    if abs(run("sample",0,0,1)["score"] - 14.07148593548) > 1e-7:
        raise RuntimeError("sample check failed")
    # One process per case/seed. Each time allocation restarts the complete solver.
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        for budget,rep in [(5,0),(50,0),(500,0)]+[(5,i) for i in range(1,extra+1)]:
            pending = [pool.submit(run,case,g,rep,budget) for case in CASES for g in range(2)]
            for task in pending:
                task.result()
    print("finished", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("inputs",type=Path,help="Prepared folder with solver, inputs, inputs.csv and scorer")
    parser.add_argument("--jobs",type=int,choices=range(1,9),default=8)
    parser.add_argument("--extra",type=int,choices=range(10),default=9)
    args = parser.parse_args()
    execute(args.inputs.resolve(),args.jobs,args.extra)
