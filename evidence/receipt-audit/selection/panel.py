"""Construct fixed, within-run comparisons from old trajectories. No midpoint labels are used to match."""
from collections import defaultdict
from decimal import Decimal
from pathlib import Path
from zipfile import ZipFile
import csv
import gzip
import io
import json
import sys

HERE = Path(__file__).resolve().parent
CHECK = HERE.parent / "circle-review"
sys.path.insert(0, str(CHECK))
from pairs import OLD, ROOT, PANELS, PANEL, Instance, archives, inputs, read, sha, components, cyclic


def digest(w):
    return sha((" ".join(map(str,w))+"\n").encode())


def shape(u,v):
    p, q = cyclic((0,)+u), cyclic((0,)+v)
    left = {y:x for x,y in p.items()}
    return tuple(sorted(map(len, components({x:left[q[x]] for x in p if p[x]!=q[x]}))))


def near(n, other):
    return abs(n-other) <= max(2, n//10)


def histories(path, log):
    # Verify the original words against the independent point ledger.
    assert sha(path.read_bytes()) == "7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b"
    manifest = csv.DictReader(io.StringIO(read(OLD + "archive_manifest.tsv").decode()), delimiter="\t")
    hashes = {x["path"]:x["sha256"] for x in manifest}
    book = read("evidence/given-routes/probes-routes.tsv")
    log["probes_ledger"] = sha(book)
    rows = {x["word_sha"]:x for x in csv.DictReader(io.StringIO(book.decode()), delimiter="\t")}
    assert len(rows)==155
    with ZipFile(path) as arc:
        for i in range(10):
            def verified(ext):
                key = f"recdata/{i}.{ext}"
                body = arc.read(key)
                assert sha(body)==hashes[key]
                return body
            times, words = [], []
            for line in verified("log").splitlines():
                if line.startswith(b"REC "):
                    _, stamp, *data = line.split()
                    times.append(Decimal(stamp.decode()))
                    words.append(tuple(map(int,data)))
            assert times==sorted(times)
            last = tuple(map(int,verified("out").split()))
            if words[-1]!=last:
                words.append(last)
                times.append(None)
            charges = [rows.pop(digest(w)) for w in words]
            names = {x["case"] for x in charges}
            assert len(names)==1 and [int(x["label"]) for x in charges]==list(range(len(words)))
            for a,b in zip(charges, charges[1:]):
                assert Decimal(a["score"]) < Decimal(b["score"]) and int(b["C"])<=int(b["B"])
            yield names.pop(), words, times
    assert not rows


def record_panels(path, log):
    for name, words, times in histories(path, log):
        for t in range(2,len(words)):
            # Only distance and relative orbit count enter the selection. The endpoint is shared.
            shapes = [shape(words[j],words[t]) for j in range(t)]
            ref = shapes[-1]
            key = lambda j: (abs(sum(shapes[j])-sum(ref)), abs(len(shapes[j])-len(ref)), -j)
            old = min(range(t-1), key=key)
            candidates = dict(nearest=old, lag2=t-2)
            if t>=3:
                candidates["older3"] = min(range(t-2), key=key)
            for rule,j in candidates.items():
                tags = dict(case=name, panel="REC", arm="old", endpoint=t, previous=t-1, earlier=j,
                            final_only=times[t] is None, gap_rule=rule, candidates=t-1,
                            near=near(sum(ref),sum(shapes[j])), equal_n=sum(ref)==sum(shapes[j]),
                            equal_shape=ref==shapes[j])
                yield tags, words[t-1], words[j], words[t]


def new_panels(log, four):
    files,_ = archives()
    graphs = {name:Instance(v) for name,v in inputs(files).items() if name.endswith(("-01","-02"))}
    frozen = (CHECK/"pairs.jsonl.gz").read_bytes()
    log["previous_pairs"] = sha(frozen)
    old = {(v["panel"],v["case"],v["arm"],v["stage"],v["member"]):v
           for v in map(json.loads,gzip.decompress(frozen).splitlines()) if v["panel"]!="REC"}
    log["excluded"] = []
    log["excluded_four"] = []
    log["panels"] = {}
    for name in PANELS:
        folder = PANEL+name+"-source-observers/"
        raw = files[folder+"raw.jsonl"]
        log["panels"][name] = sha(raw)
        for line in raw.splitlines():
            q = json.loads(line)
            case, arm = q["case"], q["arm"]
            g = graphs[case]
            assert g.digest == q["input_sha256"]
            stages = defaultdict(dict)
            for row in q["stderr"].splitlines():
                x = row.split()
                if x[0] not in ("QAWORD", "COLORWORD", "FOLIOWORD") or x[2] not in ("U","hold","held","parent"):
                    continue
                label = {"U":"U","hold":"H","held":"H","parent":"P"}[x[2]]
                w = tuple(map(int,x[6:]))
                val, fields, h = g.check(w)
                assert tuple(map(int,x[3:6]))==fields
                stages[int(x[1])][label] = (w,val,h)
            assert sorted(stages)==list(range(1,len(stages)+1))
            seen = set()
            for i in sorted(stages):
                h,u,p = (stages[i][s] for s in ("H","U","P"))
                for tag, origin in [("H",h),("P",p)]:
                    z = old.pop((name,case,arm,i,tag))
                    assert z["source"]==origin[2] and z["target"]==u[2]
                if i==len(stages):
                    break
                target = stages[i+1]["U"]
                assert p[1]<=h[1]<u[1]<target[1]
                reason = "equal_score" if p[1]==h[1] else "previously_observed" if p[2] in seen else None
                seen.update((h[2],u[2]))
                tags = dict(case=case, panel=name, arm=arm, endpoint=i+1, previous=i)
                if reason:
                    log["excluded"].append(dict(**tags,reason=reason,identical=h[0]==p[0]))
                    continue
                a,b = shape(u[0],target[0]), shape(p[0],target[0])
                assert a and b
                tags.update(near=near(sum(a),sum(b)), equal_n=sum(a)==sum(b), equal_shape=a==b,
                            previous_score=str(u[1]), active_score=str(p[1]), high_score=str(h[1]),
                            target_score=str(target[1]), between_sources=sum(shape(u[0],p[0])))
                h1,p1 = stages[i+1]["H"], stages[i+1]["P"]
                assert p1[1] <= h1[1] < target[1]
                if p1[1] == h1[1] or p1[2] in seen:
                    why = "equal_score" if p1[1] == h1[1] else "previously_observed"
                    log["excluded_four"].append(dict(panel=name,case=case,arm=arm,endpoint=i+1,reason=why))
                else:
                    assert p1[0] != p[0]
                    dist = [sum(a),sum(b),sum(shape(u[0],p1[0])),sum(shape(p[0],p1[0]))]
                    assert min(dist) > 0
                    four.append((dict(**tags, n=dist, matched=near_range(dist), active_target_score=str(p1[1]),
                                      target_high=str(h1[1]), both_activity_improve=p[1]<p1[1],
                                      all_improve=u[1]<p1[1]), (u[0],p[0],target[0],p1[0])))
                yield tags, u[0], p[0], target[0]
    assert not old


def near_range(ns):
    return max(ns)-min(ns) <= max(2,ns[0]//10)
