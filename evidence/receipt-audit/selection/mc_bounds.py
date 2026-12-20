"""A simultaneous upper bound for simulation means. Not a population-level test."""
from pathlib import Path
from math import log, sqrt
import json
import gzip
import sys

HERE=Path(__file__).resolve().parent


def calculate():
    data=json.loads(gzip.decompress((HERE/"comparisons.json.gz").read_bytes()))
    results=json.loads((HERE/"results.json").read_bytes())["four"]
    shapes=[s for s,v in json.loads(gzip.decompress((HERE/"types.json.gz").read_bytes()))]
    def radius(row):
        # At most 1 + the number of second-layer transpositions on each path.
        def maximum(i):
            shape=shapes[data["profiles"][i]["type_id"]]
            return 1+sum((m-1)//2 for m in shape)
        return min(map(maximum,row["indices"]))/row["accepted"]
    out={}
    for arm in ("discard","active","both"):
        rows=[r for r in data["four"] if r["matched"] and (arm=="both" or r["arm"]==arm)]
        assert all(x["union"]>8 for x in rows)
        for tag,group in (("matched",rows),("strict",[r for r in rows if r["all_improve"]]),
                          ("activity_up",[r for r in rows if r["both_activity_improve"]]),
                          ("uncapped",[r for r in rows if r["trials"]<1048576])):
            maximum=max(map(radius,group))
            a=maximum*log(3600)
            key=arm+"_"+tag
            out[key]=dict(maximum=maximum, groups=len(group), stats={})
            for j,name in enumerate(("common","physical","protected"),4):
                x=sum(r["joint_sum"][j]/r["accepted"] for r in group)
                observed=sum(r[name] for r in group)
                check=results[key]["joint"]["cells"][name]
                assert x==check["expected"] and observed==check["observed"]
                upper=x+a+sqrt(a*a+2*a*x)
                out[key]["stats"][name]=dict(observed=observed, estimate=x, upper=upper)
    assert sum(len(x["stats"])for x in out.values())==36
    return out


if __name__=="__main__":
    result=calculate()
    b=(json.dumps(result,sort_keys=True,indent=2)+"\n").encode()
    file=HERE/"mc_bounds.json"
    if "--write" in sys.argv:
        file.write_bytes(b)
    assert file.read_bytes()==b
    print("36 Monte Carlo comparisons checked")
    for arm in ("discard","active","both"):
        print(arm,result[arm+"_matched"])
