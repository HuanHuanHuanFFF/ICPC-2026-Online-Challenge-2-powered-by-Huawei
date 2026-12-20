"""Endpoint arithmetic combining the cited whole-domain theorems, not a re-proof of them."""
from fractions import Fraction as F
from hashlib import sha256
import gzip
import json
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
UP=HERE.parent/"inverse-check"/"universal"
sys.path[:0]=[str(HERE.parents[1]/"given-routes"),str(UP.parent)]
from given_routes import Graph
from native_input import native_bytes
from enclosure import score,difference,interval


def upstream(folder,words,input_name="final.in.gz"):
    raw=gzip.decompress((UP/folder/input_name).read_bytes())
    routes=(UP/folder/words).read_bytes()
    g=Graph.parse(raw)
    assert g.n==500
    observed=[]
    for line in routes.splitlines()[:3]:
        w=list(map(int,line.split()))
        assert native_bytes(raw,w)==(raw,(0,0))
        v=g.judge(w)
        assert v.legal
        observed.append(v)
    l,h,m=observed
    scores=[score(g.Q+v.G,g.Q+49900000,v.C,g.B,v.R)for v in observed]
    assert scores[0][1]<scores[1][0]<scores[1][1]<scores[2][0]
    G=h.G-l.G
    A=m.G-l.G
    assert 0<A<G
    dc=G*(m.C-l.C)-A*(h.C-l.C)
    dr=G*(m.R-l.R)-A*(h.R-l.R)
    boundary=-F(dr*g.B,500000*dc)
    gap=difference(scores[2],scores[1])
    summary=dict(input_sha=sha256(raw).hexdigest(),route_file_sha=sha256(routes).hexdigest(),
                 weighted_cost=dc,weighted_risk=dr,boundary=str(boundary),loss=interval(gap,36))
    return summary,boundary,gap


def main():
    low,a,dl=upstream("large-native","words.txt")
    high,b,dh=upstream("native","final.txt")
    assert a==F(71569018928883,116495437000000) and (low["weighted_cost"],low["weighted_risk"])==(232990874,-21)
    assert b==F(3408073460273,1260285812500) and (high["weighted_cost"],high["weighted_risk"])==(-20164573,8)
    baseline=difference(score(24224741,55994284,1171086248851,3408073460267,171466),
                        score(1,1,1,1,499000))
    assert dl[0]>dh[1] and dh[0]>baseline[1]
    intervals={}
    for file in ("certificate.json","certificate500.json","middle.json"):
        for name,table in json.loads((HERE/file).read_bytes()).items():
            u,v=map(F,table["roots"])
            assert a<u<1<v<b
            assert min(F(table[tag][0])for tag in ("both_sides","right_only"))>dl[1]
            intervals[name]=(u,v)
    bottom=max(v[0]for v in intervals.values())
    top=min(v[1]for v in intervals.values())
    assert F("0.846")<bottom==intervals["D"][0]<1<top==intervals["E"][1]<F("1.270")
    assert F(3,8)<a<bottom and top<b
    output=dict(baseline=interval(baseline,36),low=low,high=high,
                compulsory_middle=[str(bottom),str(top)],two_ratio_excess=interval(difference(dh,baseline),36))
    raw=(json.dumps(output,indent=2,sort_keys=True)+"\n").encode()
    path=HERE/"necessary.json"
    if "--record" in sys.argv and not path.exists():
        with path.open("xb")as f:
            f.write(raw)
    assert path.read_bytes()==raw
    print(raw.decode(),sha256(raw).hexdigest())
    low0,t,dl0=upstream("low-cut","words.txt","left.in.gz")
    assert t==F(4771325132413,11950041400000) and t<a
    assert (low0["weighted_cost"],low0["weighted_risk"])==(358501242,-21)
    assert baseline[1]<dl0[0] and dl0[1]<dh[0]
    add=json.loads((HERE/"refined.json").read_bytes())["F"]
    left,right=map(F,add["roots"])
    assert min(F(add[k][0])for k in ("both_sides","right_only"))>dl[1]
    assert t<F(2,5)<left<bottom<1<right<F(243,200)<top
    second=dict(sharper_low=low0,compulsory_middle=[str(bottom),str(right)])
    target=HERE/"refinement.json"
    raw=(json.dumps(second,indent=2,sort_keys=True)+"\n").encode()
    if "--record" in sys.argv and not target.exists():
        with target.open("xb")as f:
            f.write(raw)
    assert target.read_bytes()==raw
    print(raw.decode(),sha256(raw).hexdigest())


if __name__=="__main__":
    if not __debug__:
        raise RuntimeError("Keep arithmetic checks enabled")
    main()
