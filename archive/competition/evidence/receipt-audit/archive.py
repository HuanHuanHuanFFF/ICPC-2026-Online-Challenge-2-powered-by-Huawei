"""Read frozen data only. No extraction, solver invocation or network."""
import ast
import csv
import gzip
import hashlib
import io
import json
import re
import statistics as st
import subprocess
import tarfile
from decimal import Decimal
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
KIT = "evidence/validation/recovery-kit/"
PANEL = "evidence/validation/closed-loop-panel/"
INPUT = "evidence/validation/paired-continuations/"
CAR = "solvers/search-dynamics/caravan-quay/"
GALE = "solvers/submitted/402677798-GaleBarge.cpp"
DESIGN = "evidence/controlled-reconnection/floating-word-caravan/calendar-escrow/designed/"
BENCH = PANEL + "caravan-quay-"
GALE_SHA = "1f530676f841925e1b7d2f4e32ca1070b8981ae4b12101cf8dc2fe3106e30de3"
CAR_SHA = "c441cbc2fc8ef93c38d7b291cf892f8c7edbce3826a7ca02626088c7ee0c2d43"
GEN_SHA = "6b41212c67681f631dbf0da4f35b02142c2720e3076af4c2ef446359ed82934e"


def sha(b):
    return hashlib.sha256(b).hexdigest()


def read(path):
    return (ROOT / path).read_bytes()


def index(path):
    return {line[66:]: line[:64] for line in read(path).decode().splitlines()}


def archives():
    files, stats = {}, {}
    for tag in ("1900", "2100", "2300", "0100", "0200", "0200-TAIL"):
        parts = index(KIT + f"TRANSPORT-{tag}.sha256")
        data = []
        for name, digest in sorted(parts.items()):
            part = read(name)
            assert sha(part) == digest
            data.append(part)
        raw = b"".join(data)
        name = KIT + f"combined-source-and-evidence-{tag}.tar.gz"
        assert sha(raw) == index(KIT + f"REMOTE-PRIORITY-{tag}.sha256")[name]
        path = KIT + f"CASEFILES-{tag}.sha256"
        members = index(path)
        with tarfile.open(fileobj=io.BytesIO(raw), mode="r:gz") as tar:
            for item in tar:
                assert item.isfile()
                b = tar.extractfile(item).read()
                n = item.name
                assert sha(b) == members.pop(n)
                if n.startswith(PANEL) and n.endswith(("/raw.jsonl", "/plan.json", ".out")):
                    if n in files:
                        assert files[n] == b
                    files[n] = b
                if n.startswith(("evidence/validation/source-paired-calibration/official-chain/",
                                 CAR, DESIGN, KIT + "pressure-births/", BENCH, PANEL + "caravan_quay_")):
                    files[n] = b
                if tag == "0100" and n.startswith((INPUT, PANEL + "CARAVAN-QUAY-PROTOCOL")):
                    files[n] = b
                if n.endswith(("/after-record-auction/build.py", "/folio-quay/build.py",
                               "/protected-continuation/pack.py", "/rail_tender_bench.py")):
                    files[n] = b
            assert not members
            stats[tag] = dict(parts=len(parts), members=len(tar.getmembers()), tar_sha256=sha(raw),
                              manifest_sha256=sha(read(path)))
    return files, stats


def receipts(files):
    folder = "evidence/validation/official-receipts/submissions-dec19-"
    frozen, early = (read(folder + k + ".json") for k in ("final-0200", "through-0040"))
    current = json.loads(frozen)
    old = json.loads(early)["official_pretests"]
    byid = {r["id"]: r for r in current["submissions"]}
    bysource = {r["sha256"]: r for r in byid.values()}
    assert len(byid) == len(bysource) == len(current["submissions"]) == 33
    for x in byid.values():
        s = read(x["source"])
        assert sha(s) == x["sha256"] and len(s) == x["raw_bytes"]
        assert x["passedTestCount"] == 25 and x["verdict"] == "PARTIAL"
    for x in old:
        assert all(byid[x["id"]][k] == v for k, v in x.items())
    assert len({x["id"] for x in old}) == len(old)
    best = max(byid.values(), key=lambda x: x["points"])
    assert best == current["highest_observed"] == bysource[CAR_SHA]
    assert max(byid.values(), key=lambda x: x["creationTimeSeconds"]) == current["last_positive"]
    linked = []
    for n, b in files.items():
        if "/official-chain/" in n and n.endswith(".json"):
            for num, a in json.loads(b)["receipt"].items():
                x = byid[int(num)]
                assert (a["sha"], float(a["official"]), a["tests"], a["ms"], a["bytes"]) == (
                    x["sha256"], x["points"], x["passedTestCount"], x["timeConsumedMillis"],
                    x["memoryConsumedBytes"])
                linked.append(int(num))
    assert best["id"] in linked
    historic = read("solvers/official-receipts.tsv")
    rows = list(csv.DictReader(io.StringIO(historic.decode()), delimiter="\t"))
    history = [x for x in rows if x["points"]]
    for x in history:
        p, = (ROOT / "solvers/submitted").glob(x["id"] + "-*")
        assert sha(p.read_bytes()) == x["sha256"] and x["sha256"] not in bysource
    gale = max(history, key=lambda x: float(x["points"]))
    assert gale["sha256"] == sha(read(GALE)) == GALE_SHA
    assert "402711035" not in {x["id"] for x in rows} | set(map(str, byid))
    x = [Decimal(str(r["points"])) for r in byid.values()]
    y = [Decimal(r["points"]) for r in history]
    assert len(x) == 33 and len(y) == 21 and sum(z > max(y) for z in x) == 1
    # The largest old score is second overall, so the observed gap is attained
    # whenever the unique maximum falls in the new group, under random relabeling.
    comparison = dict(new=len(x), old=len(y), wins=sum(i > j for i in x for j in y),
                      ties=sum(i == j for i in x for j in y), pairs=len(x)*len(y),
                      new_minus_old_mean=float(st.mean(x)-st.mean(y)),
                      new_minus_old_median=float(st.median(x)-st.median(y)),
                      new_minus_old_max=float(max(x)-max(y)),
                      relabel_tail=len(x)/(len(x)+len(y)))
    return bysource, dict(highest=best, last=current["last_positive"], gale=gale, matched_0040=len(old),
                          matched_official_chain=sorted(set(linked)), matching_sources=len(bysource),
                          two_bounded_receipt_tables=comparison,
                          sha256=dict(final_0200=sha(frozen), through_0040=sha(early), historic=sha(historic)))


def constants(script):
    return {v.targets[0].id: v.value.value for v in ast.parse(script).body if isinstance(v, ast.Assign)
            and isinstance(v.targets[0], ast.Name) and isinstance(v.value, ast.Constant)}


def tokens(s):
    # Only expand our source macros. No headers, code generation, linking or executable.
    s = "\n".join(x for x in s.splitlines() if not x.startswith("#include"))
    assert "#include" not in s
    out = subprocess.run(["g++", "-E", "-P", "-x", "c++", "-std=gnu++23", "-nostdinc",
                          "-DONLINE_JUDGE", "-"], input=s.encode(), capture_output=True, check=True)
    return re.findall(r'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[A-Za-z_]\w*|'''
                      r'''(?:0[xX][\dA-Fa-f]*(?:\.[\dA-Fa-f]*)?(?:[pP][+-]?\d+)?|'''
                      r'''(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)[uUlLfF]*|'''
                      r'''>>=|<<=|<=>|\.\.\.|->\*|::|->|\+\+|--|<=|>=|==|!=|&&|\|\||<<|>>|'''
                      r'''\+=|-=|\*=|/=|%=|\^=|&=|\|=|\.\*|##|\S''', out.stdout.decode())


def source_check(files):
    base = read(GALE).decode()
    ship = read(CAR + "CaravanQuayGale.cpp").decode()
    assert [x for x in base.splitlines() if x.startswith("#include")] == [
        x for x in ship.splitlines() if x.startswith("#include")]
    pre = files[BENCH + "independent/pre.json"]
    q = json.loads(pre)
    for n, obj in q["source_freeze"].items():
        assert sha(read(n) if n == GALE else files[n]) == obj["sha"]
    assert q["protocol"] == sha(files[PANEL + "CARAVAN-QUAY-PROTOCOL.md"])
    bench = constants(files[PANEL + "caravan_quay_bench.py"])
    obs = constants(files[PANEL + "caravan_quay_observer.py"])

    def body(role, observer):
        pay = bench["BARRIER"] if role == "discard" else bench["SETTLE"]
        inc = files[CAR + "loom.inc"].decode().replace("FOLIO_PAY", pay).replace("FOLIO_LOG", "")
        if role == "noop":
            inc = inc.replace("stage++;double st=cpu()", "stage++;return;double st=cpu()")
        s = base.replace("qt fX(zB", inc + "\nqt fX(zB").replace(
            "wv)bq::fZ(ah,cv,g8,qp zl}", "wv)bq::fZ(ah,cv,g8,qp);Folio::chase(hb,hh,af,qp);}}")
        j = s.rfind(";", 0, s.index("g8,hb=qq")) + 1
        s = s[:j] + "Folio::remember(af);" + s[j:]
        if observer:
            marker = "using PI=pair<int,int>;"
            put = "zv res=ak?bq::dz(ah):am;"
            s = s.replace(marker, marker + "\n" + obs["IN"])
            s = s.replace("ans=z,made++;", "{ans=z;made++;caravanSelected=sl;}")
            s = s.replace(obs["OLD"], obs["NEW"])
            s = s.replace(pay, pay + "u.ret=ah;" + ("u.written=hit>0;" if role == "active" else ""))
            s = s.replace(put, put + "Folio::carDump(res);")
        return s

    a, b = tokens(body("active", False)), tokens(ship)
    assert len(a) == len(b)
    renaming = dict(zip(a, b))
    assert len(renaming) == len(set(renaming.values()))
    assert [renaming[x] for x in a] == b
    renamed = {x: y for x, y in renaming.items() if x != y}
    assert all(x.isidentifier() and y.isidentifier() for x, y in renamed.items())
    checks = dict(macro_expanded_tokens=len(a), renamed_identifiers=renamed, pre_sha256=sha(pre),
                  prereg_utc=q["created"], module_sha256=sha(files[CAR + "loom.inc"]))
    for suffix in ("known-01", "source-observers", "old-pressure"):
        folder = BENCH + suffix + "/"
        plan = json.loads(files[folder + "plan.json"])
        assert plan["preregister"] == sha(pre)
        assert plan["schedule"] == q["exact_scope"]["caravan-quay-" + suffix]["schedule"]
        observer = suffix == "source-observers"
        for role, arm in plan["arms"].items():
            expected = GALE_SHA if role.startswith("native") else (
                CAR_SHA if role == "active" and not observer else sha(body(role, observer).encode()))
            assert arm["source_sha256"] == expected
        checks[suffix] = dict(plan_utc=plan["created"], plan_sha256=sha(files[folder + "plan.json"]),
                              raw_sha256=sha(files[folder + "raw.jsonl"]),
                              sha256={k: v["source_sha256"] for k, v in plan["arms"].items()})
    return checks


def inputs(files):
    """Only the reviewed development generator, pinned to its exact bytes. Data stays in memory."""
    script = files[INPUT + "generator.py"]
    assert sha(script) == GEN_SHA
    module = {"__file__": INPUT + "generator.py"}
    exec(compile(script.split(b"\ndef main():", 1)[0], "frozen-generator", "exec"), module)

    class Sink(io.StringIO):
        def __exit__(self, *args):
            pass

        @property
        def parent(self):
            return self

        def mkdir(self, **kwargs):
            pass

        def open(self, *args, **kwargs):
            return self

        def read_bytes(self):
            return self.getvalue().encode("ascii")

    module["Path"] = lambda x: x
    byname = {}
    for item in json.loads(files[INPUT + "dev-manifest.json"])["cases"]:
        target = Sink()
        module["gen"](item["family"], int(item["seed"]), item["n"], target)
        raw = target.read_bytes()
        assert sha(raw) == item["sha256"]
        byname[item["id"]] = raw
    assert len(byname) == 12
    for item in json.loads(files[INPUT + "matched-budget-pressure/manifest.json"])["cases"]:
        name = item["parent_case"]
        hd, rest = byname[name].split(b"\n", 1)
        assert sha(rest) == item["body_sha256"]
        var = next(x for x in item["variants"] if x["name"] == "cheap-plus-one")
        raw = hd.rsplit(b" ", 1)[0] + b" " + str(var["B"]).encode() + b"\n" + rest
        assert sha(raw) == var["input_sha256"]
        byname[name + "-cheap-plus-one"] = raw
    for n, b in files.items():
        if n.startswith(KIT + "pressure-births/") and n.endswith(".in.gz"):
            byname[Path(n).name[:-6]] = gzip.decompress(b)
    byname["three-chambers"] = gzip.decompress(files[DESIGN + "three-chambers.in.gz"])
    return byname
