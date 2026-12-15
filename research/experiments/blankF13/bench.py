"""Offline runner. Always call one scorer/solver at a time. Paths relative to repo."""
import csv
from pathlib import Path
import subprocess
import sys
from time import perf_counter
from statistics import mean

base = Path("build/cf2291")
out = base / "blankF13"


def score(src, dst):
    r = subprocess.run([base/"score.exe", src, dst], capture_output=True, text=True, check=True)
    a = dict(s.split(": ", 1) for s in r.stdout.splitlines() if ": " in s)
    if a["valid"] != "yes":
        raise ValueError(r.stdout)
    return (float(a["points"]), int(a["cost"].split()[0]), float(a["gain"]), float(a["risk"]))


def profile(src, dst):
    it = iter(src.read_text().splitlines())
    n, l0, budget = map(int, next(it).split())
    data = [tuple(map(float,next(it).split())) for _ in range(n)]
    s = [list(map(float,next(it).split())) for _ in range(n)]
    r = [list(map(float,next(it).split())) for _ in range(n)]
    m = int(next(it))
    dag = [tuple(map(int,next(it).split())) for _ in range(m)]
    windows = [tuple(map(int,next(it).split())) for _ in range(n)]
    p = [int(j)-1 for j in dst.read_text().split()]
    pos = [p.index(i)+1 for i in range(n)]
    lo = [w[0] for w in windows]
    hi = [w[1] for w in windows]
    for a,b in dag:
        lo[b-1] = max(lo[b-1],pos[a-1]+1)
        hi[a-1] = min(hi[a-1],pos[b-1]-1)
    points, cost, gain, risk = score(src, dst)
    den = sum(z[0] for z in data)+gain
    value = [[s[i][j]-den*0.002*r[i][j] for j in range(n)] for i in range(n)]
    rank = [1+sum(value[a][j]>value[a][b] for j in range(n)) for a,b in zip(p,p[1:])]
    pstar = sorted(p,key=lambda i:data[i][1]/data[i][2])
    mincost=0
    for j in pstar:
        _,o,pr,q=data[j]
        mincost+=l0*pr+o*q
        l0+=o
    arc_gap=sum(max(value[a])-value[a][b] for a,b in zip(p,p[1:]))
    print("%-8s %3d %4d %6.2f %6.2f %5.1f %5.1f %5d %7.3f %6.2f %6.3f %6.3f %6.2f %6.2f %6.2f %6.2f" % (
        src.stem[7:], n,m,mean(b-a for a,b in windows),mean(b-a for a,b in zip(lo,hi)),
        100*sum(pos[i]==windows[i][0] for i in range(n))/n,100*sum(pos[i]==windows[i][1] for i in range(n))/n,
        den, points,100*(1-cost/budget),gain/(n-1),risk/(n-1),mean(rank),sorted(rank)[(n-1)*9//10],
        (cost-mincost)/budget*points,arc_gap/den*points))


def main(label="profile", seconds="1", exe="b", *args):
    mask = sys.argv[1].partition(":")[2].split(",") if len(sys.argv)>1 else [""]
    label = label.partition(":")[0]
    if label=="profile":
        print("ID         n    m    win   free    %l    %h   den  points   free%  avgG   avgR   rank    p90  gapC  gapA")
    else:
        d = out / label
        d.mkdir(exist_ok=True)
        f = (d/"run.csv").open("w", newline="")
        w = csv.writer(f)
        w.writerow("id start end delta wall dc dg dr moved maxdisp seams log".split())
    total = newtotal = 0.0
    wins = losses = 0
    for src in sorted(base.glob("bench0-*.in")):
        name = src.stem[7:]
        if mask[0] and name not in mask:
            continue
        seed = base/"core13/scope9"/(src.stem+".0.3.out")
        if label=="profile":
            profile(src, seed)
            continue
        initial = score(src, seed)
        dst = d / (src.stem+".out")
        with src.open("rb") as fi, dst.open("wb") as fo, (d/(name+".log")).open("wb") as log:
            t0 = perf_counter()
            subprocess.run([out/(exe+".exe"), seed, seconds, *args], stdin=fi, stdout=fo, stderr=log, check=True)
            wall = perf_counter()-t0
        final = score(src, dst)
        delta, dc, dg, dr = [b-a for a,b in zip(initial,final)]
        total += initial[0]
        newtotal += final[0]
        wins += delta>0
        losses += delta<0
        p = list(map(int,seed.read_text().split()))
        q = list(map(int,dst.read_text().split()))
        disp = [abs(i-p.index(j)) for i,j in enumerate(q)]
        seams = len(set(zip([0]+p,p+[0]))-set(zip([0]+q,q+[0])))
        tail = (d/(name+".log")).read_text().splitlines()
        last = tail[-1] if tail else ""
        w.writerow([name, *[f"{z:.10f}" for z in (initial[0],final[0],delta,wall)], dc, round(dg,3), round(dr,3),
                    sum(z>0 for z in disp), max(disp), seams, last])
        print(f"{name:<8} {initial[0]:9.5f} -> {final[0]:9.5f} {delta:+.6f} {wall:5.3f}s {seams:3d} {max(disp):3d} {last}",flush=True)
        f.flush()
    if label!="profile":
        print(f"{label} {total:.8f} -> {newtotal:.8f} {newtotal-total:+.8f} {wins} wins {losses} losses")


if __name__ == "__main__":
    main(*sys.argv[1:])
