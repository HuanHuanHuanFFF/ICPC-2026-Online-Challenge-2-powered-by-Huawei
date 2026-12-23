"""Read-only replay of all three fixed input graphs and the relaxed all-word bounds."""
from hashlib import sha256
from pathlib import Path
import json
import subprocess
import sys

HERE=Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    hashes=(HERE/"sha256.txt").read_text(encoding="ascii").splitlines()
    for record in hashes:
        digest,name=record.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==digest,name
    print("OK",len(hashes),"hashes")
    allrows={}
    for name in ("touches","uniform","audit"):
        observed=json.loads(subprocess.check_output([sys.executable,"-B",name+".py"],cwd=HERE))
        assert observed==json.loads((HERE/(name+".json")).read_bytes()),name
        allrows[name]=observed
        print("OK",name)
    limit=json.loads((HERE.parent/"rigidity"/"upper.json").read_bytes())["upper_bound"]
    audit=allrows["audit"]
    assert audit["fixtures"]["one"]["gap"]==limit
    assert audit["fixtures"]["flat"]["visible_count"]==2**80+2
    assert audit["one_cell"]==[[16,19,23600,23601]]
    print("OK",sum(r["rows"] for r in allrows["uniform"].values()),"integer cases")
    print("OK",audit["champions"],"champions",audit["gap_jump"])


if __name__=="__main__":
    main()
