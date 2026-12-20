"""Recheck both endpoint orders of the six archived inputs."""
from hashlib import sha256
from pathlib import Path
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[3]/"given-routes"))
from given_routes import Graph
from native_input import native_bytes


def endpoints(case):
    file=HERE/f"r{case['r']}.in.gz"
    raw=gzip.decompress(file.read_bytes())
    digest=sha256(raw).hexdigest()
    assert digest==case["input_sha256"]
    v=tuple(range(1,501))
    x=tuple((i^1)+1 for i in range(500))
    assert native_bytes(raw,v)==native_bytes(raw,x)==(raw,(0,0))
    g=Graph.parse(raw)
    low,high=g.judge(v),g.judge(x)
    assert low.legal and high.legal and high.score>low.score
    return dict(file=file.name,sha256=digest,V=str(low.score),X=str(high.score))


if __name__=="__main__":
    records=json.loads((HERE/"family.json").read_text(encoding="utf-8"))
    chosen=[c for c in records if c["k"]==250]
    result=[endpoints(max((c for c in chosen if c["r"]==r),key=lambda c:c["d"]))
            for r in range(5,11)]
    print(json.dumps(result,indent=2))
