"""Read-only verification of the three explicit 500-task graphs and the fee-box grid."""
from hashlib import sha256
import gzip
import json
import subprocess
import sys

from native import HERE,fixture


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    lines=(HERE/"sha256.txt").read_text(encoding="utf-8").splitlines()
    for row in lines:
        digest,name=row.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==digest,name
    print("OK",len(lines),"file hashes")
    for name,flag in (("full",False),("adjusted",True)):
        data=gzip.decompress((HERE/("initial-"+name+".in.gz")).read_bytes())
        assert data==fixture(flag,initial=True)[0]
    print("OK initial two graphs")
    checks=[("certificate","certificate"),("grid","grid"),("staircheck","staircase")]
    if sys.argv[1:]==["--trial"]:
        checks.append(("terminal","trial"))
    for script,record in checks:
        raw=subprocess.check_output([sys.executable,"-B",script+".py"],cwd=HERE)
        assert json.loads(raw)==json.loads((HERE/(record+".json")).read_bytes()),record
        print("OK",record)


if __name__=="__main__":
    main()
