"""Reproduce only the fixed two-support and critical-price certificates."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

HERE=Path(__file__).resolve().parent
SCRIPTS={"bound_two":"bound_two","pair_check":"pair","support":"support",
         "third_check":"third","menu_check":"menus","closed":"closed"}


def check():
    group=set()
    for name in ("SHA256SUMS","UPSTREAM_SHA256SUMS"):
        lines=(HERE/name).read_text(encoding="ascii").splitlines()
        for line in lines:
            digest,rel=line.split("  ",1)
            assert digest==hashlib.sha256((HERE/rel).read_bytes()).hexdigest(),rel
            if name=="SHA256SUMS":
                group.add(rel)
        print(name,len(lines),"OK",flush=True)
    assert group=={f.name for f in HERE.iterdir() if f.is_file() and f.name!="SHA256SUMS"}


def run(script):
    return subprocess.check_output([sys.executable,"-B",script+".py"],cwd=HERE)


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("enable assertions")
    cli=argparse.ArgumentParser()
    cli.add_argument("--hash",action="store_true")
    check()
    if not cli.parse_args().hash:
        for gen in ("pair","third","unique","menus"):
            run(gen)
            print(gen,"fixed inputs OK",flush=True)
        for script,out in SCRIPTS.items():
            assert json.loads(run(script))==json.loads((HERE/(out+".json")).read_bytes()),out
            print(script,out+".json","OK",flush=True)
        check()
