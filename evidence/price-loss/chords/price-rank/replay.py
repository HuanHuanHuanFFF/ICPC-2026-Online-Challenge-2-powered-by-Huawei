"""Verify the scalar price curve, the fixed menus, and the one-seat full-domain change."""
from pathlib import Path
from hashlib import sha256
import json
import subprocess
import sys

HERE=Path(__file__).resolve().parent
RIGID=HERE.parent/"rigidity"


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    checks=(HERE/"sha256.txt").read_text(encoding="ascii").splitlines()
    for line in checks:
        digest,name=line.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==digest,name
    print("OK",len(checks),"file hashes")
    rows={}
    for program,target,root in (("lattice","lattice",HERE),("read_menu","menu",HERE),
                                ("extra","extra",HERE),("planes","planes",RIGID)):
        observed=json.loads(subprocess.check_output([sys.executable,"-B",program+".py"],cwd=root))
        assert observed==json.loads((root/(target+".json")).read_bytes()),target
        rows[target]=observed
        print("OK",target)
    exact=json.loads((RIGID/"upper.json").read_bytes())["upper_bound"]
    assert rows["menu"]["final"]["gap"]==rows["menu"]["earlier"]["gap"]==exact
    assert rows["menu"]["final"]["rows"]["L2"]["loss"]==rows["extra"]["swapped"]["L2"]["loss"]==80
    print("OK first 0, second 17, next at least 80")
    print("OK totals 62 and 80")


if __name__=="__main__":
    main()
