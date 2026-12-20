"""Joint four-endpoint labels and original uncontracted ring checks."""
from pathlib import Path
import subprocess
import tempfile

from panel import ROOT, HERE, components, cyclic

ORDER = ((0,2), (1,2), (0,3), (1,3))


def original(p,q):
    backward = {y:x for x,y in p.items()}
    sigma = {x:backward[q[x]] for x in p}
    b = {x:c[(1-i)%len(c)] for c in components(sigma) for i,x in enumerate(c)}
    mid = {x:p[b[x]] for x in p}
    out = {}
    for c in components(mid):
        active = tuple(sorted(x for x in c if p[x]!=q[x]))
        assert active
        if len(active)<=2:
            out[active]=c
    return out


def protected(p, previous):
    touched = {x for x in p[0] if p[0][x]!=p[1][x] or p[2][x]!=p[3][x]}
    inv = {y:x for x,y in p[0].items()}
    baseline = {x:inv[p[2][x]] for x in p[0]}
    free = {x for c in components(baseline) if touched.isdisjoint(c) for x in c}
    return [key for key,cycle in previous.items() if set(key)<=free and touched.isdisjoint(cycle)]


def prepare(four, profiles):
    body = []
    for index, (row, words) in enumerate(four):
        p = [cyclic((0,)+x) for x in words]
        short = [original(p[i],p[j]) for i,j in ORDER]
        for j, z in zip(row["indices"],short):
            assert set(z)==set(map(tuple,profiles[j]["short"]))
        common = set.intersection(*map(set,short))
        row["common"]=len(common)
        row["physical"]=sum(len({o[k] for o in short})==1 for k in common)
        stable = protected(p, short[0])
        assert all(k in common and len({o[k] for o in short})==1 for k in stable)
        row["protected"]=len(stable)
        row["source_overlap"]=len(set(short[0]) & set(short[1]))
        row["target_overlap"]=len(set(short[0]) & set(short[2]))
        row["both_overlap"]=len(set(short[0]) & set(short[3]))
        # The active union is numbered by increasing original ID so that the
        # first reflection still starts at the smallest original label.
        active = sorted(x for x in p[0] if any(d[x]!=p[0][x] for d in p[1:]))
        row["union"]=len(active)
        ids={x:i for i,x in enumerate(active)}
        inv={y:x for x,y in p[0].items()}
        rel=[[ids[inv[d[x]]] for x in active] for d in p[1:]]
        p0=cyclic(tuple(x for x in (0,)+words[0] if x in ids))
        original_base=[ids[p0[x]] for x in active]
        body.append(" ".join(map(str, [index,len(active),int(row["matched"]), *original_base,
                                        *rel[0], *rel[1], *rel[2]])))
    return ("\n".join(body)+"\n").encode()


def simulation(body):
    temp = ROOT/"build/chronicle-check"
    temp.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=temp) as d:
        exe=Path(d)/"joint.exe"
        subprocess.run(["g++","-O2","-std=c++17",str(HERE/"joint.cpp"),"-o",str(exe)],check=True)
        result = subprocess.run([str(exe)],input=body,capture_output=True,check=True)
        return tuple(x.replace(b"\r\n",b"\n") for x in (result.stdout,result.stderr))


def replay(four, profiles, totals, witnesses):
    # Independently lift one accepted order per comparison into the full
    # label set, including the arcs that all four frozen endpoints shared.
    observed = set()
    divergences = []
    for line in witnesses.splitlines():
        j, attempt, *v = map(int, line.split())
        expected, sample = v[:7], v[7:]
        row, words = four[j]
        assert row["matched"] and sorted(sample)==list(range(row["union"]))
        if attempt==1:
            observed.add(j)
        p = [cyclic((0,)+x) for x in words]
        active = sorted(x for x in p[0] if any(d[x]!=p[0][x] for d in p[1:]))
        keep=set(active)
        base = cyclic(tuple(x for x in (0,)+words[0] if x in keep))
        rev = {y:x for x,y in base.items()}
        rename = {p[0][x]:p[0][rev[active[sample[k]]]] for k,x in enumerate(active)}
        assert set(rename)==set(rename.values())
        q = [{x:rename.get(y,y) for x,y in d.items()} for d in p]
        assert all(len(list(components(d)))==1 for d in q)
        short = [original(q[a],q[b]) for a,b in ORDER]
        common = set.intersection(*map(set,short))
        same = sum(len({s[k] for s in short})==1 for k in common)
        stable = protected(q,short[0])
        assert [len(s) for s in short]+[len(common),same,len(stable)] == expected
        if same!=len(common):
            divergences.append(dict(index=j, accepted_index=attempt, labels=len(common), physical=same))
    assert observed=={j for j,(x,_) in enumerate(four) if x["matched"]}
    for j, (line,(row,_)) in enumerate(zip(totals.splitlines(),four,strict=True)):
        z = list(map(int, line.split()))
        assert len(z)==24 and z[0]==j
        assert z[1:8]==[profiles[h]["observed"] for h in row["indices"]] + [
            row["common"],row["physical"],row["protected"]]
        if row["matched"]:
            row["trials"],row["accepted"]=z[8:10]
            row["joint_sum"], row["joint_sq"] = z[10:17], z[17:24]
            if row["union"]>8:
                assert row["accepted"]==128 or row["trials"]==1048576
            assert row["accepted"]>1
        else:
            assert sum(z[8:])==0
    return dict(lifts=len(observed), divergences=divergences)
