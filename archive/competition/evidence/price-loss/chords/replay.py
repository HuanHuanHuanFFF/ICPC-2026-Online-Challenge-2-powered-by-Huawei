"""Read-only replay of the seven explicit inputs and the neighboring integer certificate."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import json
import subprocess
import sys

ROOT=Path(__file__).resolve().parent
REVIEW=ROOT.parent/"chords-review"


def main():
    if not __debug__:
        raise RuntimeError("Python assertions are required")
    files=(ROOT/"sha256.txt").read_text(encoding="utf-8").splitlines()
    for line in files:
        expected,name=line.split("  ",1)
        assert sha256((ROOT/name).read_bytes()).hexdigest()==expected, name
    print("OK",len(files),"frozen hashes",flush=True)
    for program,options,stem in [("check",[],"check"),("check",["--refined"],"refined"),
                                 ("fine",[],"fine"),("extreme",[],"extreme"),("bound",[],"bound")]:
        raw=subprocess.check_output([sys.executable,"-B",program+".py",*options],cwd=ROOT)
        assert json.loads(raw)==json.loads((ROOT/(stem+".json")).read_bytes()),stem
        print("OK",stem,flush=True)
    source=("import json, enclosures, receipts; enclosures.fee(); enclosures.envelope(); "
            "print(json.dumps(receipts.run()))")
    raw=subprocess.check_output([sys.executable,"-B","-c",source],cwd=REVIEW)
    table=json.loads(raw)
    assert table==json.loads((REVIEW/"receipts.json").read_bytes())
    sample=json.loads((ROOT/"extreme.json").read_bytes())
    low,high,champion=(r["judge"] for r in sample["records"])
    deficit,budget,(s,t)=table["strict_survivor"]
    row,=[r for r in table["receipts"] if r["u"]==deficit]
    assert (row["low"],row["span"],row["excess"],budget)==(
        low["cost"],high["cost"]-low["cost"],champion["cost"]-low["cost"],champion["budget"])
    left,right=map(F,sample["exact_gap_interval"])
    assert F(table["goal"])<left<=F(s)<=F(t)<=right
    print("OK unique limiting integer data agree with actual native fixture",s,t,flush=True)


if __name__=="__main__":
    main()
