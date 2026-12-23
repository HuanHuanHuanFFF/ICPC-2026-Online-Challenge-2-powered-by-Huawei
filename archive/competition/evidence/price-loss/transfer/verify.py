"""Replay the fixed arithmetic certificates. Run with -B and normal assertions."""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

HERE=Path(__file__).resolve().parent
INPUTS=("channel.py","stripe.py","five.py","ten.py","thin.py","reserve.py")
SMALL={"bound":"bound","precision":"precision","direct":"direct","frontier":"frontier","thin_check":"thin"}
ALL={"curve":"curve","chains":"chains","five_check":"five","ten_check":"ten",
     "reserve_check":"reserve","recorded":"recorded","measure":"measure","reserve_measure":"reserve_measure"}


def digest(path):
    return sha256(path.read_bytes()).hexdigest()


def verify():
    files=set()
    for named in ("SHA256SUMS","UPSTREAM_SHA256SUMS"):
        lines=(HERE/named).read_text(encoding="ascii").splitlines()
        for line in lines:
            expected,rel=line.split("  ",1)
            assert digest(HERE/rel)==expected,rel
            if named=="SHA256SUMS":
                files.add(rel)
        print(named,len(lines),"OK",flush=True)
    assert files=={p.name for p in HERE.iterdir() if p.is_file() and p.name!="SHA256SUMS"}


def launch(script):
    return subprocess.check_output([sys.executable,"-B",script],cwd=HERE)


def main():
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--full",action="store_true",help="include all j and physical receiver word replays")
    parser.add_argument("--hash",action="store_true",help="check only byte fingerprints")
    args=parser.parse_args()
    verify()
    if not args.hash:
        for script in INPUTS:
            launch(script)
            print(script,"physical bytes OK",flush=True)
        reports=dict(SMALL)
        if args.full:
            reports.update(ALL)
        for script,output in reports.items():
            observed=json.loads(launch(script+".py"))
            wanted=json.loads((HERE/(output+".json")).read_bytes())
            assert observed==wanted,output
            print(script,"matches",output+".json",flush=True)
        verify()


if __name__=="__main__":
    main()
