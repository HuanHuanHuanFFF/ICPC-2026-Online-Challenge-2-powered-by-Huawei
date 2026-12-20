"""Run the independent checks on the archived pairs. No solvers are built or run."""
import argparse
import gzip
import json
import subprocess
import tempfile
from pathlib import Path

from pairs import ROOT, HERE, OLD, records, additions, profile, sha, read
from tally import counts, old_check, compare, summarize
from blocks import analyze, drop


def serialize(obj):
    return (json.dumps(obj, ensure_ascii=False, sort_keys=True, separators=(",", ":")) + "\n").encode()


def recount(shapes):
    extras = sorted({drop(s,j) for s in shapes for j in range(1, s.count(3)+1)}
                    - set(shapes) - {()})
    tmp = ROOT / "build/chronicle-check"
    tmp.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=tmp) as folder:
        exe = Path(folder) / "condition.exe"
        subprocess.run(["g++", "-std=c++17", "-O2", str(HERE/"condition.cpp"), "-o", str(exe)], check=True)
        result = {}
        for batch, secondary in ((shapes, False), (extras, True)):
            z = "".join(f"{i} {len(s)} " + " ".join(map(str,s)) + "\n" for i,s in enumerate(batch))
            command = [str(exe)] + (["--moments"] if secondary else [])
            body = subprocess.run(command, check=True, capture_output=True, input=z.encode()).stdout
            result.update(counts(body, batch, secondary))
    return serialize([[s,v] for s,v in sorted(result.items())])


def verify(archive, force, write):
    if not __debug__:
        raise RuntimeError("Requires Python without -O")
    assert not write or force
    metadata = {}
    old = [profile(*x) for x in records(archive)]
    new = [profile(*x) for x in additions(metadata)]
    assert len(old)==145 and len(new)==294
    shapes = sorted({x["shape"] for x in old+new})
    output = HERE / "types.json.gz"
    if force:
        generated = recount(shapes)
        if write:
            output.write_bytes(gzip.compress(generated, mtime=0))
        assert generated == gzip.decompress(output.read_bytes())
    data = gzip.decompress(output.read_bytes())
    table = {tuple(key): v for key, v in json.loads(data)}
    small = analyze(old, new, table)
    results = dict(source=metadata, old_check=old_check(old, table), old=summarize(old, table),
                   new=compare(new, table), shapes=len(shapes), types=len(table),
                   types_raw_sha256=sha(data), small_exact=small, archive=sha(archive.read_bytes()),
                   old_manifest=sha(read(OLD+"archive_manifest.tsv")))
    cases = results["new"]["by_case"].values()
    wins = lambda name: sum(a["H"][name] > a["P"][name] for a in cases)
    results["case_signs"] = {key: wins(key) for key in ("excess_short", "excess_per_100_active",
                                                       "excess_short_axis", "residual_short")}
    for x in old + new:
        x["type_id"] = shapes.index(x.pop("shape"))
    results["shape_order"] = shapes
    for filename, b in [("pairs.jsonl.gz", b"".join(map(serialize,old+new))),
                        ("results.json", (json.dumps(results, indent=2, sort_keys=True)+"\n").encode())]:
        dest = HERE / filename
        if write:
            dest.write_bytes(gzip.compress(b, mtime=0) if filename.endswith(".gz") else b)
        existing = dest.read_bytes()
        assert (gzip.decompress(existing) if filename.endswith(".gz") else existing) == b
        print(filename, sha(existing))
    print("types.json.gz", sha(output.read_bytes()))
    print(len(old), "REC pairs", len(new)//2, "additional paired stages,",
          len(shapes), "observed types,", len(table), "including reduced types")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("archive", type=Path)
    parser.add_argument("--recount", action="store_true", help="build the finite counting checker and recalculate its table")
    parser.add_argument("--write", action="store_true", help="also refresh this directory's derived tables")
    args = parser.parse_args()
    verify(args.archive, args.recount, args.write)
