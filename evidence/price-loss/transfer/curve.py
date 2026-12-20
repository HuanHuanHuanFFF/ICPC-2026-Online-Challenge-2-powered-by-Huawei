"""Interval proof for four fixed tables with equispaced interior rows."""
import hashlib
import json
from fractions import Fraction as F
from channel import ALPHA, CAPS, HERE, rows
import sys
sys.path.insert(0,str(HERE.parent))
from bounds import show


D=10**29
P=499000
N=500000


def price_factor(a,b):
    """Integer enclosure, scaled by D, of exp(-a/b) on [0,2]."""
    assert 0<=a<=2*b
    p=q=term=1
    for k in range(1,37):
        term*=-a
        p,q=p*b*k+term,q*b*k
    return (p*b*37-term*a)*D//(q*b*37),-(-p*D//q)


def compare(code,B):
    X=F(N*B,B+N*ALPHA)
    t=P/X
    peak=X.numerator//X.denominator
    table={r:price_factor((5244970+ALPHA*r+(0<r<P))*N+r*B,B*N) for r in rows()}
    winners=set()
    phases=[]
    data=hashlib.sha256()
    max_loss=min_lead=None
    rounded=[]
    for j in range(100001):
        a=5*j
        # Exactly the closest two interior rows on each monotone side if available.
        near=min(max((peak-a-3)//5-1,0),99796)
        opts=(0,P,*(3+5*i for i in range(near,near+4)))
        scores=[(100*(a+r)*table[r][0],100*(a+r)*table[r][1],r) for r in opts]
        edge=max(scores[:2])
        first,second,third=sorted(scores,reverse=True)[:3]
        assert first[0]>second[1] and second[0]>third[1]
        r=first[2]
        assert r not in winners or r==phases[-1][2]
        winners.add(r)
        if not phases or ((r in (0,P))!=(phases[-1][2] in (0,P))):
            phases.append([j,j,r,r])
        else:
            assert phases[-1][3]-r==(0 if r in (0,P) else 5)
            phases[-1][1],phases[-1][3]=j,r
        data.update(f"{j} {r} {second[2]}\n".encode())
        den=D*(a+P)
        lo,hi=first[0]-second[1],first[1]-second[0]
        if lo*10**10<=den:
            def rec(z,x):
                q=(z[0]*10**10*2+x*den)//(2*den)
                assert q==(z[1]*10**10*2+x*den)//(2*den)
                return q
            rounded.append([j,r,second[2],*[rec(s,x) for x in (1,0) for s in (first,second)]])
        if min_lead is None or hi*min_lead[2]<min_lead[0]*den:
            min_lead=(lo,hi,den,j,r,second[2])
        else:
            assert lo*min_lead[2]>min_lead[1]*den
        if r not in (0,P):
            lo,hi=first[0]-edge[1],first[1]-edge[0]
            if max_loss is None or lo*max_loss[2]>max_loss[1]*den:
                max_loss=(lo,hi,den,j,r,edge[2],first,edge)
            else:
                assert hi*max_loss[2]<max_loss[0]*den
    assert len(winners-{0,P})==(49951 if code=="wide" else 99800)
    def margin(row):
        lo,hi,den,j,r,s=row[:6]
        return {"j":j,"r":r,"other":s,"gap":show(F(lo,den),F(hi,den),25)}
    def value(z):
        den=max_loss[2]
        return show(F(z[0],den),F(z[1],den),25)
    return {"B":B,"t":show(t,t),"X":show(X,X),"M":len(winners-{0,P}),
            "phases":phases,"loss":margin(max_loss),"first_score":value(max_loss[6]),
            "edge_score":value(max_loss[7]),"closest":margin(min_lead),
            "below_1e-10":rounded,"first_two_sha256":data.hexdigest()}


if __name__=="__main__":
    print(json.dumps({code:compare(code,B) for code,B in CAPS.items()},indent=2))
