"""Run the independent finite checks without changing the frozen evidence."""
from pathlib import Path
from tempfile import TemporaryDirectory
from hashlib import sha256
import json
import subprocess
import sys

from triples import RAW

HERE=Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise RuntimeError("Python assertions must be enabled")
    lines=(HERE/"sha256.txt").read_text(encoding="utf-8").splitlines()
    for line in lines:
        digest,name=line.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==digest, name
    print("OK",len(lines),"file hashes",flush=True)
    for name in ("color_audit","pair_law","triples","regions","count_bound","route_check"):
        actual=subprocess.check_output([sys.executable,"-B",HERE/(name+".py")],cwd=HERE)
        reference=json.loads((HERE/(name+".json")).read_bytes())
        assert json.loads(actual)==reference, name
        print("OK",name,flush=True)
    with TemporaryDirectory(dir=HERE,prefix="six-") as temp:
        exe=Path(temp)/"three.exe"
        subprocess.run(["g++","-std=c++17","-O2","-Wall","-Wextra",HERE/"three.cpp","-o",exe],
                       cwd=HERE,check=True)
        r=subprocess.run([exe],input=RAW,cwd=HERE,capture_output=True,check=True)
    top,tail=r.stdout.split(b"reverse_test")
    reverse,confirmed=tail.split(b"confirmed")
    for stem,content in (("three",top),("reverse",reverse),("confirmed",confirmed),("residual",r.stderr)):
        assert content.split()==(HERE/(stem+".txt")).read_bytes().split()
    print("OK all 20584000 six-tail changes and direct witnesses")


if __name__=="__main__":
    main()
