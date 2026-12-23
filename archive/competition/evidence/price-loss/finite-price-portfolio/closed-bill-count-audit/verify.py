"""Only re-read fixed score bills and check archived inequality corners."""
import argparse
import hashlib
import json
from fractions import Fraction as F
from math import comb
from pathlib import Path
import sys

P="evidence/price-loss/"
S=P+"transfer/two-support/"
SUP=S+"support.json"
CLOSED=S+"closed.json"
EXT=S+"axes/extreme.json"
UPPER=S+"axes/upper_bound.json"
FAN=P+"chords/fan/readback.json"
SOURCES={SUP:"db762824927bcfe42cad3583df4fe3b3684cca29",
         CLOSED:"045569ff59747a0ce7249d25bedc805dccad278d",
         EXT:"f9914d7325042f1b1abc03e4ded4d78b49013215",
         UPPER:"1100dce68643a5764a4fae14f0b2d6f286053601",
         FAN:"a573269f39ed922802f79dfb8a06dc31e13354dd"}

def git_id(b):
    return hashlib.sha1(b"blob "+str(len(b)).encode()+b"\0"+b).hexdigest()

def show(x,d=45):
    k=10**d
    def fmt(i):
        return ("-" if i<0 else "")+f"{abs(i)//k}.{abs(i)%k:0{d}d}"
    return [fmt((x[0]*k).__floor__()),fmt((x[1]*k).__ceil__())]

def e_minus(t):
    assert 0<=t<2
    a=s=F(1)
    for i in range(1,71):
        a=a*t/i
        s+=a
    tail=(a*t/71)/(1-t/72)
    return 1/(s+tail),1/s

def sub(x,y):
    return x[0]-y[1],x[1]-y[0]

def run(src):
    assert {p:git_id(v)for p,v in src.items()}==SOURCES
    cld,sup,allhigh,upper,fan=(json.loads(src[p]) for p in (CLOSED,SUP,EXT,UPPER,FAN))
    low,high,mid,side=cld["physical"]["scores"]
    CL,gL,rL,_=low
    B,gH,rH,_=high
    N,Q,I=55994284,6094284,499000
    assert (CL,gL,rL,B,gH,rH,side[:3])==(10118764,1498912,0,3408073460267,49900000,I,[10118764,12066282,436000])
    D,W=B-CL,gH-gL
    eta,beta,q=F(D,B),F(I,500000),1-F(W,N)
    alpha=F(sup["alpha"])
    xe,ye=F("0.093846754175286497"),F("0.796716762559873406")
    unit=49913*9997
    def phi(x,y):
        return sub(e_minus(eta*(1-x)+beta*(1-y)),(q+(1-q)*(alpha*x+(1-alpha)*y),)*2)
    def box(x0,x1,y0,y1):
        assert x0<=x1 and y0<=y1
        ans=[]
        for x in (x0,x1):
            for y in (y0,y1):
                d=phi(x,y)
                assert d[1]<0
                ans.append(dict(x=str(x),y=str(y),strict_slack=show((-d[1],-d[0]))))
        return ans
    # Same inputs as the archived CLOSED/axes proofs; no price or word is constructed.
    boxes={f"F={f}":box(F(unit*f,D),xe,ye,F(f+14,499))for f in (384,466)}
    boxes["F_at_least_467_r_at_most_480000"]=box(F(unit*467,D),xe,ye,F(480000,I))
    dmax=upper["high"]["max_price_extra"]
    boxes["fee_near_upper_r_at_most_498951"]=box(F(dmax,D),xe,ye,F(498951,I))
    prior_hi=sup["cost_increment_upper"]-575
    assert prior_hi==319835610552
    assert 641*500000000-870000*486-13840000>prior_hi
    assert 639*500000000+1513<dmax
    assert 640*500000000-870000*173-13840000>prior_hi
    assert 485+174>640
    assert 640*500000000-870000*485-(50000-87)+24==dmax
    vmax=tuple(N*u-Q for u in e_minus(eta*(1-F(dmax,D))))
    assert vmax[0].__floor__()==vmax[1].__floor__()==16529991
    assert dmax+CL==319588118875
    assert unit*467==cld["structural"]["only_three_min_delta"]
    least_r=sup["risk_min"]
    min_types=lambda r: 2+(r+3999)//4000
    assert min_types(least_r)==102 and min_types(side[2])==111
    two_cases={d["name"]:d for d in allhigh if d["name"] in ("edge","high")}
    assert two_cases["edge"]["F"]==467
    hi=two_cases["high"]
    assert hi["F"]==640 and hi["rows"][3][1:4]==[319588118875,16529991,499000]
    fi=fan["fixtures"]["flat"]
    def v(w):
        return (w["judge"]["cost"],w["g"],w["judge"]["risk_milli"])
    l,h,u,z=(fi["records"][k]for k in ("L","H","U","low_89"))
    p0,p1,p2,p3=map(v,(l,h,u,z))
    assert p1[0]!=p0[0]==p2[0]==p3[0] and p0!=p2
    w=F(89,217)
    assert tuple((1-w)*a+w*b for a,b in zip(p0,p2))==p3
    assert fi["price_count"]==(1<<106)+2 and fi["best_price_ties"]==comb(106,89)
    fs=lambda row:tuple(100*F(Q+row[1],N)*x for x in e_minus(F(row[0],B)+F(row[2],500000)))
    ls,hs,us,zs=map(fs,(p0,p1,p2,p3))
    assert hs[0]>max(ls[1],us[1]) and zs[0]>hs[1]
    assert all(F(old["score"][0])<=new[0]<=new[1]<=F(old["score"][1])
               for old,new in zip((l,h,u,z),(ls,hs,us,zs)))
    return dict(sources=SOURCES,unchanged_corner_boxes=boxes,
      closed_equal_loss_min_fee=dict(generic_risk_lower=least_r,different_risk_levels_at_pure_fee_at_least=min_types(least_r)-1,
         all_distinct_closed_bills_at_least=min_types(least_r),archived_input_sha256=cld["physical"]["sha"],
         archived_third_risk=side[2],archived_closed_distinct_bills_at_least=min_types(side[2])),
      closed_exactly_three_bill_profiles=dict(hot_before_cold_min=467,hot_before_cold_max=640,
         fee_certified_lower=CL+unit*467,fee_sharp_upper=CL+dmax,
         risk_certified_lower=480001,risk_sharp_upper=I,gain_sharp_upper=vmax[0].__floor__(),
         preexisting_witness_input_hashes={k:v["sha"] for k,v in two_cases.items()}),
      positive_price_flat_native_counter_control=dict(input_sha256=fi["raw_sha"],same_fixed_word_sha_89=z["word_sha"],
         supported_profile_count=109,supported_vertex_count=3,interior_witness_tuple=p3,
         interior_witness_mix_upper_fraction=str(w),vertex_only_loss_increase=show(sub(zs,hs))))

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--connector-records",action="store_true")
    o=p.parse_args()
    if o.connector_records:
        data={k:v.encode()for k,v in json.loads(sys.stdin.readline()).items()}
    else:
        root=Path(__file__).resolve().parents[4]
        data={k:(root/k).read_bytes()for k in SOURCES}
    print(json.dumps(run(data),sort_keys=True,indent=2))
