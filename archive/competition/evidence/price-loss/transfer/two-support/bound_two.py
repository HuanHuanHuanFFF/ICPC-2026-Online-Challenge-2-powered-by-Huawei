"""An integer strip proof conditional only on the general projection/box lemmas."""
from fractions import Fraction as F
from pathlib import Path
from collections import defaultdict
import json
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from bounds import show,nexp,diff,scale

L0,H0=10120013,3408509470013
D0=H0-L0
W,A,N,P=48401088,16631545,55994284,499000
w=F(A,W)
rho=F(L0,H0)
LX,HX,MX=10118739,3408065080189,1171083369279
BASE=1171500000000
JBOUND=F("45.534")


def gap(M,H):
    win=scale(F(100*24224741,N),nexp(F(M,H)+F(171466,500000)))
    edge=scale(100,nexp(F(999,500)))
    return diff(win,edge)


def preliminary():
    # The independent-price implication fixes the first of the two quality rows.
    assert 171466*W-P*A==8
    assert 171467*48390137-P*16627879==-21
    assert N-W+A==24224741
    assert gap(MX,HX)[0]>F("8.21392740923621")
    assert F(343,1000)<w
    assert w+F(10120013+200,3407400000000)<F(".344")
    assert F(24224741,N)<F(".434")
    assert F(".657")+F(".998")*(1-F(171466,P))<F("1.32")
    assert F(".434")*F(".344")<nexp(F("1.32"))[0]
    jcap=(F(MX,HX)-rho-(1-rho)*w)*H0/(1-w)
    assert jcap<JBOUND and JBOUND*(1-w)<30
    # A unit of J cannot change the vertex correction too much.
    assert F(3200000)/F(".42955")>F(700000)/F(".929")
    assert F(1680000)/F(".42955")>F(700000)/F(".929")
    u=BASE-w*D0
    assert u-13*50000-30>273398000
    assert 500000000-u>JBOUND*1680000/F(".42955")
    assert u+500000000-13*50000-30>JBOUND*3200000/F(".42955")
    assert F("107")*F(".42955")>JBOUND
    assert 3200000*83+700000*(JBOUND-F(".42955")*83)/F(".929")<273398000
    assert F(".42955")*84+F(".929")*11>JBOUND
    assert F(".42955")*84+F("1.02969")*10>JBOUND
    assert 3890000-w*4859987<2221000
    assert 2221000*106+3200000*9+700000*10<273398000
    assert 14*106+22*9==1682
    assert 30+108+F(".344")*(23*106+90+108)<1045
    for i in range(1,14):
        assert 1+min(486,2343//i)<=610-35*(i-1)
    return {"j_upper":show(jcap,jcap),"centered":show(u,u)}


def decode(mu):
    # The first digit has two possible values, the second lies in a narrow
    # interval and the output remainder is fixed modulo five.
    for p in (mu//486,mu//486-1):
        r=mu-486*p
        if not 84<=p<=106 or r>709:
            continue
        for h in range(max(0,(r-9+69)//70),min(10,r//65)+1):
            for s in (r%5,r%5+5):
                E=(r-65*h-s)//5
                e=h-E
                d=p-s
                if not 0<=E<=h:
                    continue
                if 42955*d+145924*s+107700*E+92900*e>=4553400:
                    continue
                assert mu==486*p+s+65*h+5*E
                yield p,h,d,s,e,E


def strips():
    counts=[0]*7
    first=defaultdict(list)
    remaining=[]
    for mu in range(486*84,486*106+710):
        raw=BASE*W-A*(D0-10000*mu)
        Y=(raw+5000*W)//(10000*W)
        R=raw-Y*10000*W
        counts[0]+=1
        if not -1682*W<=R<1045*W:
            continue
        counts[1]+=1
        for p,h,d,s,e,E in decode(mu):
            counts[2]+=1
            if Y>486*p+s+70*E+20*(1+e):
                continue
            counts[3]+=1
            low=L0-14*d-13*s-h
            high=low+D0-10000*mu+(13+E)*d+h*s
            mid=low+BASE-10000*Y
            for z in range(12*s+1):
                minimum=max(0,-((W*(mid-low)-A*(high+z-low))//W))
                maximum=min((4+E)*d+(12+h)*s,(MX*(high+z)-mid*HX)//HX)
                for n in range(minimum,maximum+1):
                    counts[4]+=1
                    assert W*(mid+n-low)>=A*(high+z-low)
                    assert (mid+n)*HX<=MX*(high+z)
                    jpos=W*(mid+n-low-1)>=A*(high+z-low-1)
                    for t in range(max(0,-(((12+h)*s-n)//d)),min(E+4,n//d)+1):
                        v=n-t*d
                        if not jpos and s>0:
                            if z%s or v%s or v<s*min(e+max(0,t-4),max(0,t-E)):
                                continue
                        if not s and (z or v):
                            continue
                        counts[5]+=1
                        upper=486*d+610*s-35*max(0,v-h*s)+70*E+20*(1+e)
                        first[mu].append((p,s,e,E,t,Y,v,z,upper))
                        if upper<Y:
                            continue
                        counts[6]+=1
                        assert not jpos
                        remaining.append([mu,p,s,e,E,t,Y,z,v,low,high+z,mid+n])
    ranges=[]
    for mu,parts in first.items():
        assert len(set(u[:6] for u in parts))==1
        ranges.append([mu,*parts[0][:6],min(u[6] for u in parts),max(u[6] for u in parts),max(u[8] for u in parts)])
    assert remaining==[[44439,91,3,0,3,6,42675,33,12,LX,HX,MX]]
    return {"counts":counts,"sections":ranges,"remaining":remaining}


def report():
    out=preliminary()
    out.update(strips())
    out["best_two"]=show(*gap(MX,HX),35)
    out["previous"]=show(*gap(1171081469089,3408059550285),35)
    out["more_supporters"]=show(*gap(1171086248851,3408073460267),35)
    out["strict_difference"]=show(*diff(gap(1171086248851,3408073460267),gap(MX,HX)),35)
    return out


if __name__=="__main__":
    print(json.dumps(report(),indent=2))
