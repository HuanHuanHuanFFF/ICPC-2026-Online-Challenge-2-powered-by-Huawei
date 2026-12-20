"""An exact sweep of the single gain coefficient in the 53-block example."""
from fractions import Fraction as F
from itertools import combinations
import json
from limits import calendar,tail,HI,W,SIDE,LOW
from blocks import TAIL,SLOTS,HERE,build,f
from verify import CH,CM,CL,N,D,nexp,show,Instance
from pathlib import Path
from tempfile import TemporaryDirectory

CROSS=F(1440*434000,431600)
LOWER,UPPER=-23600,76400
SLOPE=F(118,5)
TAU=F(24224741,500000)


def coefficients(slope,shift,read,tangent=False):
    slope=F(slope)
    shift=F(shift)
    if tangent:
        assert slope==TAU and shift==43
        assert 16631545+24224741*(F(CL-CM,CH)-F(171466,500000))>shift
        k=24224741*500000000//CH
    else:
        k=(W-shift-slope*HI)*500000000//D
    den=slope.denominator*shift.denominator
    a,b=int(den*slope),int(den*shift)
    assert F(a,den)==slope and F(b,den)==shift
    assert k>0 and 0<=slope<W/HI
    assert 2*(100000-slope*1000)>12*k
    assert 111*(100000-slope*1000)>176840+4*234*k
    assert 175000-1350*slope>8*k and 22800-234*slope>2*k
    assert 21200-154*slope>22800-234*slope or slope<21
    assert slope==0 or slope>=20
    return a,b,den,k,read


LINES={
    "lower_top":coefficients(0,SIDE+LOWER,False),
    "lower_middle":coefficients(SLOPE+F(LOWER,222000),-F(LOWER*212000,222000),False),
    "upper_top":coefficients(0,SIDE+UPPER,True),
    "upper_middle":coefficients(SLOPE+CROSS/434000,UPPER-CROSS,True),
    "upper_first":coefficients(F(55200+UPPER,2400),0,True),
    "log_tangent":coefficients(TAU,43,True,True)
}


def visit(table,group,idx,h,f,g,r,p,q,n,cap,risk_cap=499,tail=False):
    if group=="zero" and idx[0]==17:
        return
    possible=(n>0 and not (group.startswith("remaining") and (idx[0] or idx[4]==16))
              and not (group=="tail" and idx[1]))
    gain=g+100000*h+22800*(p+q)
    risk=r+1000*h+234*(p+q)
    for name,(a,b,den,k,read) in LINES.items():
        if read and not possible:
            continue
        # With x=0 and a one-seat mark, the first hot task precedes all
        # thirteen hit slots. The first five late markers are one slot earlier.
        correction=10 if group=="remaining_0" and idx[0]==0 and p and idx[2:4]==[12,1] else 0
        charge=max(0,10*(f+correction)-9)
        total=den*(LOW-gain)+b+a*risk
        total-=max(0,80*a-1600*den)*min(p,cap)
        if a==0 and tail:
            total-=8000*den
        count=min(n,106) if not read else (n if a==0 else 1)
        total-=count*(47200*den-2000*a)
        if read:
            total-=UPPER*den
        result=total*10+charge*k*den
        assert result>0,(group,idx,name,result,charge,h)
        item=table.setdefault(name,dict(rows=0,minimum=10**50,denominator=den*10))
        item["rows"]+=1
        if item["minimum"]>result:
            item.update(minimum=result,case=[group,idx,h,f,n,correction])


def bare_case(table,z):
    b=z-2
    choices=[]
    for rest in combinations(range(1,14),b):
        cold=set(rest+(14,15))
        choices.append((sum(i in cold and j in cold for i,j in zip(TAIL,TAIL[1:])),
                        sum(14-i for i in cold if i!=15)))
    for v in range(z):
        valid=[cost for hits,cost in choices if hits>=v]
        if not valid:
            continue
        for a in range(min(z,7)+1):
            u=min(15-z,6,2 if b==0 else 4 if b<=2 else 6,0 if not a else max(2,2*a-1))
            f=8*a+a*(a-1)//2+(z-a)*(z-a-3)//2+z-1+2*min(valid)
            g=LOW-200000-76839*b-100000*int(a>0 and v==z-1)
            visit(table,"bare",[z,a,v,u],u+v,f,g,0,0,0,217,0,tail=True)


def score(c,g,r):
    return tuple(100*F(6094284+g,N)*v for v in nexp(F(c,CH)+F(r,500000)))


def difference(x,y):
    return show(x[0]-y[1],x[1]-y[0],n=35)


def examples():
    native,words=build(False)
    low,high,side,mid=words
    extra=low.copy()
    extra[f(16)-1],extra[f(17)-1]=extra[f(17)-1],extra[f(16)-1]
    rows=native.splitlines()
    values=rows[501+15].split()
    assert values[18]==b"23.600"
    answers={}
    with TemporaryDirectory(dir=HERE,prefix="input-") as temp:
        file=Path(temp)/"case.in"
        for price in (0,23600,23601,25048,25049,100000):
            values[18]=f"{price//1000}.{price%1000:03d}".encode("ascii")
            rows[516]=b" ".join(values)
            file.write_bytes(b"\n".join(rows)+b"\n")
            graph=Instance(file)
            outputs=[]
            for word in (low,high,side,mid,extra):
                out=graph.judge(" ".join(map(str,word)).encode("ascii"))
                assert out["valid"]
                outputs.append((out["cost"],out["quality_milli"]-graph.Q,out["risk_milli"]))
            v=price-23600
            assert outputs==[(CL,LOW,0),(CH,49900000,499000),(CL,LOW+SIDE+v,434000),
                             (CM,18130457,171466),(CL,LOW+55200+v,2400)]
            answers[str(price)]=[outputs[2],outputs[4]]
    return answers


def run():
    assert 1448<CROSS<1449
    assert (55200+CROSS)/2400==SLOPE+CROSS/434000==F(SIDE-55200,434000-2400)
    assert 47200*HI<2000*W and 2000*W-HI*(47200+UPPER)>0
    assert SIDE+LOWER>47200*106
    assert 0<SLOPE+F(LOWER,222000)<SLOPE
    assert F(SIDE+UPPER,434000)<W/HI
    assert 12*69*2-sum(range(4,16))==1542
    assert sum((486+i)-(2*j-15) for i,j in enumerate(SLOTS,3))==1552
    assert 171466+25*2000<212000+F((HI-212000)*(CM-CL),D)
    assert LOW+SIDE+LOWER+F((W-SIDE-LOWER)*(CM-CL),D)>18130457+25*47200
    # At the non-integer event K and U give the same slope from L.
    best=score(CM,18130457,171466)
    high=score(CH,49900000,499000)
    side=score(CL,LOW+SIDE+UPPER,434000)
    flat=score(CL,LOW+47200*89,178000)
    begin=score(CL,LOW+55200+CROSS,2400)
    first=score(CL,LOW+55200+1449,2400)
    last=score(CL,LOW+55200+UPPER,2400)
    assert side[1]<high[0]<high[1]<begin[0]<first[0]<last[0]<flat[0]<best[0]
    for n in range(1,108):
        assert score(CL,LOW+8000+47200*n+UPPER,400+2000*n)[1]<best[0]
    table={}
    for k in range(3):
        calendar(table,k,visit)
    tail(table,visit,bare_case)
    return {"critical_delta":str(CROSS),"critical_cell":str(CROSS+23600),"tests_u_k":examples(),
            "counts":[23601,1448,74952],"forms":table,
            "gap_at_0_through_23600":difference(best,flat),
            "gap_at_23601_through_25048":difference(best,high),
            "gap_at_25049":difference(best,first),
            "gap_at_100000":difference(best,last),
            "loss_drop_at_second_step":difference(first,high)}


if __name__=="__main__":
    print(json.dumps(run(),indent=2))

