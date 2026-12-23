"""Read-only recurrence and attainment checks for each of the three possible position pairs."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

ROOT=Path(__file__).resolve().parent
SIBLING=ROOT.parent/"rigidity"


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    checks=(ROOT/"sha256.txt").read_text(encoding="utf-8").splitlines()
    for record in checks:
        digest,name=record.split("  ",1)
        assert sha256((ROOT/name).read_bytes()).hexdigest()==digest,name
    print("OK",len(checks),"file hashes",flush=True)
    saved={}
    for name in ("levels","readback"):
        saved[name]=json.loads((ROOT/(name+".json")).read_bytes())
        actual=json.loads(subprocess.check_output([sys.executable,"-B",name+".py"],cwd=ROOT))
        assert saved[name]==actual,name
        print("OK",name,flush=True)
    reference=json.loads((SIBLING/"verify.json").read_bytes())["final"]
    higher=json.loads((SIBLING/"upper.json").read_bytes())
    assert reference["gap"]==higher["upper_bound"]
    pairs=[[7,177]]
    for label,row in saved["readback"].items():
        pairs.append(row["positions"])
        assert row["gap"]==reference["gap"]
        for i in (0,1,3):
            expected=reference["records"][i]
            actual=row["records"][i]
            assert expected["judge"]==actual["judge"] and expected["score"]==actual["score"]
        print("OK",label,sum(g["rows"] for g in saved["levels"][label].values()),"scalar cases")
    assert sorted(pairs)==sorted(higher["first_two_hot_positions"])
    print("OK all three pairs",sorted(pairs))


if __name__=="__main__":
    main()
