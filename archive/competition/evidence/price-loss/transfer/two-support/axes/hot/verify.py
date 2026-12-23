"""Read-only reproduction of the short fixed-pattern certificates."""
from pathlib import Path
from hashlib import sha256
import argparse
import json
import subprocess
import sys
HERE=Path(__file__).resolve().parent


def hashes():
    for name in ("SHA256SUMS","UPSTREAM_SHA256SUMS"):
        lines=(HERE/name).read_text(encoding="ascii").splitlines()
        for line in lines:
            sha,path=line.split("  ",1)
            assert sha256((HERE/path).read_bytes()).hexdigest()==sha,path
        print(name,len(lines),"OK",flush=True)


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("enable assertions")
    cli=argparse.ArgumentParser()
    cli.add_argument("--hash",action="store_true")
    hashes()
    if not cli.parse_args().hash:
        raw=subprocess.check_output([sys.executable,"-B","contact.py"],cwd=HERE)
        report=json.loads(raw)
        assert report==json.loads((HERE/"contact.json").read_bytes())
        assert {tuple(v["pattern"][:2])for v in report.values()}=={(3,5),(4,3)}
        print("physical pattern count",len(report),"OK",flush=True)
        hashes()
