"""Prove only the four planes of the stated five native tables and two rectangles."""
from fractions import Fraction as F
from hashlib import sha256
from importlib.util import module_from_spec,spec_from_file_location
from itertools import product
from math import gcd
import gzip
import json

from check import Graph,HERE,native_bytes,finite_prefix_check,scale,diff,route_sha
from upper_bound import GRID,high,grid
from menus import range_at
from support import L,H,M,D,N,P,Q,G0,W,eta,beta,nexp,show

CASES=[
 ("minimum","edge","f105773f6fe13d2130585730038e230299e6ca809dce6db501a263d1816f2ecb",467,
  (234009968875,15188000,481000),None),
 ("risk","lowest","901856e8fbbff73367cb7c904cd65ea6da1aec5153183eb483628792896f3031",468,
  (233603778873,15177449,480793),(19,487)),
 ("maximum","high","b719e94fcbc81eee8c47be6e7ab67d0fb566a019227ac562e1ac9c0c9ac35b8b",640,
  (319588118875,16529991,499000),(1,487)),
 ("risk","risk","8ed52e2047c9d0b8d546376dd8774cc32cda0f9b9bc3cd0383d2fbb4aa63b0f4",468,
  (233603778873,15177460,480793),None),
 ("minimum","bad-contact","4d7c36e5986015d0a96af892903aa9253b728a46a7f96e52028fab8ea61e0b05",467,
  (234009968875,15188000,481000),None)
]


def terms(cost,gain,risk):
    t,s,r=cost-L,gain-G0,risk
    assert 0<F(t,D)<F(s,W)<F(r,P)<=1
    gamma=(F(s,W)-F(t,D))/(F(r,P)-F(t,D))
    assert gamma*(eta+beta)<beta
    rays=((P,0,W),(D*r-t*P,W*r-P*s,D*s-W*t),(t,s,0),(D-t,W-s,0))
    out=[]
    for j,ray in enumerate(rays):
        a,c,h=(v//gcd(*ray) for v in ray)
        assert a>0 and min(c,h)>=0
        values=(a*G0-c*L,a*49900000-c*H-h*P,a*gain-c*cost-h*r)
        target=max(values)
        assert tuple(k for k,v in enumerate(values) if v==target)==((0,1),(0,1,2),(0,2),(1,2))[j]
        slack=F(target-(a*18130457-c*M-h*171466),a)
        out.append((a,c,h,target,str(slack)))
    return out


def variant(folder,name,sha,F0,U,arc):
    # The frame supplies four explicit words only. Read all windows, precedence,
    # signal coefficients and physical costs from the separately pinned native file.
    spec=spec_from_file_location("witness",HERE/folder/"frame.py")
    author=module_from_spec(spec)
    spec.loader.exec_module(author)
    rows=author.labels()
    data=gzip.decompress((HERE/folder/(name+".in.gz")).read_bytes())
    assert sha256(data).hexdigest()==sha
    assert native_bytes(data,rows[0])==(data,(0,0))
    g=Graph.parse(data)
    assert (g.n,g.L,g.B,g.Q)==(500,1,H,Q)
    assert rows[0]==list(range(1,501))
    assert g.O[1:]==(0,)*486+(49913,49998)+(50000,)*12
    assert g.p[487:]==(9999,)+(1,)*13
    assert all(g.q[i]==1 for i in rows[0])
    assert all(g.windows[i][0]==i for i in range(1,487))
    assert all(g.windows[i][1]==i for i in range(489,501))
    assert all((g.R[i][j]==0)==(j in (i,i+1))for i in rows[0]for j in rows[0])
    assert sum(10000-g.p[i]for i in range(1,487))==4
    assert all(g.O[i]*g.p[i+1]<=g.O[i+1]*g.p[i] for i in range(1,500))
    pos={v:k for k,v in enumerate(rows[3],1)}
    assert all(pos[i]>=i for i in range(1,487))
    assert sum(pos[i]-i for i in range(1,487))==F0
    assert sum(pos[x]<pos[i]for x in range(487,501)for i in range(1,487))==F0
    bad=name=="bad-contact"
    expected=((L,G0,0),(H,49900000,P),(M,18130457,171466+1000*bad),U)
    intervals=[]
    for row,(c,x,y)in zip(rows,expected,strict=True):
        w=g.judge(row)
        assert w.legal and (w.C,w.G,w.R)==(c,x,y)
        intervals.append(scale(F(100*(Q+x),N),nexp(F(c,H)+F(y,500000))))
    out={"name":name,"sha":sha,"F":F0,"precedence":len(g.edges),
         "rows":[[route_sha(row),*q,show(*iv)]for row,q,iv in zip(rows,expected,intervals,strict=True)]}
    if bad:
        assert g.judge(rows[2]).R==172466
        return out
    assert max(intervals[k][1]for k in (0,3))<intervals[1][0]<intervals[2][0]
    out["loss"]=show(*diff(intervals[2],intervals[1]),n=35)
    t=eta+beta
    v=1/t-F(N-W,W)
    ideal=F(100*W,N)/t*nexp(F(L,H)+t*(v+F(900,W)))[1]
    assert 0<v<1 and ideal<intervals[2][0]
    out["other_score_bound"]=show(ideal,ideal)[1]
    costs=terms(*U)
    assert all(F(q[4])>0 for q in costs)
    out["prices"]=costs
    original=finite_prefix_check(g,rows,costs)
    assert original["max_fee_before_budget"]==H
    out["check"]=original
    if arc is None:
        return out
    u,v=arc
    assert [int(arc in set(zip(row,row[1:]))) for row in rows]==[0,0,0,1]
    c,m,r=U
    x,y=g.G[u][v],g.R[u][v]
    cost,low,high=next(row for row in GRID if row[0]==c-L)
    for risk in range(low,high+1):
        for gain in range_at(cost,risk):
            assert all(F(t[4])>0 for t in terms(c,gain,risk))
    out["arc"]=[u,v,x,y]
    out["rectangle"]=[]
    for gain,risk in product((range_at(cost,low)[0],range_at(cost,high)[1]),(low,high)):
        g.G[u][v],g.R[u][v]=x+gain-m,y+risk-r
        assert 0<=g.G[u][v]<=100000 and 0<g.R[u][v]<=1000
        w=g.judge(rows[3])
        assert (w.C,w.G,w.R)==(c,gain,risk)
        rays=terms(c,gain,risk)
        z=original if (gain,risk)==(m,r) else finite_prefix_check(g,rows,rays,900)
        assert all(z[k]==original[k]for k in z if k!="margin_milli_gain")
        out["rectangle"].append([gain,risk,z["margin_milli_gain"]])
    return out


if __name__=="__main__":
    high()
    grid()
    print(json.dumps([variant(*case) for case in CASES],indent=2))
