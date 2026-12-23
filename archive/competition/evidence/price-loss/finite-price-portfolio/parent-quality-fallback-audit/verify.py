"""A read-only monotonicity audit of the archived parent-price experiment."""
import argparse
import base64
import gzip
import hashlib
import json
from fractions import Fraction as F
from pathlib import Path
import sys

PRICE = "evidence/price-loss/"
BILLS = PRICE + "records/bills.json.gz"
PARENT = PRICE + "parents.json"
BILLS_SHA = "c84753e2b726233caff9c34f307e5af3ce3a13be066efd17712557f3ce6e2d8f"
PARENT_BLOB = "6cc10a0cc5b29a8acd6d3677132c384fd51e81cf"
CASE = "bench0-corr"

def git_id(b):
    return hashlib.sha1(b"blob " + str(len(b)).encode() + b"\0" + b).hexdigest()

def e_neg(t):
    assert 0 <= t < 2
    a=tot=F(1)
    for k in range(1,62):
        a=a*t/k
        tot+=a
    at=(a*t/62)/(1-t/63)
    return 1/(tot+at),1/tot

def fixed_bounds(row,B,U):
    C,r,X=row["c_r_X"]
    return tuple(F(100*X,U)*z for z in e_neg(F(C,B)+F(r,500000)))

def diff(x,y):
    return x[0]-y[1],x[1]-y[0]

def show(z,d=35):
    f=10**d
    def side(a):
        return ("-" if a<0 else "")+f"{abs(a)//f}.{abs(a)%f:0{d}d}"
    return [side((z[0]*f).__floor__()),side((z[1]*f).__ceil__())]

def interval(P,rows,B):
    Cp,rp,Xp=P["c_r_X"]
    d0=500000*Cp+B*rp
    T0=500000*B
    lo,hi=F(0),None
    support_pair=None
    for x in rows:
        C,r,X=x["c_r_X"]
        D=500000*C+B*r-d0
        if D==0:assert X<=Xp
        if D>0:
            t=F((X-Xp)*T0,D)
            if t>lo:lo,support_pair=t,x["index"]
        if D<0:
            t=F((X-Xp)*T0,D)
            if hi is None or t<hi:hi=t
    return lo,hi,support_pair

def old_rows(o):
    return [dict(index=i,sha=sha,c_r_X=[x["C"],x["r"],o["Q"]+x["g"]])
            for i,(sha,x) in enumerate(sorted(o["readings"].items()))]

def run(gz,parent):
    assert hashlib.sha256(gz).hexdigest()==BILLS_SHA and git_id(parent)==PARENT_BLOB
    G=json.loads(gzip.decompress(gz))["graphs"]
    a=json.loads(parent)
    assert a["source"]==BILLS_SHA
    summaries=a["all"]["per_table"]
    assert len(G)==len(summaries)==130 and set(G)=={x["name"] for x in summaries}
    near={}
    recovery=[]
    rows_num=0
    earlier_misses=retained_misses=0
    for old in summaries:
        n=old["name"]
        o=G[n]
        rows=old_rows(o)
        rows_num+=len(rows)
        assert len(rows)==old["n"] and min(z["c_r_X"][2] for z in rows)>0
        A=next(x for x in rows if x["sha"]==old["champion_sha"])
        assert A["c_r_X"][2]==old["h_star"]
        lo,hi,supp=interval(A,rows,o["B"])
        assert [str(lo),str(hi)]==old["interval_milli"]
        mx=max(z["c_r_X"][2] for z in rows)
        assert lo<=mx and (hi is None or mx<=hi)
        c=old["counts"]
        earlier_misses+=c.get("first_pass_miss",0)
        retained_misses+=c.get("retained_loss",0)
        assert c.get("returned_parent",0)==0    # No fallback lift below the true champion.
        extra = c.get("first_pass_miss",0)-c.get("retained_loss",0)
        assert extra in (0,1)
        if extra:
            recovery.append(n)
            near[n]=(o,rows,A,lo,hi,supp)
    assert (rows_num,earlier_misses,retained_misses,recovery)==(18187,806,805,[CASE])
    o,rows,A,lo,hi,supp=near[CASE]
    assert A["index"]==106 and supp==160
    B,U=o["B"],o["Q"]+100000*(o["n"]-1)
    S=[fixed_bounds(z,B,U)for z in rows]
    # Independent exact evaluation of every existing row in the one recovery table.
    assert all(S[A["index"]][0]>s[1] or i==A["index"] for i,s in enumerate(S))
    AR=S[A["index"]]
    D0=500000*B
    priorities=[]
    ar=[]
    for row in rows:
        H=row["c_r_X"][2]
        v=[z["c_r_X"][2]*D0-H*(500000*z["c_r_X"][0]+B*z["c_r_X"][1]) for z in rows]
        best=max(v)
        maxis=[i for i,x in enumerate(v) if x==best]
        j=max(maxis,key=lambda i:S[i][0])
        assert all(S[j][0]>S[i][1] or i==j for i in maxis)
        i=row["index"]
        assert i==j or S[i][0]>S[j][1] or S[j][0]>S[i][1]
        r=i if S[i][0]>S[j][1] or i==j else j
        priorities.append((H,i,j,r))
        if i==A["index"] or (A["c_r_X"][2]<H<lo):
            ar.append(dict(parent=row,price_winner=rows[j],retained=rows[r],
                           source_parent_raw=show(S[i]),retained_raw=show(S[r]),
                           retained_vs_best_loss=show(diff(AR,S[r])) if r!=A["index"] else ["0","0"]))
    sr=sorted(priorities)
    inv1=[]
    inv2=[]
    for i,(p0,i0,j0,r0) in enumerate(sr):
        for p1,i1,j1,r1 in sr[i+1:]:
            if p0==p1:continue
            if S[j0][0]>S[j1][1]: inv1.append((i0,i1))
            if S[r0][0]>S[r1][1]: inv2.append((i0,i1))
    assert not inv1 and inv2==[(106,162),(106,261),(106,197),(106,84),(106,98)]
    assert all(v["price_winner"]["index"]==160 for v in ar)
    H0=A["c_r_X"][2]
    nxt=min(x for x in sr if x[0]>=lo)
    assert nxt[2:]==(106,106)
    x0=rows[160]
    Bf=F(lo)
    def q(x,H):
        c,r,X=x["c_r_X"]
        return X-H*(F(c,B)+F(r,500000))
    assert q(A,Bf)==q(x0,Bf) and q(A,F(H0))<q(x0,F(H0))
    # The old equality price is not supplied to the projection; it is an analytic limit only.
    return dict(source=dict(bills_sha256=BILLS_SHA,parents_blob=PARENT_BLOB,exact_focus_input_sha256=o["raw_sha"]),
      menu_count=len(G),archive_parent_count=rows_num,old_proxy_misses=earlier_misses,old_retained_misses=retained_misses,
      menus_where_observed_max_H_exposes_true_champion=len(G),
      menus_with_certified_monotone_retained_score=len(G)-1,only_fallback_lift_case=CASE,
      proxy_strict_inversions_focus=inv1,retained_strict_inversions_focus=inv2,
      champion_support_lower_milli=str(lo),champion_support_upper_milli=str(hi),
      champion_support_lower_milli_enclosure=show((lo,lo)),
      first_observed_price_at_or_above_lower=[nxt[0],nxt[1]],
      exact_removal_of_rescued_parent_in_focus_loses=show(diff(AR,S[160])),
      witness_rows=sorted(ar,key=lambda a:a["parent"]["c_r_X"][2]))

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--connector-sizes",nargs=2,type=int)
    a=p.parse_args()
    if a.connector_sizes:
        n,m=a.connector_sizes
        buf=sys.stdin.buffer
        gz=base64.b64decode(buf.read(n),validate=True)
        ar=buf.read(m)
    else:
        root=Path(__file__).resolve().parents[4]
        gz=(root/BILLS).read_bytes()
        ar=(root/PARENT).read_bytes()
    print(json.dumps(run(gz,ar),sort_keys=True,indent=2))
