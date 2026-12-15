"""Offline CF2291A slot experiment. Run from the repository root, python -B."""
from pathlib import Path
import ctypes as ct
import csv
import os
import random
import subprocess as sp
import sys
import time

HERE = Path("research/experiments/slot13")
OUT = Path("build/cf2291/slot13")
OUT.mkdir(exist_ok=True)
for key in ("TMPDIR", "TMP", "TEMP"):
    os.environ[key] = str(OUT.resolve())
if os.name == "nt":
    proc = ct.windll.kernel32
    allowed, system = ct.c_size_t(), ct.c_size_t()
    if not proc.GetProcessAffinityMask(ct.c_void_p(-1), ct.byref(allowed), ct.byref(system)):
        raise OSError("affinity")
    bit = ct.c_size_t(1 << (allowed.value.bit_length() - 1))
    if not proc.SetProcessAffinityMask(ct.c_void_p(-1), bit):
        raise OSError("affinity")
else:
    os.sched_setaffinity(0, {max(os.sched_getaffinity(0))})


def compile_cpp(src, exe, *flags):
    sp.run(["g++", "-std=c++23", "-O2", "-Wall", *flags, src, "-o", OUT / (exe + ".exe")],
           check=True)


def write_case(name, params, gain, risk, deps, windows, budget=10**15, start=1):
    with (OUT / (name + ".in")).open("w", encoding="ascii") as stream:
        print(len(params), start, budget, file=stream)
        for row in params:
            print(*row, file=stream)
        for matrix in (gain, risk):
            for row in matrix:
                print(*row, file=stream)
        print(len(deps), file=stream)
        for row in deps + windows:
            print(*row, file=stream)


def trap(name, k=60, stride=2, noisy=False):
    n, m = 500, 3*k
    free = list(range(2, 2 + stride*m, stride))
    anchor = {p: i for i, p in enumerate(sorted(set(range(1, n+1)) - set(free)), m)}
    w = [[0]*n for _ in range(n)]
    for i in range(k):
        a, b, c = i, k+i, 2*k+i
        for j in range(k):
            w[anchor[free[a]-1]][k+j] = 100
            w[anchor[free[a]-1]][2*k+j] = 100
            w[j][anchor[free[c]+1]] = 100
            w[2*k+j][anchor[free[c]+1]] = 100
        w[anchor[free[a]-1]][a], w[anchor[free[a]-1]][b] = 100, 99
        w[a][anchor[free[a]+1]], w[b][anchor[free[a]+1]] = 55, 100
        for j in (b, c):
            w[anchor[free[b]-1]][j] = 100
        for j in (a, b, c):
            w[j][anchor[free[b]+1]] = 100
        w[anchor[free[c]-1]][a], w[anchor[free[c]-1]][c] = 100, 55
        w[a][anchor[free[c]+1]] = 99
    rand = random.Random(1313)
    gain = [[round(.801*v, 3) for v in row] for row in w]
    risk = [[rand.randrange(1001)/1000 if noisy else .01*v for v in row] for row in w]
    wins = [(free[0], free[-1])]*m + [(p, p) for p in anchor]
    write_case(name, [(.16, 0, 1, 1)]*n, gain, risk, [], wins)
    if name == "trap":
        for label, tasks in (("ABC", range(m)), ("BCA", [*range(k, m), *range(k)])):
            a = dict(anchor)
            a.update(zip(free, tasks))
            (OUT / (label+".out")).write_text(" ".join(str(a[p]+1) for p in sorted(a)))


def random_case(seed, name, period, width, chains=0, budget_factor=1.001, irregular=False):
    n = 500
    rand = random.Random(seed)
    pos = [i for i in range(2, n) if (i-2) % period < width]
    if irregular:
        pos = sorted(rand.sample(range(1, n+1), len(pos)))
    wins = [(1, n) if i in pos else (i, i) for i in range(1, n+1)]
    deps = list(zip(pos, pos[chains:])) if chains else []
    params = [(rand.randrange(101), rand.randrange(50001), rand.randrange(1,10001),
               rand.randrange(1,10001)) for i in range(n)]
    context, cost = 10000, 0
    for _, o, p, q in params:
        cost += context*p + o*q
        context += o
    gain = [[rand.randrange(101) for _ in range(n)] for _ in range(n)]
    risk = [[rand.randrange(1001)/1000 for _ in range(n)] for _ in range(n)]
    write_case(name, params, gain, risk, deps, wins, int(cost*budget_factor), 10000)


def generate():
    trap("trap")
    trap("short", k=30)
    trap("stride", k=40, stride=4)
    trap("noise", noisy=True)
    random_case(87, "iso", 3, 1)
    random_case(176, "iso2", 5, 1)
    random_case(188, "pair", 6, 2)
    random_case(316, "irreg", 3, 1, irregular=True)
    random_case(401, "dag", 3, 1, chains=13)
    random_case(505, "dag2", 5, 2, chains=6, irregular=True)
    random_case(601, "bind", 3, 1, budget_factor=.93)


def sources():
    yield from sorted(OUT.glob("*.in"), key=lambda x: (x.name != "trap.in", x.name))
    yield from sorted(OUT.parent.glob("bench[01]-*.in"))


def score(inp, ans):
    result = sp.run([OUT.parent / "score.exe", inp, ans], capture_output=True, text=True)
    assert result.returncode in (0, 1), result.stderr
    return dict(row.split(": ", 1) for row in result.stdout.splitlines())


def run(tag, inp, *args, parsed=None):
    ans = OUT / f"{inp.stem}.{tag}.out"
    with inp.open("rb") as fin, ans.open("wb") as fout:
        t = time.perf_counter()
        p = sp.run([OUT / (tag.split("-")[0]+".exe"), *args], stdin=fin, stdout=fout,
                   stderr=sp.PIPE, timeout=15, check=True)
        t = time.perf_counter() - t
    values = parsed.score(ans) if parsed else score(inp, ans)
    row = [inp.stem, tag, round(t*1000, 2), values["valid"], values["points"],
           values.get("cost"), values.get("gain"), values.get("risk"),
           p.stderr.decode("ascii").strip()]
    print(*row, flush=True)
    return row


def writer(name):
    w = csv.writer((OUT / (name + ".csv")).open("w", newline="", encoding="ascii"))
    w.writerow(["case", "tag", "ms", "valid", "points", "cost", "gain", "risk", "diag"])
    return w


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "baseline":
        compile_cpp(Path("research/solvers/CF2291A-Legacy-Start-Unknown-V5.cpp"), "v5")
        generate()
        for label in ("ABC", "BCA"):
            print(label, score(OUT / "trap.in", OUT / (label+".out")))
        w = writer("baseline")
        for src in sources():
            w.writerow(run("v5", src))
    if mode == "post":
        from measure import Instance
        cached={}
        if len(sys.argv)>2 and sys.argv[2]=="resume":
            raw=(OUT / "post.log").read_bytes()
            for row in raw.decode("utf16" if raw.startswith(b"\xff\xfe") else "utf8").splitlines():
                fields=row.split()
                if len(fields)>=12 and fields[3]=="yes":
                    cached[fields[0],fields[1]]=(fields[2],fields[4]," ".join(fields[10:]))
        else:
            compile_cpp(HERE / "post.cpp", "post", "-Wno-return-type")
        w = writer("post")
        for i, src in enumerate(sources()):
            parsed=Instance(src)
            modes = ["blind", "structure", "once", "live", "unit", "full"]
            modes = modes[i % 6:] + modes[:i % 6]
            for pick in modes:
                tag="post-"+pick
                ans=OUT / f"{src.stem}.{tag}.out"
                if cached and ans.exists() and ans.stat().st_size:
                    check=parsed.score(ans)
                    ms,points,diag=cached.get((src.stem,tag),(0,check["points"],""))
                    assert check["points"]==points
                    w.writerow([src.stem,tag,ms,"yes",points,check["cost"],check["gain"],check["risk"],diag])
                else:
                    w.writerow(run(tag, src, OUT / (src.stem+".v5.out"), pick,
                                   "100" if pick=="once" else "45",
                                   "1" if pick=="once" else "4096",parsed=parsed))
    if mode == "audit":
        compile_cpp(HERE / "audit.cpp", "audit", "-Wno-return-type")
        sp.run([OUT / "audit.exe"],check=True)
