"""Read-only verification for the two one-cell variants and their common thermal constraints."""
from pathlib import Path
from hashlib import sha256
import json
import subprocess
import sys

HERE=Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    files=(HERE/"sha256.txt").read_text(encoding="ascii").splitlines()
    for f in files:
        digest,name=f.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==digest,name
    print("OK",len(files),"hashes")
    all_rows={}
    for name,folder in (("touches",HERE.parent/"multiplicity"),("limits",HERE),
                        ("readback",HERE),("factors",HERE),("phases",HERE)):
        actual=json.loads(subprocess.check_output([sys.executable,"-B",name+".py"],cwd=folder))
        assert actual==json.loads((folder/(name+".json")).read_bytes()),name
        all_rows[name]=actual
        print("OK",name)
    check=all_rows["readback"]
    upper=json.loads((HERE.parent/"rigidity"/"upper.json").read_bytes())
    assert check["fixtures"]["one"]["gap"]==upper["upper_bound"]
    assert check["fixtures"]["flat"]["price_count"]==2**106+2
    assert all_rows["phases"]["gap_at_23601_through_25048"]==upper["upper_bound"]
    assert all_rows["phases"]["gap_at_0_through_23600"]==check["fixtures"]["flat"]["gap"]
    print("OK",sum(group["rows"] for group in all_rows["limits"].values()),"integer cases")
    print("OK",check["champions"],"champions",check["jump"])


if __name__=="__main__":
    main()
