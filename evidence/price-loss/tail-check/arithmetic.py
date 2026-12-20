"""Rational certificates for one fixed native input. No search over problem inputs."""
from fractions import Fraction as Fr
from math import comb,factorial
import json

from read_tail import B,F0,FE,FM,HERE

Y = Fr(24968483,1000)
Q = Fr(7812944,1000)
U = Q+49900
bonus_L,bonus_M = Fr(13314,1000),Fr(8739,1000)
rM = Fr(171468,1000)
eta = Fr(FE,499)
lam = Fr(50000,B)
alpha = Fr(100,1)/Y-Fr(1,500)
sigma = Fr(1,1500)


def floor_text(x,d):
    n=x.numerator*10**d//x.denominator
    s='-' if n<0 else ''
    n=abs(n)
    return f'{s}{n//10**d}.{n%10**d:0{d}}'


def enc(ab,d=30):
    a,b=ab
    assert a<=b
    m=10**d
    ceil=Fr(-(-b*m//1),m)
    return [floor_text(a,d),floor_text(ceil,d)]


def diff(x,y):
    return x[0]-y[1],x[1]-y[0]


def decaying(t):
    # Reciprocal of the strictly positive series for exp(t), with geometric tail.
    t=Fr(t)
    assert 0<=t<=2
    term=total=Fr(1)
    for j in range(1,41):
        term*=t/j
        total+=term
    rest=(term*t/41)/(1-t/42)
    return 1/(total+rest),1/total


def score(f,g,r):
    scale=100*(Q+g)/U
    a,b=decaying(Fr(F0+50000*f,B)+r/500)
    return scale*a,scale*b


def loss_bound():
    # Evaluate the fixed scalar ceiling from the main note independently.
    # Check the three scalar class reduction by finite differences.
    A0,D0=10120013,3408509470013-10120013
    def comp(h,c):
        low=10000*(500-h)+h+9999*c+25000*(h*(h+1)+9999*c*(c-1))
        swing=50000*(10000*(500-h)*h+9999*c*(h-c))
        return low*D0-swing*A0
    assert (1+50000)*D0-50000*497*A0>0
    assert comp(14,1)==0<comp(14,0)
    for c in (0,1):
        assert comp(13,c)>comp(14,c)<comp(15,c)
        assert comp(15,c)+comp(13,c)>2*comp(14,c)
    a=Fr(A0,A0+D0)
    d=Fr(999,500)-a
    eL,eH=decaying(d)
    # Outward rounding here controls the size of nested rational powers.
    m=10**40
    lower=Fr((1-d*eH/(1-eH))*m//1,m)
    upper=Fr(-(-(1-d*eL/(1-eL))*m//1),m)
    assert lower<=upper
    lo=100*decaying(a)[0]*((1-eH)/d*decaying(upper)[0]-eH)
    hi=100*decaying(a)[1]*((1-eL)/d*decaying(lower)[1]-eL)
    return lo,hi


def tangent(f,r,b):
    return alpha*(rM-r)+(bonus_M-b)/Y+lam*(f-FM)


def comparison():
    L=score(0,bonus_L,Fr(0))
    E=score(FE,Fr(49900),Fr(499))
    M=score(FM,100*rM+bonus_M,rM)
    N=score(FM+20000,100*rM,rM)
    assert M[0]>N[1] and N[0]>E[1] and E[0]>L[1]
    assert 100*(Q+3900+bonus_L)/U<21<N[0]
    ideal=loss_bound()
    loss=diff(M,E)
    rem=diff(ideal,loss)
    assert 0<rem[0] and rem[1]<Fr(398,10**9)
    # The middle word is strictly below both the risk and cost chords.
    assert eta==Fr(66745688,499) and 130000<eta<135000
    assert 499000*FM-FE*171468==16
    assert bonus_L*(499-rM)-499*bonus_M==Fr(48,10**6)
    risk_gap=bonus_L*(1-rM/499)-bonus_M
    cost_gap=bonus_L+(49900-bonus_L)*FM/FE-100*rM-bonus_M
    assert 0<risk_gap<cost_gap<Fr(121,10**9)
    assert min(bonus_L*Fr(532,499000),bonus_L/499+risk_gap)>Fr(14,1000)
    # F >= eta R, by the three geometric cases.
    assert 10000*14*229 < eta*(14+229)
    assert 260000<2*eta<1570000
    assert 10000*243+10000*229-4-6759==4713237
    assert 4713237>eta*Fr(29468,1000)
    assert 7*86*10000>eta*Fr(27468,1000)
    assert 145000>eta
    # L(w) is a lower bound on log(P_M/P_w).
    e=tangent(FE,Fr(499),Fr(0))
    l=tangent(0,Fr(0),bonus_L)
    assert l<0<e
    slope=alpha-lam*eta
    assert slope>0
    assert e==tangent(499*eta,Fr(499),Fr(0))
    assert tangent(eta*(rM-1),rM-1,bonus_M)>0
    # Stronger: the second-best actual word is N, including all ties.
    assert tangent(FM+20000,rM,Fr(0))>0
    assert 20000*lam+bonus_M/(Y-bonus_M)<sigma
    assert 0<2*alpha-260000*lam
    assert min(1570000*lam-2*alpha,alpha,2*alpha)>sigma
    assert bonus_M/Y+30000*lam>sigma
    assert e+alpha>sigma
    gaps={(d,k):e+2*alpha*(d+k)-20000*lam*d*k for d in (1,229) for k in (1,14)}
    assert min(gaps.values())>sigma
    return dict(L=enc(L),E=enc(E),M=enc(M),N=enc(N),loss=enc(loss),gap_to_runner=enc(diff(M,N)),
                upper=enc(ideal),remaining=enc(rem),expense_ratio=str(eta),
                tangent=str(alpha),price_tie_deficits=[str(risk_gap),str(cost_gap)],
                tangent_L=str(l),tangent_E=str(e),corners={str(k):str(v) for k,v in gaps.items()})


def counts_from_slots():
    # A different count: once Z_229 is placed, list the residual occupancy
    # patterns in the anchored region, not the placements of named tail tasks.
    total=0
    by_late_X=[0]*15
    for h in range(15):
        counted=0
        ways=comb(228+h,h)
        for pattern in range(1<<(14-h)):
            pending=h
            multiplicity=1
            for j in range(14-h):
                if pattern>>j&1:
                    pending+=1
                else:
                    multiplicity*=pending+1
            multiplicity*=factorial(14)//factorial(14-pending)
            by_late_X[14-pending]+=multiplicity*ways
            counted+=multiplicity
        assert counted==15**(14-h)*factorial(14)//factorial(14-h)
        total+=ways*counted
    assert sum(by_late_X)==total and by_late_X[0]==comb(243,14)*factorial(14)
    return dict(total=total,by_late_X=by_late_X)


if __name__=='__main__':
    data=dict(values=comparison(),counts=counts_from_slots())
    print(json.dumps(data,indent=2))
    assert (HERE/'arithmetic.json').read_bytes()==(json.dumps(data,indent=2)+'\n').encode('ascii')
