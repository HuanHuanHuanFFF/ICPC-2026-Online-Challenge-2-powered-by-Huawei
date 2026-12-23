"""Check the new price interval bounds without repeating the original angle table."""
from fractions import Fraction as F
from hashlib import sha256
import sys,gzip,json
from third import HERE,ROOT,RATE,TEST,SOURCE,bounds,prefix,file,S0
from support import eta,beta,alpha,L,H,M,D,P,G0,N,Q,W,show,nexp
sys.path.insert(0,str(HERE.parents[2]/"given-routes"))
from given_routes import Graph,route_sha
from native_input import native_bytes


def charges():
    old=json.loads((ROOT/"planes.json").read_bytes())
    xout={}
    assert RATE>F("23.2")
    for name,g in old.items():
        assert F(g["risk"][0],P)>1000
        assert F(g["upper"][0],10)>1000
        assert F(g["mixed"][0],10)>1400
    for x in range(15):
        category=old["ordinary_"+str(min(x,2))]
        worst=(-10**10,None)
        blend=(-10**10,None)
        for y in range(15,(251 if x==14 else 236+x)+1):
            f=x*(471+x)+(14-x)*(2*y-1)-105+x*(x+1)//2
            h=min(497,2*y-14+x-int(1<=x<7))
            s=1000*h+400*(x<=1 and y<=235)+350*(x==1)+1350*(1<=x<=9)
            s+=900*(y<=169 and x<=13)+748*min(12,14-x,max(0,82-y))
            p=min(78,max(0,236-y))*(x<=2)
            q=min(87,max(0,158-y))*(x<=3)
            for count in {0,q}:
                ss=s+234*(p+count)
                ff=f+2*max(0,70+count-y)*(x==1 and count>0)
                lo=F((10*ff-9)*50000000,D)
                worst=max(worst,(ss-P*lo,y))
                blend=max(blend,(ss-397562-(P-397562)*lo,y))
        assert F(category["mixed"][0],10)-F(2,5)*max(0,worst[0])>1000
        assert blend[0]<0
        xout[x]=[worst[0].__ceil__(),worst[1],(-blend[0])//1,blend[1]]
    assert F(2*P*500000000,D)<234
    assert (F(27)-F("23.6"))/(F(W,P)-F("23.6"))<F(".05")
    # Tail count: 29 high edges include two possible extra cold arcs.
    maximum=29000+400+350+1350+900+12*748+165*234
    assert maximum<80000
    for name in ("marked_tail","bare"):
        assert F(old[name]["mixed"][0],10)-F(2,5)*maximum>1000
    # No crossing. Only c=17 can receive a low-price marker with risk 400.
    assert F(old["zero"]["mixed"][0],10)-F(2,5)*400>1000
    assert RATE*2000>1000
    # More total gain than the old side word. For at most 214 shifted
    # markers there is no gain increase. For n>=215 use a rescaling.
    extra=bounds(436000)[1]-G0-S0
    assert 0<extra<3*(200000-47200)

    f=F(extra,W-S0)
    ordinary=(1-f)*F(old["ordinary_0"]["upper"][0],10)-f*(5400000-G0)
    tail=(1-f)*F(old["bare"]["upper"][0],10)-f*(500000+13*23161)
    assert ordinary>1000 and tail>1000
    return {"xy":xout,"terminal_risk_bound":maximum,"S_extra_upper":extra,
            "reweighted_JU":[ordinary//1,tail//1]}


def counts():
    digest=sha256()
    total=0
    best=F(10)
    prior=None
    for r in range(397562,436001):
        low,high=bounds(r)
        assert G0<low<=high
        assert F(high-G0,r)<W/F(P)
        assert F(high-G0,r)<27
        assert F(low-G0,r)>RATE
        best=min(best,F(low-G0,r)-RATE)
        total+=high-low+1
        digest.update(f"{r} {low} {high}\n".encode())
        if r==434000:
            prior=total
    assert bounds(397562)==(10722483,10722485)
    assert 27*4000<200000
    return {"r_count":436001-397562,"pair_count":total,"below_gate":prior,
            "sha":digest.hexdigest(),
            "minimum_rate_excess":show(best,best)}


def place():
    f=lambda k:k if k<=15 else 2*k-15 if k<=250 else k+235
    always=list(range(1,501))
    Y=list(map(f,range(1,252)))
    cold=Y[:236]+[Y[235+j] for j in (8,7,9,6,10,5,11,4,12,3,13,2,14,1,15)]
    hot=[486+j for j in (8,7,9,6,10,5,11,2,12,3,13,4,14,1)]
    def make(free):
        row=always.copy()
        for j,v in enumerate(free,1):
            row[f(j)-1]=v
        return row
    high=make(hot+cold)
    side=make(Y[:15]+Y[16:233]+[Y[15]]+Y[233:]+list(range(487,501)))
    station=dict(zip((7,96,184,185,186,187,188,190,191,192,193,194,195,196),
                     [487,488]+[x for x in hot if x>488],strict=True))
    src=iter(cold)
    middle=make([station[j] if j in station else next(src) for j in range(1,266)])
    return always,high,middle,side


def physical():
    raw=gzip.decompress((ROOT/"attain.in.gz").read_bytes())
    assert sha256(raw).hexdigest()==SOURCE
    prior=Graph.parse(raw)
    Lw,Hw,Mw,Uw=words=place()
    using=set(zip(Uw,Uw[1:]))
    for w0 in (Lw,Hw,Mw):
        using.difference_update(zip(w0,w0[1:]))
    results=[]
    for r,g in TEST:
        data=gzip.decompress(file(r,g).read_bytes())
        assert native_bytes(data,Lw)==(data,(0,0))
        graph=Graph.parse(data)
        assert data.splitlines()[:501]==raw.splitlines()[:501]
        assert data.splitlines()[1501:]==raw.splitlines()[1501:]
        marks=set()
        amount=risk=0
        for j in range(17,234):
            vertex=2*j-15
            for u,v in ((vertex-3,vertex),(vertex,vertex-1)):
                marks.add((u,v))
                amount+=graph.G[u][v]
                risk+=graph.R[u][v]
            assert (amount,risk)==prefix(j-16,r,g-G0)
            if j<233 or r<=434000:
                assert amount*r<=(g-G0)*risk
        marks.update(((450,17),(17,452)))
        risk+=graph.R[450][17]+graph.R[17][452]
        assert (amount,risk)==(g-G0,r)
        assert marks==using and len(marks)==436
        for i in range(1,501):
            for j in range(1,501):
                if (i,j) not in marks:
                    assert graph.R[i][j]==prior.R[i][j] and graph.G[i][j]==prior.G[i][j]
        rawscores=[]
        for w0,expect in zip(words,((L,G0,0),(H,49900000,P),(M,18130457,171466),(L,g,r)),strict=True):
            z=graph.judge(w0)
            assert z.legal and (z.C,z.G,z.R)==expect
            rawscores.append(str(z.score))
        a=F(M-L,D)
        gap=G0+W*a+F(g-G0,r)*(171466-P*a)-18130457
        assert gap>0
        assert G0+W*F(171466,P)>18130457 and g+(49900000-g)*a>18130457

        assert Q+g<=N*nexp(eta+beta*(1-F(r,P)))[0]
        results.append({"sha":sha256(data).hexdigest(),"U":[r,g],"raw":rawscores,
                        "critical_M_gap":show(gap,gap)})
    return {"word_sha":[route_sha(w0) for w0 in words],"graphs":results}


if __name__=="__main__":
    print(json.dumps({"bounds":charges(),"all_corners":counts(),"physical":physical()},indent=2))
