"""Compare only the frozen pairs. Reuse the independently verified finite counting kernel."""
from fractions import Fraction as F
from pathlib import Path
import json
import subprocess
import tempfile

from panel import CHECK, ROOT, components, cyclic, record_panels, new_panels
from pairs import profile
from tally import counts


def patterns(x,y):
    prof = profile({}, x, y)
    # Independent replay on contracted labels, then keep exact short-loop labels.
    px, py = cyclic((0,)+x), cyclic((0,)+y)
    sequence = tuple(i for i in (0,)+x if px[i]!=py[i])
    left = {v:k for k,v in px.items()}
    m = cyclic(sequence)
    for c in components({i:left[py[i]] for i in sequence}):
        pairs = [(u,c[(1-j)%len(c)]) for j,u in enumerate(c) if u<c[(1-j)%len(c)]]
        for u,v in pairs:
            m[u],m[v] = m[v],m[u]
    short = sorted(tuple(sorted(c)) for c in components(m) if len(c)<=2)
    assert prof["one"] == sum(len(c)==1 for c in short)
    assert len(short)==prof["one"]+prof["two"]
    prof.update(short=short, n=len(sequence))
    return prof


def dataset(path):
    notes = {}
    rows, profiles, found, four = [], [], {}, []
    def remember(x,y):
        key = (x,y)
        if key not in found:
            found[key]=len(profiles)
            profiles.append(patterns(x,y))
        return found[key]
    for mode in (record_panels(path, notes), new_panels(notes, four)):
        for tags, u, v, y in mode:
            a = remember(u,y)
            b = remember(v,y)
            assert profiles[a]["target"] == profiles[b]["target"]
            common = len(set(profiles[a]["short"]).intersection(profiles[b]["short"]))
            rows.append(dict(**tags, recent=a, control=b, common=common))
    for item, (u,p,t,r) in four:
        item["indices"] = [remember(u,t), remember(p,t), remember(u,r), remember(p,r)]
        assert item["n"] == [profiles[k]["n"] for k in item["indices"]]
    return notes, rows, profiles, four


def recount(shapes):
    temp = ROOT / "build/chronicle-check"
    temp.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=temp) as directory:
        exe = Path(directory) / "condition.exe"
        subprocess.run(["g++", "-O2", "-std=c++17", str(CHECK/"condition.cpp"), "-o", str(exe)],
                       check=True)
        text = "".join(f"{j} {len(s)} " + " ".join(map(str,s)) + "\n" for j,s in enumerate(shapes))
        proc = subprocess.run([str(exe),"--moments"], input=text.encode(), capture_output=True, check=True)
        return counts(proc.stdout,shapes,moments_only=True)


def realize(rows,profiles,table):
    for p in profiles:
        v = table[tuple(p["shape"])]
        expected = F(v["e_one"]) + F(v["e_two"])
        p.update(observed=len(p["short"]), expected=float(expected),
                 excess=float(len(p["short"])-expected),
                 excess_axis=float(F(p["axis_one"])+F(p["axis_two"])-expected))
    return rows,profiles
