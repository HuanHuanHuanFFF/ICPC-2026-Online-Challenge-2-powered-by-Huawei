"""Rebuild only the pinned inputs and exact certificates of this directory."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

ROOT=Path(__file__).resolve().parent
REBUILD=["make.py","minimum/make.py","risk/make.py","risk/lower.py","maximum/make.py"]
CHECKS={"lower_bound":"lower_bound","upper_bound":"upper_bound","check":"check",
        "extreme_check":"extreme"}


def verify():
    complete=set()
    for manifest in ("SHA256SUMS","UPSTREAM_SHA256SUMS"):
        entries=(ROOT/manifest).read_text(encoding="ascii").splitlines()
        for line in entries:
            expected,name=line.split("  ",1)
            assert sha256((ROOT/name).read_bytes()).hexdigest()==expected,name
            if manifest=="SHA256SUMS":
                complete.add(name)
        print(manifest,len(entries),"OK",flush=True)
    assert complete=={p.relative_to(ROOT).as_posix()
                      for folder in (ROOT,ROOT/"minimum",ROOT/"maximum",ROOT/"risk")
                      for p in folder.iterdir() if p.is_file() and p.name!="SHA256SUMS"}


def run(name):
    path=ROOT/name
    return subprocess.check_output([sys.executable,"-B",path.name],cwd=path.parent)


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("enable assertions")
    cli=argparse.ArgumentParser()
    cli.add_argument("--hash",action="store_true")
    flags=cli.parse_args()
    verify()
    if not flags.hash:
        for name in REBUILD:
            print(name,run(name).decode("ascii").strip(),flush=True)
        for name,record in CHECKS.items():
            expected=json.loads((ROOT/(record+".json")).read_bytes())
            assert json.loads(run(name+".py"))==expected,name
            print(name,record+".json","OK",flush=True)
        verify()
