"""Default replay needs the tracked archives only. --local also verifies untracked originals."""
import argparse
from decimal import Decimal,localcontext
import json
from analysis import audit
from validate import HERE,ROOT,OTHER,dataset,sha


def check(name,obj,write):
    b=(json.dumps(obj,default=str,sort_keys=True,indent=2)+"\n").encode()
    if write:
        (HERE/name).write_bytes(b)
    assert (HERE/name).read_bytes()==b,name
    print(name,sha(b))


def main():
    if not __debug__:
        raise RuntimeError("Verification requires Python without -O")
    parser=argparse.ArgumentParser()
    parser.add_argument("--local",action="store_true",help="check the old development files, outputs and CSVs")
    parser.add_argument("--write",action="store_true",help="replace only this audit's own three summaries")
    args=parser.parse_args()
    assert not args.write or args.local
    meta,cases=dataset(args.local)
    keys=["routes","distinct","pairs","corners","over_budget","with_seam","dips"]
    summary={k:sum(x[k]for x in cases) for k in keys}
    assert [summary[k]for k in keys]==[312,273,216,12961,0,90,27]
    print(len(cases),"inputs",summary)
    src=[OTHER/u for u in ("PLAN.md","family.py","records.py","calibration.py","routes.json.gz",
                            "structure.tsv","calibration.tsv")]
    src.extend(HERE.parent/"crosscheck"/u for u in ("pairs.tsv","physical.tsv","holdout.tsv"))
    src.append(ROOT/"evidence/receipt-audit/observed.py")
    inputs={p.relative_to(ROOT).as_posix():sha(p.read_bytes())for p in src}
    check("inputs.json",dict(sources=inputs,cases=cases,counts=summary),args.write)
    if args.local:
        check("provenance.json",meta,args.write)
    with localcontext() as ctx:
        ctx.prec=80
        results=audit()
    check("results.json",results,args.write)


if __name__=="__main__":
    main()
