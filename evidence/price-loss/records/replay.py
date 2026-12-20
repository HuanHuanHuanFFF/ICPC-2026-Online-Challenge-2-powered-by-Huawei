"""Only replay archived data and finite score comparisons. No optimizers."""
from hashlib import sha256
from pathlib import Path
import argparse
import subprocess
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
PRIMARY=("measure","universal","scarcity","limits","subsets","windows","count","impact","panels","tails",
         "oneedge","anycell")
READBACK=("verify","verify_subsets","verify_tails","verify_cell","physical","double","natural","cell_witness")


def digests():
    listed=set()
    for line in (HERE/"SHA256SUMS").read_text(encoding="utf8").splitlines():
        h,rel=line.split("  ",1)
        p=(ROOT/rel).resolve()
        assert ROOT in p.parents and p not in listed
        assert sha256(p.read_bytes()).hexdigest()==h,rel
        listed.add(p)
    assert all(p in listed for p in HERE.iterdir()if p.is_file()and p.name!="SHA256SUMS")
    print("Digest entries",len(listed),flush=True)


def run(name,*args):
    print(name,flush=True)
    result=subprocess.run([sys.executable,"-B","-X","utf8",str(HERE/(name+".py")),*args],
                          cwd=ROOT,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    text=result.stdout.decode("utf8",errors="replace").splitlines()
    if result.returncode:
        print("\n".join(text[-30:]))
        result.check_returncode()
    if text:
        print(text[-1][:300],flush=True)


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep assertions enabled")
    p=argparse.ArgumentParser()
    p.add_argument("--all",action="store_true",help="also recompute primary summaries")
    p.add_argument("--local",type=Path,help="replay the complete local archival inputs with this historical probe zip")
    options=p.parse_args()
    digests()
    if options.all:
        for name in PRIMARY:
            run(name)
    for name in READBACK:
        if name=="physical" and options.local:
            run(name,"--local",str(options.local.resolve()),"--incidence","--cells")
        elif name=="natural" and options.local:
            run(name,"--local")
        else:
            run(name)
    print("Verified")
