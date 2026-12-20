"""Audit archived decisions; run with python -B evidence/receipt-audit/audit.py."""
from collections import defaultdict
from datetime import datetime, timedelta, timezone
from decimal import Decimal as D
from itertools import combinations, permutations
import csv
import io
import json
import math
import random
import statistics as st
import sys

from archive import (BENCH, CAR, CAR_SHA, GALE_SHA, HERE, INPUT, PANEL,
                     archives, inputs, receipts, sha, source_check)
from observed import Instance, observers, designed

N1, N2 = "native1", "native2"


def ledger(files, folder):
    return [json.loads(x) for x in files[folder + "raw.jsonl"].splitlines()]


def utc(stamp):
    return datetime.fromtimestamp(stamp, timezone.utc)


def verify(files, folder, q, graphs):
    """Validate each run against its plan, machine limits, stdout SHA and original bill."""
    name, block, arm = q["case"], q["block"], q["arm"]
    plan = json.loads(files[folder + "plan.json"])
    assert [name, block, q["slot"], arm] in plan["schedule"]
    assert q["source_sha256"] == plan["arms"][arm]["source_sha256"]
    assert q["limits"] and q["exit"] == 0 and 0 < q["cpu_ms"] <= 5000 and q["rss_kib"] <= 262144
    g = graphs[name]
    assert g.digest == q["input_sha256"] and q["scored"] == q["checked"]["score"]
    b = files.get(folder + f"{name}.b{block}.{arm}.out")
    if b is None:
        return False
    assert q["output_sha256"] == sha(b)
    g.check(list(map(int, b.split())), q["checked"])
    return True


def stats(d):
    leaves = [float(st.mean(x for k, x in d.items() if k != key)) for key in d]
    return dict(mean=float(st.mean(d.values())), positive=sum(x > 0 for x in d.values()),
                negative=sum(x < 0 for x in d.values()), ties=sum(x == 0 for x in d.values()),
                leave_one=[min(leaves), max(leaves)], by_case={k: float(x) for k, x in sorted(d.items())})


def arm_design(files, scores, plan):
    """Reproduce the published single shuffle and enumerate allowable whole-panel reassignments."""
    pre = json.loads(files[BENCH + "independent/pre.json"])
    rng = random.Random(5916838542102)
    ids = [x["id"] for x in json.loads(files[INPUT + "dev-manifest.json"])["cases"] if x["id"].endswith("01")]
    rng.shuffle(ids)
    rng.shuffle(list(range(5)))  # pressure order was shuffled before the ordinary arms
    roles = ["active", "discard", "noop", N1, N2]
    rng.shuffle(roles)
    seq = []
    for i, name in enumerate(ids):
        shift = i % len(roles)
        arms = roles[shift:] + roles[:shift]
        if i == 5:
            arms.reverse()
        seq.extend([[name, 0, j, a] for j, a in enumerate(arms)])
    assert seq == plan["schedule"] == pre["exact_scope"]["caravan-quay-known-01"]["schedule"]
    # Conditional on this graph order and the slots of arms outside each contrast.
    means = {arm: st.mean(row[arm] for row in scores.values()) for arm in roles}
    out = {}
    for subset in [("active", "discard"), ("active", N1, N2)]:
        vals = []
        for p in permutations(subset):
            vals.append(means[p[0]] - st.mean(means[a] for a in p[1:]))
        out["-".join(subset)] = dict(assignments=len(vals), distinct=len(set(vals)),
                                     values=sorted(set(map(float, vals))),
                                     two_sided=sum(abs(t) >= abs(vals[0]) for t in vals)/len(vals))
    return dict(initial_order=roles, graph_order=ids, conditional=out,
                schedule_script_sha256=sha(files[PANEL + "rail_tender_bench.py"]))


def caravan(files, graphs):
    known = BENCH + "known-01/"
    result, scores = {}, defaultdict(dict)
    for part in ("known-01", "source-observers", "old-pressure"):
        folder = BENCH + part + "/"
        plan = json.loads(files[folder + "plan.json"])
        rows = ledger(files, folder)
        assert [[x["case"], x["block"], x["slot"], x["arm"]] for x in rows] == plan["schedule"]
        assert all(verify(files, folder, x, graphs) for x in rows)
        result[part] = dict(rows=len(rows), first_utc=rows[0]["time_started_utc"],
                            min_cpu=min(x["cpu_ms"] for x in rows), max_cpu=max(x["cpu_ms"] for x in rows),
                            max_rss_kib=max(x["rss_kib"] for x in rows))
        if folder == known:
            for q in rows:
                scores[q["case"]][q["arm"]] = D(q["scored"])
            result["design"] = arm_design(files, scores, plan)
    for s in scores.values():
        s["Gale_average"] = (s[N1] + s[N2]) / 2
    for a, b in [("active", "Gale_average"), ("active", "discard"), ("active", "noop"),
                 ("discard", "noop"), (N1, N2)]:
        result[f"{a} minus {b}"] = stats({k: s[a]-s[b] for k, s in scores.items()})
    result["mean_absolute_repeat"] = float(st.mean(abs(s[N1]-s[N2]) for s in scores.values()))
    author = [json.loads(b) for n, b in files.items() if n.startswith(CAR + "complete-ship/")]
    assert len(author) == 12
    for q in author:
        assert not q["formal_shared_lock"]
        g = graphs[q["case"]]
        assert q["input"] == g.digest
        g.check(list(map(int, q["word"].split())), q["judge"])
    result["author"] = dict(rows=len(author), elf=sorted({x["elf"] for x in author}))
    return result


def first_panels(files, bysource, graphs):
    """First complete 6-family block per source. Only the 12 frozen dev-manifest instances."""
    cases = json.loads(files[INPUT + "dev-manifest.json"])["cases"]
    groups = [{x["id"] for x in cases if x["id"].endswith(s)} for s in ("-01", "-02")]
    ids = set.union(*groups)
    matches = defaultdict(list)
    for name in sorted(files):
        if not name.startswith(PANEL) or not name.endswith("/raw.jsonl"):
            continue
        folder = name[:-len("raw.jsonl")]
        byblock = defaultdict(lambda: defaultdict(dict))
        for x in ledger(files, folder):
            if not isinstance(x, dict) or x.get("case") not in ids or "source_sha256" not in x:
                continue
            cells = byblock[x["block"]][x["case"]]
            assert x["arm"] not in cells
            cells[x["arm"]] = x
        for block, cells in byblock.items():
            if set(cells) not in groups:
                continue
            arms = set.intersection(*(set(z) for z in cells.values()))
            if not {N1, N2}.issubset(arms):
                continue
            if not all(x[a]["source_sha256"] == GALE_SHA for x in cells.values() for a in (N1, N2)):
                continue
            plan = json.loads(files[folder + "plan.json"])
            for role in sorted(arms):
                h = {x[role]["source_sha256"] for x in cells.values()}
                if len(h) != 1 or next(iter(h)) not in bysource:
                    continue
                key = next(iter(h))
                runs = [cells[n][a] for n in sorted(cells) for a in (role, N1, N2)]
                assert plan["arms"][N1]["exe_sha256"] == plan["arms"][N2]["exe_sha256"]
                times = [datetime.fromisoformat(x["time_started_utc"]) for x in runs]
                last = max(t + timedelta(milliseconds=x["wall_ms"]) for t, x in zip(times, runs))
                matches[key].append((min(times), last, folder, role, block, runs))
    panels = []
    for key, trials in matches.items():
        start, end, folder, role, block, runs = min(trials)
        official = bysource[key]
        created = utc(official["creationTimeSeconds"])
        phase = "pre" if end < created else "post" if start > created else "overlap"
        verified = sum(verify(files, folder, x, graphs) for x in runs)
        plan = json.loads(files[folder + "plan.json"])
        z = list(map(lambda x: D(x["scored"]), runs))
        delta = [z[i] - (z[i+1]+z[i+2])/2 for i in range(0, 18, 3)]
        noise = [z[i+1] - z[i+2] for i in range(0, 18, 3)]
        p = dict(name=official["name"], id=official["id"], official=official["points"], phase=phase,
                 created_utc=created.isoformat(), first_utc=start.isoformat(), last_utc_estimated=end.isoformat(),
                 start_delta_s=(start-created).total_seconds(), end_delta_s=(end-created).total_seconds(),
                 panel=folder[len(PANEL):-1], role=role, block=block, eligible_blocks=len(trials),
                 raw_verified=verified, dev=runs[0]["case"][-2:], source_sha256=key,
                 raw_sha256=sha(files[folder + "raw.jsonl"]),
                 native_elf=plan["arms"][N1]["exe_sha256"], mean_delta=float(st.mean(delta)),
                 mean_native1_minus_native2=float(st.mean(noise)))
        for j, case in enumerate(runs[::3]):
            fam = case["case"][4:-3]
            p["delta_" + fam] = float(delta[j])
            p["repeat_" + fam] = float(noise[j])
        panels.append(p)
    assert len({x["native_elf"] for x in panels}) == 1
    return sorted(panels, key=lambda x: x["first_utc"])


def compare(samples):
    x, y = zip(*samples)
    assert len(x) == len(set(x)) == len(set(y))
    def ranks(values):
        sorted_values = sorted(values)
        return [sorted_values.index(z) + 1 for z in values]
    n = len(x)
    total = n * (n*n - 1)
    d = sum((i-j)**2 for i, j in zip(ranks(x), ranks(y)))
    rho = (total - 6*d) / total
    same = sum((a-b)*(c-d) > 0 for (a, c), (b, d) in combinations(samples, 2))
    return dict(n=len(x), spearman=rho, concordant=same, pairs=math.comb(len(x), 2))


def relationships(panels):
    def summarize(sub, label):
        fields = sorted(k for k in sub[0] if k.startswith(label + "_"))
        assert len(fields) == 6
        def data(skip=None):
            return [(st.mean(x[k] for k in fields if k != skip), x["official"]) for x in sub]
        points = data()
        loo = [compare(points[:i]+points[i+1:])["spearman"] for i in range(len(points))]
        families = {k: compare(data(k))["spearman"] for k in fields}
        return dict(**compare(points), leave_candidate_out=[min(loo), max(loo)], leave_family_out=families)
    result = {}
    for group, rows in [("all_logs", panels), ("outputs_only", [x for x in panels if x["raw_verified"] == 18])]:
        result[group] = {}
        for when in ["all", "pre", "post", "dev01"]:
            sub = [x for x in rows if when in ("all", x["phase"], "dev"+x["dev"])]
            result[group][when] = {k: summarize(sub, k) for k in ("delta", "repeat")}
    return result


def store(name, data):
    if name.endswith(".csv"):
        output = io.StringIO()
        w = csv.DictWriter(output, fieldnames=list(data[0]), lineterminator="\n")
        w.writeheader()
        w.writerows(data)
        raw = output.getvalue()
    else:
        raw = json.dumps(data, indent=2, ensure_ascii=False, sort_keys=True) + "\n"
    if "--write" in sys.argv:
        (HERE / name).write_bytes(raw.encode())
    assert (HERE / name).read_bytes() == raw.encode(), f"{name} differs"
    print(name, sha(raw.encode()))


def main():
    if not __debug__:
        raise RuntimeError("Checks require ordinary Python without -O")
    files, manifest = archives()
    official, rec = receipts(files)
    source = source_check(files)
    graphs = {k: Instance(v) for k, v in inputs(files).items()}
    comp = caravan(files, graphs)
    design = designed(files, graphs["three-chambers"])
    rows, obs = observers(files, graphs)
    panels = first_panels(files, official, graphs)
    assoc = relationships(panels)
    assert len(panels) == 20 and sum(p["raw_verified"] for p in panels) == 324
    assert len(rows) == 25
    store("panels.csv", panels)
    store("certificates.json", dict(observed=rows, designed=design))
    store("audit.json", dict(archives=manifest, receipts=rec, source=source, caravan=comp, observer=obs,
                             associations=assoc, input_sha256={k: g.digest for k, g in graphs.items()},
                             generator_sha256=sha(files[INPUT+"generator.py"]),
                             dev_manifest_sha256=sha(files[INPUT+"dev-manifest.json"])))


if __name__ == "__main__":
    main()
