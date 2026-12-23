"""Pressure intervals and the remaining integer budget tests."""
from hashlib import sha256
from fractions import Fraction as F

from prices import RA,RB,END,PIN,NATIVE,beta,cap,eta0,p,nexp
from outer import CAP,rho
from region import Rmax,Rmin
from net import a,b,gain,upperD,loT,rates,bounds,lines,tuples
from grid import costs


def offsets(prices,i,q):
    return [(w,(eta0+beta/w-(1-q)/lam)/p) for side,w,lam in prices if side==i]


def directions(row,prices,jmin,tail=False):
    _,l,_,_,_=row
    i=int(l<0)
    q,dr,peak,terms=lines(row)
    floor=F(jmin)/Rmax
    if peak+F('9.8')*floor>340:
        return None
    base=[(F('1.59')+s,peak+F('8.21')*floor+t) for s,t in terms]
    left,right=floor,F(252)
    for s,t in base:
        assert s
        if s<0:
            left=max(left,(340-t)/s)
        else:
            right=min(right,(340-t)/s)
    if left>right:
        return None
    pieces=[]
    for om,z in offsets(prices,i,q):
        shift=beta*(1-1/om)*dr
        limits=[(s/gain,(t-upperD)/gain+shift) for s,t in base]
        if tail:
            limits.append((F(),-loT[i]/(Rmin if i else Rmax)-beta*dr/om))
        # E_z(v) plus 0.001 must fit below at least one affine bound.
        for s,t in limits:
            assert -a<s<b
            u=t-F(1,1000)
            lo=max(left,(a*z-u)/(a+s))
            hi=min(right,(b*z+u)/(b-s))
            if lo<=hi:
                pieces.append((lo,hi))
    last=left
    used=0
    for lo,hi in sorted(pieces):
        if lo>last:
            break
        if hi>last or not used:
            last=hi
            used+=1
    return bool(used) and last>=right,used,len(pieces)


def angular(prices):
    first=[]
    num=kept=0
    pieces=used=0
    for row in tuples():
        num+=1
        j=171502-row[0]
        test=directions(row,prices,j)
        if test is None:
            continue
        kept+=1
        if test[0]:
            used+=test[1]
            pieces+=test[2]
        else:
            first.append(row)
            for other in (directions(row,prices,46),directions(row,prices,j,True)):
                assert other and other[0],(row,other)
                used+=other[1]
                pieces+=other[2]
    assert first==[RA,RB] and (num,kept)==(1719,734)
    for i,row in enumerate(first):
        q,dr,peak,terms=lines(row)
        s,t=terms[i+1]
        base=upperD-peak-gain*beta*dr
        if i==0:
            base-=t
            rate=F('9.8')+s
        else:
            assert F('1.59')+s<0
            base+=F('1.59')*t/s
            rate=F('8.21')
        assert 0<base*Rmax/gain<bounds[i] and rate/gain>rates[i]
    return dict(total=num,nonempty=kept,remaining=first,intervals=pieces,used=used)


def budget_rows(i):
    # Test all possible integer differences y directly, without rounding either
    # endpoint of an inferred budget interval.
    row=(RA,RB)[i]
    risk,l,W,N,A=row
    q,dr,peak,terms=lines(row)
    bag,counts=costs(i)
    bills=[]
    for L,H,M in bag:
        J=L-rho*H
        T=M-L-F(A,W)*(H-L)
        tests=[]
        for s,t in terms:
            other=peak+gain*beta*dr-upperD+t
            c=(F('9.8')+s)*J+gain*T+other*p*H
            k=F('1.59')+s*eta0+other*p
            tests.append((c.numerator*k.denominator,k.numerator*c.denominator))
        for y in range(215*Rmax//1+1):
            if any(c+k*y>=0 for c,k in tests):
                continue
            B=H+y
            v=(J+eta0*y)/(B*p)
            bills.append(((L,H,M,B),v,T/(B*p)))
    assert len(bills)==(1269,16415)[i]
    return bills,dict(integer_counts=counts,cost_triples=len(bag),budgets=len(bills))


def scan(prices,i,rows):
    risk,l,W,N,A=(RA,RB)[i]
    q=1-F(W,N)
    dr=F(l,499000*W)/p
    values=offsets(prices,i,q)
    # Expand the two branches once. For fixed T/R_B a price excludes its
    # entire closed interval of v.
    pairs=[(z,beta*dr/om) for om,z in values]
    missed=0
    passed=[]
    ordinary=0
    digest=sha256()
    equality=[]
    for facts,v,t in rows:
        L,H,M,B=facts
        def crossed(point):
            z,f=point
            return t+f+max(a*(z-v),b*(v-z))
        if any(crossed(z)<0 for z in pairs):
            continue
        equal=[j for j,z in enumerate(pairs) if crossed(z)==0]
        if equal:
            assert facts==NATIVE[i] and len(equal)==1
            angle,center=values[equal[0]]
            assert angle==END[i] and center==v
            equality.append(facts)
            continue
        missed+=1
        digest.update(f'{L} {H} {M} {B}\n'.encode())
        if i==0 and (L,H,M)==CAP and B==H:
            passed.append(facts)
            continue
        top=(q+F(A,N))*nexp(F(M,B)+F(risk,500000))[1]
        low=q*nexp(F(L,B))[0]
        high=nexp(F(H,B)+beta)[0]
        if 100*(top-max(low,high))<cap[0]:
            ordinary+=1
        else:
            passed.append(facts)
    assert equality==[NATIVE[i]]
    if i==0:
        assert passed==[(*CAP,CAP[1])]
    else:
        assert len(passed)==60 and len(set(v[:3] for v in passed))==39
    return dict(tied=equality,missed=missed,below_cap=ordinary,remaining=passed,
                missed_sha256=digest.hexdigest())
