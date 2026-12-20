"""Coverage and error bounds for the fixed small-count profiles in thin.py."""
from fractions import Fraction as F
from hashlib import sha256
import gzip
import json
from thin import HERE,REF,ORDER,shape,budget,allowed
from five_check import Graph,native_bytes
from stripe import word
from bound import nexp,show,continuous,up,down
from curve import price_factor,D

P,N,C,A,TAU=499000,500000,7809452,1500000,10000
R=171465


def incidence():
    counts=[0]*4
    digest=sha256()
    assert len(set(ORDER))==99
    for m in range(1,49868):
        a,b,c,t,q,e=shape(m)
        assert 138 in a and 125 in b and 67 in c
        assert min(a)>=132 and max(a)<=185 and 124<=min(b)<=max(b)<=132
        assert not t or 9<=min(t)<=max(t)<=131
        assert q in (0,1,9) and 0<=e<=8
        if m<10:
            assert c==tuple(range(67,67+m)) and not q
        else:
            assert {0,98}<=set(c)
            sorted_c=sorted(c)
            assert max(y-x for x,y in zip(sorted_c,sorted_c[1:]))<=12
        cardinal=len(a)*len(b)*len(c)+q*(len(a)+len(t))
        if 99 in c:
            assert len(a)==54 and len(b)==9 and q==9
            cardinal-=486-(161+e)
        assert cardinal==m
        counts[(m>9)+(m>99)+(m>5506)]+=1
        digest.update(f"{m} {len(a)} {len(b)} {len(c)} {len(t)} {q} {e}\n".encode())
    return {"cases":counts,"sha":digest.hexdigest()}


def physical(m):
    raw=gzip.decompress((HERE/f"thin-{m}.in.gz").read_bytes())
    assert native_bytes(raw,word((200,)*50))==(raw,(0,0))
    g=Graph.parse(raw)
    su,sy=allowed(m)
    ways=[[0]*201 for _ in range(51)]
    ways[0][0]=1
    for i in range(51):
        for j in range(201):
            p=i+j
            def permit(task,keep):
                x,y=g.G[p][task],g.R[p][task]
                if p<250:
                    x+=g.G[task][p+1]
                    y+=g.R[task][p+1]
                if keep:
                    assert x==100*y
                else:
                    assert (x,y)==(0,2000)
                return keep
            if i and permit(250+i,200-j in su[i]):
                ways[i][j]+=ways[i-1][j]
            if j and permit(300+j,201-j in sy[i]):
                ways[i][j]+=ways[i][j-1]
    a,b,c,t,q,e=shape(m)
    assert ways[50][200]==2+len(a)*len(b)*len(c)+(len(a)+len(t))*q
    peak=word((138,132,125,122,121)+(67,)*45)
    main=g.judge(peak)
    assert main.legal and (main.G,main.R,main.C)==(100*R,R,C+A*R+TAU)
    assert g.B==budget(e)
    return {"sha":sha256(raw).hexdigest(),"B":g.B,"permitted":ways[50][200],"peak":str(main.score)}


def few():
    B=budget(0)
    X=F(N*B,B+A*N)
    def cross(r):
        a,b=nexp(r/X)
        return r*a/(1-a),r*b/(1-b)
    # The continuous-to-two-rows factor does not exceed exp(.063).
    q0,q1=cross(R)
    assert nexp(1-R/X+F(".063"))[1]*X<R
    assert nexp(down(1-q1/X+F(".063")))[1]*X<q0
    assert F(TAU,B)<F(1,10**7)
    # High-branch ratio at Q=0 for guarantees g/100 >= 450000.
    assert P-333*56-2000*15>=450000
    assert F(450000,R)*nexp((450000-R)/X)[1]<F(".9")
    lipschitz=F(205,10**8)
    for h in range(9):
        r=R+2430*h
        lo,hi=cross(r)
        assert 0<lo<hi<X
        assert max(1/lo-1/X,1/X-1/(hi+r),F(1,r)-1/X)<lipschitz
    # A drop to the next matched head value can cost at most 17 per unit.
    # Whole unmatched suffixes may fall farther, down to 67 minus Y errors.
    target=(138,132,125,122,121)
    head=(45,0,5,5,10)
    assert 45*17<900
    for k in range(5):
        assert sum(w*(x-67) for x,w in zip(target[k:],head[k:]))<=900*(5-k)
    for x in range(16):
        for y in range(16-x):
            if y:
                assert 65*y+max(1215,333*x*y)<=1315*(x+y)
    assert R+2430*8+1315*15<214000
    assert 1315*lipschitz+F(TAU,B)+F(1,10**5)<F(2000,714000)
    return {"center":R,"X":show(X,X),"switch":show(q0,q1),
            "error_margin_per_wrong_log":show(F(2000,714000)-1315*lipschitz-F(TAU,B),
                    F(2000,714000)-1315*lipschitz-F(TAU,B))[0]}


def offsets():
    top=continuous(F(0),F("1.998"))[0][1]
    rows=[]
    for e in range(9):
        B=budget(e)
        assert C+A*P<=B
        X=F(N*B,B+N*A)
        assert abs(X-(249750+5*e))<(3 if e==0 else F(1,10**6))
        # Closest preserved row is no more than 14580 ticks away.
        assert 249000<X<250000
        assert X-(R+2430*98)<14580 and R<2*14580+67*2430
        loss=F(14580**2,2*(249000-14580)**2)+F(TAU,B)
        assert loss<F(".002")
        def eval_r(r,side):
            z=price_factor((C+A*r+TAU*(0<r<P))*N+r*B,B*N)[side]
            return F(100*(5*15657+r)*z,D*(5*15657+P))
        gap=eval_r(R,0)-max(eval_r(0,1),eval_r(P,1))
        assert top-gap<F(".00589") and gap>F("8.21")
        rows.append({"e":e,"B":B,"D_lower":show(gap,gap)[0],"max_gap":show(top-gap,top-gap)[0]})
    return rows


if __name__=="__main__":
    print(json.dumps({"shape":incidence(),"few":few(),"e":offsets(),
        "physical":{str(m):physical(m) for m in REF}},indent=2))
