"""Read the two frozen, self-generated development corpora. No solver calls."""
import csv
import io
import json
import os
import runpy
import subprocess
import sys
import tarfile
import tempfile
import zipfile
import zlib
from hashlib import sha256
from pathlib import Path


EVIDENCE = Path(__file__).resolve().parents[1]
STRUCT = EVIDENCE / "structural-discovery"
VALID = EVIDENCE / "validation"
PANEL = VALID / "closed-loop-panel"
CACHE = EVIDENCE.parent / "build/given-routes"
PROBES_SHA = "7dd2ec4c835e5c070c5fb05f654ebcb18672a2f6509fdf2e5f5347698bd87f6b"
H10_SHA = "5782f58b14fd3fb7ab5e813decca855a6b7eab4b077a3f62a964094d2c90be7a"
DEV_SHA = "6b41212c67681f631dbf0da4f35b02142c2720e3076af4c2ef446359ed82934e"
MANIFEST_SHA = "f224cf1bc427a29c7eccc39e7482d1b3ea40c7ef3b69ec7efa96d7b6d0e9b985"
RAW_SHA = "881a4a2b322d5bddcf5f668d544bb4d4bd3a79ac5daae15e23ff407f977643ea"
PARTS = (
    "86c1691151490952999d28954be087ea7c908272f8665e529e8f78f5c145f151",
    "9ca1276674aa60c0702532a094ec228968e90761ccab39ec863ab17572b4f3df",
    "2aad530a296e6a613405865e67642ce5c6b18881b711366a8f6a2d50de80ebf4",
)


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def verified(data, fingerprint):
    require(sha256(data).hexdigest() == fingerprint, f"expected SHA256 {fingerprint}")
    return data


def read_word(tokens):
    require(all(x.isdigit() and len(x) <= 10 for x in tokens), "bad unsigned output token")
    return tuple(map(int, tokens))


def dev_sources():
    # Read two specific, pinned members. Never extract a directory from a tarball.
    prefix = VALID / "recovery-kit/combined-source-and-evidence-1900.tar.gz"
    parts = [verified(Path(f"{prefix}.part{i:02}").read_bytes(), h)
             for i, h in enumerate(PARTS, 1)]
    with tarfile.open(fileobj=io.BytesIO(b"".join(parts))) as tar:
        root = "evidence/validation/paired-continuations/"
        gen = verified(tar.extractfile(root + "generator.py").read(), DEV_SHA)
        data = verified(tar.extractfile(root + "dev-manifest.json").read(), MANIFEST_SHA)
    return gen, {r["id"]: r for r in json.loads(data)["cases"]}


def h10_sources():
    gen = verified((STRUCT / "scripts/reference_generator.py").read_bytes(), H10_SHA)
    data = verified((STRUCT / "trailbank/raw/prefix_manifest.json").read_bytes(),
                    "792448b656060f18458986a0a6be06777bfc27ba2f16c7a49bbe14ed817657f1")
    return gen, {Path(r["graph"]).stem: dict(r, sha256=r["graph_sha"]) for r in json.loads(data)}


def prepare(dataset):
    """Regenerate only missing graph bytes from the original pinned generators."""
    if dataset == "probes":
        code, cases = h10_sources()
    elif dataset == "dev":
        code, cases = dev_sources()
    else:
        raise ValueError("dataset must be 'probes' or 'dev'")
    folder = CACHE / dataset
    folder.mkdir(parents=True, exist_ok=True)
    missing = [k for k in cases if not (folder / f"{k}.in").exists()]
    if missing:
        with tempfile.TemporaryDirectory(dir=folder) as tmp:
            script = Path(tmp) / "generator.py"
            script.write_bytes(code)
            if dataset == "probes":
                (Path(tmp) / "inputs").mkdir()
                subprocess.run([sys.executable, "-I", str(script)], cwd=tmp,
                               stdout=subprocess.DEVNULL, check=True)
                out = Path(tmp) / "inputs/h10-independent"
            else:
                out = Path(tmp)
                gen = runpy.run_path(str(script))["gen"]
                for k in missing:
                    r = cases[k]
                    gen(r["family"], int(r["seed"]), r["n"], out / f"{k}.in")
            for k in missing:
                src = out / f"{k}.in"
                data = src.read_bytes().replace(b"\r\n", b"\n")
                src.write_bytes(verified(data, cases[k]["sha256"]))
                src.replace(folder / src.name)
    return cases


def probe_rows(cases, path=None):
    """Use only recdata. Keep every transition and deduplicate only a repeated final .out."""
    path = Path(path or os.environ.get("CF2291A_PROBES", "E:/Download/CF2291A-probes.zip"))
    index = verified((STRUCT / "raw/archive_manifest.tsv").read_bytes(),
                     "81b1c478fd1ae29a9ec52c90a385f254da0421b8203dc42b8bf65158d6d8b0c6")
    hashes = {r["path"]: r["sha256"] for r in csv.DictReader(index.decode().splitlines(), delimiter="\t")}
    with zipfile.ZipFile(io.BytesIO(verified(path.read_bytes(), PROBES_SHA))) as z:
        for name, meta in cases.items():
            prefix = f"recdata/{meta['id']}."
            log, out = [verified(z.read(k), hashes[k]) for k in (prefix + "log", prefix + "out")]
            seq = [line.split()[2:] for line in log.splitlines() if line.startswith(b"REC ")]
            if out.split() != seq[-1]:
                seq.append(out.split())
            yield name, {str(i): (read_word(v), None) for i, v in enumerate(seq)}


def dev_rows(cases):
    """Recover the exact grid. The historical gzip lacks its trailer, by design here."""
    plan = json.loads(verified((PANEL / "fixed-recovery/plan.json").read_bytes(),
                               "e68816e04766aca3659ca640c1e53200a0e10b0c716bb428bc0f7ed845caa875"))
    raw = verified((PANEL / "raw-evidence-1700-02.tar.gz").read_bytes(), RAW_SHA)
    with tarfile.open(fileobj=io.BytesIO(raw)) as tar:
        root = "evidence/validation/closed-loop-panel/fixed-recovery/"
        old = verified(tar.extractfile(root + "old-truncated-exact.jsonl.gz").read(), plan["archive_sha256"])
        old = zlib.decompressobj(31).decompress(old)
        new = tar.extractfile(root + "new-raw.jsonl").read()
    require(old.endswith(b"\n") and len(old.splitlines()) == plan["known_rows"], "torn records")
    missing, overlap = ({tuple(x) for x in plan[k]} for k in ("missing_cells", "overlap"))
    grid, past = {}, {}
    for historical, buf in ((True, old), (False, new)):
        for line in buf.splitlines():
            r = json.loads(line)
            name, seed, arm = key = (r["case"], int(r["seed"]), int(r["arm"]))
            require(r["input_sha256"] == cases[name]["sha256"], key)
            require(r["binary_sha256"] == plan["replay_binary_sha256"], key)
            require(r["past_sha256"] == past.setdefault(name, r["past_sha256"]), key)
            require(r["budget"] == r["work"]["actual"] == r["work"]["requested"] == 15_000_000, key)
            if historical:
                word, report = r["words"]["final"], r["check"]["final"]
            else:
                word, report = r["final_word"], r["score"]
            row = (read_word(word.split()), report)
            if not historical and key in overlap:
                require(r["source"] == "new_overlap" and row == grid[key], key)
                overlap.remove(key)
                continue
            if not historical:
                require(r["source"] == "new_missing" and key in missing, key)
                missing.remove(key)
            require(key not in grid, key)
            grid[key] = row
    seeds = sorted({k[1] for k in grid})
    require(not missing and not overlap and len(seeds) == len(cases) == 12 and len(grid) == 432, "grid")
    for name in sorted(cases):
        yield name, {f"{s}:{a}": grid[name, s, a] for s in seeds for a in (1, 4, 6)}
