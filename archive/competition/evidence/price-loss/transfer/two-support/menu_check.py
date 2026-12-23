"""Integer fee/arc bounds and physical realization in four-word menus only."""
from fractions import Fraction as F
from pathlib import Path
from hashlib import sha256
import gzip
import json
import sys
from menus import range_at,words,HERE,END,TEST
from unique import rows
from support import L,H,M,D,P,Q,N,G0,W,eta,beta,alpha,w,a,b,nexp,show,universal
sys.path.insert(0,str(HERE.parents[2]/"given-routes"))
from given_routes import Graph,route_sha
from native_input import native_bytes


def maxima():
    data=universal()
    high=data["cost_increment_upper"]
    # An extra task edge share with the champion must fit the same angular wedge.
    x,y=F("0.093846754175286497"),F("0.796716762559873406")
    g0=N*nexp(eta+beta*(1-y))[1]-Q
    g1=N*nexp(eta*(1-x))[1]-Q
    slope=(g1-g0)/(P*(1-y))
    assert 0<slope<58
    assert 107000+171466+119000<397562
    assert g0+slope*(108000+171466+119000-y*P)<10800000
    # Largest cost at the critical price.
    assert P*y<397562 and P*y>397561
    assert x*(1-F(1,P)/(1-y))*D<END
    assert range_at(END,P)==(16531701,16531701)
    assert 500000000*641-450000000>high and 500000000*639+1600<END
    assert 100000*13+10000*(87*486+2*487+5*56)<450000000
    assert 870000*173+20000*487+50000*56+13*100000<320000000000-high
    assert 4*174>640
    assert 87*5+2*(12+1+4)<552
    assert END%10000==552 and high%10000==1127 and high-END<10000-552
    assert 87*6+2*(12+4)==554
    assert 320000000000-200000-16419*10000+554==END+2
    assert 16419-5*56==16139 and 87*185+2*22==16139
    assert 3*185+11*22>638
    assert 11*87>3*2
    # Achieving nonnegative coordinates with either angular endpoint.
    assert F(397562,P)-x>F(".7")
    assert 0<b-a<F(1,10**12)
    assert 49998*9999-49913>49913*9997==498980261
    assert F(".34")<a<b<F(".35")
    return {"cost_max":L+END,"risk_at_max":P,"gain_at_max":16531701,
            "arc_slope_upper":show(slope,slope)[1],"private_vs_three":120}


def read(file,vectors,u):
    data=gzip.decompress((HERE/file).read_bytes())
    assert native_bytes(data,vectors[0])==(data,(0,0))
    graph=Graph.parse(data)
    assert not graph.edges and set(graph.windows[1:])=={(1,500)}
    assert graph.Q==Q and graph.B==H
    out=[]
    prices=[]
    for v,expected in zip(vectors,((L,G0,0),(H,49900000,P),(M,18130457,171466),u),strict=True):
        z=graph.judge(v)
        assert z.legal and (z.C,z.G,z.R)==expected
        out.append([route_sha(v),z.C,z.G,z.R,str(z.score)])
        prices.append(z.G-z.C-50*z.R)
    C,g,r=u
    height=F(g-G0,W)
    m,n=F(C-L,D),F(r,P)
    assert height>alpha*m+(1-alpha)*n
    assert Q+g<=N*nexp(eta*(1-m)+beta*(1-n))[0]
    share=(b-a)/(n-m)
    high=a-share*m
    assert share>0 and high>0 and share+high<1
    assert high+share*height>w
    arcs=[set(zip(v,v[1:])) for v in vectors]
    l,h,z,t=arcs
    contact=[len(t&u) for u in (l,h,z)]+[len(t-l-h),len(t-l-h-z)]
    extra=list(vectors[0])
    extra[29],extra[30]=extra[30],extra[29]
    scr=graph.judge(extra)
    assert scr.legal and scr.G-scr.C-50*scr.R>max(prices)
    return {"input_sha":sha256(data).hexdigest(),"word_sha_and_scores":out,
            "overlap":contact,"outside":[route_sha(extra),scr.C,scr.G,scr.R]}


def low_plane():
    digest=sha256()
    points=0
    widest=0
    for r in range(397562,498001):
        left,right=range_at(0,r)
        assert G0<left<=right<49800000
        assert F(left-G0,W)>(1-alpha)*F(r,P)
        size=right-left+1
        points+=size
        widest=max(widest,size)
        digest.update(f"{r} {left} {right}\n".encode())
    return {"risk_count":498001-397562,"pairs":points,"widest":widest,
            "sha":digest.hexdigest()}


def run():
    special=read("unique.in.gz",rows(),(L,10722483,397562))
    assert special["overlap"]==[101,107,171,291,120]
    fixed={}
    for delta,r,g in TEST:
        z=read(f"menu-{delta}.in.gz",words(delta),(L+delta,g,r))
        assert z["overlap"][:3]==([1,0,0] if delta==0 else [0,int(delta==END),0])
        fixed[str(delta)]=z
    return {"bounds":maxima(),"section":low_plane(),"unique":special,"menu":fixed}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))
