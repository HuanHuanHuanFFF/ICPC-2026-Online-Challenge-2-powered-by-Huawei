"""Read-only audit of two existing primary ties. No words/weights are generated."""
import argparse
import hashlib
import json
from fractions import Fraction as F
from pathlib import Path
import sys

BASE = "evidence/price-loss/"
LEFT = BASE + "inverse-check/universal/low-cut/readback.json"
RIGHT = BASE + "inverse-check/universal/native/readback.json"
UP = BASE + "chords/rigidity/upper.json"
PRICE = BASE + "discrete-net/endpoints/four/"
SOURCES = {
    LEFT: "2e1b1bce9326556cbd5a93095ff9cf5d20bca857",
    RIGHT: "6f8d18e8eb081cfd71d265ef93df138647ba54f4",
    UP: "d8728fa5919fe91de5075470a6a8d3d77297619a",
    PRICE + "three.txt": "b036467e7d0ac99cc6948463f1b8d2937b4abf4d",
    PRICE + "four.txt": "8af944bf1eb03d919752cee364d3d4ae81adb655",
}
P_LEFT = (19316960090285, 4771325132413, 11950041400000)
P_RIGHT = (5397806981887, 3408073460273, 1260285812500)
O_LEFT, O_RIGHT = F(*P_LEFT[1:]), F(*P_RIGHT[1:])
NAMES = ("L", "H", "M")

def git_id(b):
    return hashlib.sha1(b"blob " + str(len(b)).encode() + b"\0" + b).hexdigest()

def sub(x, y):
    return x[0] - y[1], x[1] - y[0]

def outer_pair(x, places=45):
    f = 10**places
    def fmt(z):
        return ("-" if z < 0 else "") + f"{abs(z)//f}.{abs(z)%f:0{places}d}"
    return [fmt((x[0]*f).__floor__()), fmt((x[1]*f).__ceil__())]

def exp_minus(t):
    # Bound e^t by its positive terms and a geometric tail, then invert.
    assert 0 <= t < 2
    term = tot = F(1)
    for j in range(1, 82):
        term = term*t/j
        tot += term
    rest = (term*t/82) / (1-t/83)
    return 1/(tot+rest), 1/tot

def score(cgr, B, N):
    C, g, r = cgr
    s = 100*F(N-49900000+g, N)
    return tuple(s*x for x in exp_minus(F(C,B)+F(r,500000)))

def price_scores(cgrs, B, N, p):
    a,b,d = p
    return tuple(a*F(N-49900000+g,N)-b*F(c,B)-d*F(r,500000)
                 for c,g,r in cgrs)

def keep(cgrs, B, N, p):
    v = price_scores(cgrs,B,N,p)
    return ",".join(z for z,y in zip(NAMES,v) if y==max(v))

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument("--connector-records",action="store_true",
        help="verify the same five exact UTF-8 blobs in a JSON map on stdin")
    opt=parser.parse_args()
    if opt.connector_records:
        raw={k:v.encode() for k,v in json.loads(sys.stdin.readline()).items()}
    else:
        root=Path(__file__).resolve().parents[4]
        raw={k:(root/k).read_bytes() for k in SOURCES}
    assert {k:git_id(v) for k,v in raw.items()}==SOURCES
    orig=json.loads(raw[UP])
    left=json.loads(raw[LEFT])
    right=json.loads(raw[RIGHT])["final"]
    c0,c1,c2=orig["fee_tuple"]
    m0,_,w0,n0,a0=orig["grid"]["survivors"][0]
    den0=49900000
    exact_d=sub(score((c2,den0-w0+a0,m0),c1,n0),score((c1,den0,499000),c1,n0))
    dd=tuple(F(x) for x in orig["upper_bound"])
    assert dd[0] <= exact_d[0] <= exact_d[1] <= dd[1]
    cases=[("left",left,+1,3408089380295,55981615,P_LEFT),
           ("right",right,-1,3408073460273,55994284,P_RIGHT)]
    lists={n:[tuple(map(int,line.split())) for line in raw[PRICE+n+".txt"].decode().splitlines()]
           for n in ("three","four")}
    assert all(len(v)==98 and len(set(v))==98 for v in lists.values())
    assert all(O_LEFT <= F(b,d) <= O_RIGHT for v in lists.values() for a,b,d in v)
    kept={}
    funcs={}
    for name,d0,sign,B,N,p in cases:
        cgrs=tuple(tuple(x[k] for k in ("C","g","r")) for x in d0["readings"][:3])
        (cl,gl,rl),(ch,gh,rh),(cm,gm,rm)=cgrs
        A,W,D=gm-gl,gh-gl,ch-cl
        T, leftover=W*(cm-cl)-A*D,rm*W-499000*A
        assert 0<A<W and 0<cm-cl<D and 0==rl<rm<rh==499000
        assert sign*T>0 and F(*p[1:])*F(T,B)+F(leftover,500000)==0
        assert p[0]*F(W,N)==p[1]*F(D,B)+p[2]*F(499000,500000)
        case_scores=[score(x,B,N) for x in cgrs]
        for s,x in zip(case_scores,d0["readings"]):
            lo,hi=map(F,x["score"])
            assert lo <= s[0] <= s[1] <= hi
        L,H,M=case_scores
        assert L[1]<H[0]<H[1]<M[0]
        gap=sub(M,H)
        gap_over_d=sub(gap,exact_d)
        assert gap_over_d[0]>0
        captures={}
        for desc,li in lists.items():
            out=[(i+1,keep(cgrs,B,N,z)) for i,z in enumerate(li)]
            captures[desc]=[i for i,val in out if "M" in val.split(",")]
            assert len(captures[desc])==1 and li[captures[desc][0]-1]==p
            assert out[captures[desc][0]-1][1]=="L,H,M"
        low=(F(N*(ch-cm),B*(W-A)),F(N*(rh-rm),500000*(W-A)))
        high=(F(N*(cm-cl),B*A),F(N*(rm-rl),500000*A))
        funcs[name]=(low,high)
        kept[name]=dict(input_sha256=d0["raw"],word_file_sha256=d0["words"],B=B,N=N,
             c_g_r=dict(zip(NAMES,cgrs)),W=W,A=A,chord_cross_fee_numerator=T,
             chord_cross_risk_numerator=leftover,only_primary=tuple(p),
             primary_triplet_exact_quote=str(price_scores(cgrs,B,N,p)[0]),
             unique_capture_1based_by_archived_98_lists=captures,
             lost_champion_gap_M_minus_H=outer_pair(gap),
             excess_over_D=outer_pair(gap_over_d),
             reward_risk_case_lower_affine=list(map(str,low)),reward_risk_case_upper_affine=list(map(str,high)))
    lo,_ = funcs["right"]
    _,hi = funcs["left"]
    vals = []
    for omega in (O_LEFT,O_RIGHT):
        v = (lo[0]-hi[0])*omega+lo[1]-hi[1]
        assert v>0
        vals.append(dict(omega=str(omega),right_lower_minus_left_upper=str(v),decimal_enclosure=outer_pair((v,v))))
    print(json.dumps(dict(source_git_blobs=SOURCES,known_D=outer_pair(exact_d),
         archive_rows=kept,strict_separation_at_both_ends_of_allowed_omega=vals),ensure_ascii=False,indent=2,sort_keys=True))

if __name__=="__main__":
    main()
