"""Rebuild the three finite tables and verify the independent enclosures agree."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

HERE=Path(__file__).resolve().parent


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    records=(HERE/"sha256.txt").read_text(encoding="utf-8").splitlines()
    for record in records:
        sha,name=record.split("  ",1)
        assert sha256((HERE/name).read_bytes()).hexdigest()==sha,name
    print("OK",len(records),"hashes")
    result={}
    for name in ("upper","planes","verify"):
        raw=subprocess.check_output([sys.executable,"-B",name+".py"],cwd=HERE)
        actual=json.loads(raw)
        assert actual==json.loads((HERE/(name+".json")).read_bytes()),name
        result[name]=actual
        print("OK",name)
    assert result["upper"]["upper_bound"]==result["verify"]["final"]["gap"]
    rows=result["verify"]["final"]["records"]
    assert result["upper"]["fee_tuple"]==[rows[i]["judge"]["cost"] for i in (0,1,3)]
    print("OK",sum(z["rows"] for z in result["planes"].values()),"scalar cases")
    print("OK",result["upper"]["upper_bound"])


if __name__=="__main__":
    main()
