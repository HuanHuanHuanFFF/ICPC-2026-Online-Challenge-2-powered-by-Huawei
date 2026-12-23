"""Only the prelisted frozen records. Do not import the analysis being checked."""
import csv
import io
import json
import sys
from collections import Counter, defaultdict
from fractions import Fraction as F
from pathlib import Path
from zipfile import ZipFile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from archive import archives, inputs, PANEL, ROOT, read, sha
from observed import Instance

OLD = "evidence/structural-discovery/raw/"
PANELS = ("folio-quay", "color-ferry", "ledger-ferry", "quorum-head")


def records(archive):
    assert sha(archive.read_bytes()) == "7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b"
    files = {x["path"]: x["sha256"] for x in csv.DictReader(
        io.StringIO(read(OLD + "archive_manifest.tsv").decode()), delimiter="\t")}
    with ZipFile(archive) as z:
        for g in range(10):
            stages = []
            for ext in ("log", "out"):
                key = f"recdata/{g}.{ext}"
                data = z.read(key)
                assert sha(data) == files[key]
                if ext == "log":
                    for line in data.splitlines():
                        if line.startswith(b"REC "):
                            stages.append(tuple(map(int, line.split()[2:])))
                else:
                    final = tuple(map(int, data.split()))
                    if stages[-1] != final:
                        stages.append(final)
            for j, (a, b) in enumerate(zip(stages, stages[1:])):
                yield dict(panel="REC", case=str(g), arm="old", stage=j+1, member="H"), a, b


def additions(meta):
    files, _ = archives()
    graphs = {name: Instance(data) for name, data in inputs(files).items() if name.endswith(("-01", "-02"))}
    # Link the frozen, pre-normalization matrices to the route audit. A path
    # has no self-adjacencies, so these entries never affect its measured bill.
    manifest = csv.DictReader(io.StringIO(read("evidence/given-routes/dev-graphs.tsv").decode()),
                              delimiter="\t")
    expected = {x["case"]: x for x in manifest}
    assert set(graphs) == set(expected)
    for case, g in graphs.items():
        assert g.digest == expected[case]["graph_sha"]
        for key, matrix in (("G_diag_fixes", g.G), ("R_diag_fixes", g.R)):
            assert sum(v != 0 for v in matrix[::g.n+1]) == int(expected[case][key]) > 0
    audit = {}
    for name in PANELS:
        directory = PANEL + name + "-source-observers/"
        raw = files[directory + "raw.jsonl"]
        plan = files[directory + "plan.json"]
        totals = Counter()
        audit[name] = dict(counts=totals, raw_sha256=sha(raw), plan_sha256=sha(plan))
        for line in raw.splitlines():
            rec = json.loads(line)
            g = graphs[rec["case"]]
            assert g.digest == rec["input_sha256"]
            assert rec["source_sha256"] == json.loads(plan)["arms"][rec["arm"]]["source_sha256"]
            frames = defaultdict(dict)
            for row in rec["stderr"].splitlines():
                x = row.split()
                if x[0] in ("FOLIOAUD", "COLORAUD", "QAFRAME"):
                    used = x[7 if x[0] == "FOLIOAUD" else 6]
                    frames[int(x[1])]["credit"] = int(used)
                elif x[0] in ("FOLIOWORD", "COLORWORD", "QAWORD") and x[2] in ("U", "held", "hold", "parent"):
                    label = {"U": "U", "parent": "P", "hold": "H", "held": "H"}[x[2]]
                    word = tuple(map(int, x[6:]))
                    bill = tuple(map(int, x[3:6]))
                    if bill[0] > g.B:
                        frames[int(x[1])][label] = None
                        continue
                    score, accounting, _ = g.check(word)
                    assert bill == accounting
                    frames[int(x[1])][label] = word, score
            totals["calls"] += 1
            for j, f in frames.items():
                totals["stages"] += 1
                assert f["credit"] == 1 and f["H"] and f["U"] and f["H"][1] < f["U"][1]
                for member in ("H", "P"):
                    if f[member] is None:
                        totals["over_budget_" + member] += 1
                        continue
                    assert f[member][1] < f["U"][1]
                    totals["valid_" + member] += 1
                    if member == "P" and f["P"] == f["H"]:
                        totals["same_source"] += 1
                    yield dict(panel=name, case=rec["case"], arm=rec["arm"], stage=j, member=member), f[member][0], f["U"][0]
    meta.update(audit)


def cyclic(word):
    return dict(zip(word, word[1:] + word[:1]))


def components(mapping):
    left = set(mapping)
    assert left == set(mapping.values())
    while left:
        first = min(left)
        x = first
        group = []
        while x in left:
            left.remove(x)
            group.append(x)
            x = mapping[x]
        assert x == first
        yield tuple(group)


def profile(tags, source, target):
    assert sorted(source) == sorted(target) == list(range(1, len(source)+1))
    u, v = (0,) + source, (0,) + target
    p, q = cyclic(u), cyclic(v)
    inverse = {y: x for x, y in p.items()}
    active = {x for x in u if p[x] != q[x]}
    sigma = {x: inverse[q[x]] for x in active}
    parts = list(components(sigma))
    assert parts
    a, b = dict(zip(u, u)), dict(zip(u, u))
    for c in parts:
        for i, x in enumerate(c):
            b[x] = c[(1-i) % len(c)]
            a[x] = c[-i]
    m = {x: q[a[x]] for x in u}
    assert m == {x: p[b[x]] for x in u}
    actual = list(components(m))
    compressed = [tuple(x for x in orbit if x in active) for orbit in actual]
    assert all(compressed)
    pa = cyclic(tuple(x for x in u if x in active))
    qa = cyclic(tuple(x for x in v if x in active))
    assert all(pa[sigma[x]] == qa[x] for x in pa)
    lengths = sorted(map(len, compressed))
    assert lengths == sorted(len(o) for o in components({x: pa[b[x]] for x in pa}))

    blocks = []
    for c in parts:
        if len(c) != 3 or sum(pa[x] in c for x in c) < 2:
            continue
        assert all(pa[x] == sigma[x] for x in c if pa[x] in c)
        blocks.append(c)
    residual = set(pa) - {x for c in blocks for x in c}
    remain = cyclic(tuple(x for x in u if x in residual))
    # If only the designated blocks remain there is one traversing cycle.
    assert len(lengths) == len(blocks) + (len(list(components(
        {x: remain[b[x]] for x in remain}))) if residual else 1)
    assert lengths.count(1) + lengths.count(2) >= len(blocks)

    # Randomly relabel each orbit, holding 0 fixed. Enumerate its possible first labels.
    # Two edges in one orbit are evaluated together, two distinct orbits independently.
    groups, chances = {}, defaultdict(dict)
    one, two = F(0), F(0)
    for j, c in enumerate(parts):
        anchors = (0,) if 0 in c else range(len(c))
        weight = F(1, len(anchors))
        freq = Counter()
        for start in anchors:
            order = c[start:] + c[:start]
            nxt = {x: pa[order[(1-i) % len(c)]] for i, x in enumerate(order)}
            freq.update(nxt.items())
            for x, y in nxt.items():
                if x == y:
                    one += weight
                if x < y and nxt.get(y) == x:
                    two += weight
        for x in c:
            groups[x] = j
        for (x, y), count in freq.items():
            chances[x][y] = count * weight
    for x, options in chances.items():
        for y, prob in options.items():
            if x < y and groups[x] != groups[y]:
                two += prob * chances[y].get(x, 0)
    word_hash = lambda x: sha((" ".join(map(str, x))+"\n").encode())
    return dict(**tags, source=word_hash(source), target=word_hash(target),
                shape=tuple(sorted(map(len, parts))), rings=len(lengths), one=lengths.count(1),
                two=lengths.count(2), axis_one=str(one), axis_two=str(two), blocks=len(blocks))
