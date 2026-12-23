"""Independent scalar audit of the two-support bound. No imported enumeration."""
from fractions import Fraction as R
from pathlib import Path
from hashlib import sha256
import sys,json,gzip
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from read_native import negative,scaled,subtract,text

L0,H0=10120013,3408509470013
D0=H0-L0
RHO=R(L0,H0)
RHO1=RHO+R('2.51e-11')
L,H,M=10118739,3408065080189,1171083369279
D=H-L
N,W,A,P=55994284,48401088,16631545,499000
RISK=171466
G=49900000-W
Q=N-49900000
BETA=R(P,500000)
CROSS=500000000
BASE=2343*CROSS
EXCESS=R('2.45e-10')
TAU=R('2e-10')
DB=R('2.5e-11')
T0=1+BETA-RHO
T1=T0-TAU-DB
SCORE_H=scaled(R(100),1+BETA)
SCORE_M=scaled(R(100)*(N-W+A)/N,R(M,H)+R(RISK,500000))
GOAL=subtract(SCORE_M,SCORE_H)


def en(v,n=35):
    assert v[0]<=v[1]
    return text(v[0],False,n),text(v[1],True,n)


def verify(records):
    for name,data in records.items():
        if not isinstance(data,bytes):
            data=(json.dumps(data,indent=2)+'\n').encode()
        p=HERE/name
        archive=name.endswith('.gz')
        if sys.argv[1:]==['--record'] and not p.exists():
            p.write_bytes(gzip.compress(data,mtime=0) if archive else data)
        raw=gzip.decompress(p.read_bytes()) if archive else p.read_bytes()
        assert raw==data
        print(name,'unpacked',sha256(raw).hexdigest())


def box():
    hits=[]
    count=0
    second=None
    for i in range(1,501):
        for j in range(i+1):
            count+=1
            # i hot, j hot with full price. Arrange all pairs directly.
            a=i-j
            base=(500-a)*10000+a+i*50000
            same=50000*(10000*j*(j-1)//2+a*(a-1)//2)
            low=base+same+50000*j*a
            high=base+same+500000000*(j*a+i*(500-i))
            if low*H0==high*L0:
                hits.append((i,j,low,high))
            else:
                assert low*RHO1.denominator>high*RHO1.numerator
                if second is None or low*second[3]<high*second[2]:
                    second=(i,j,low,high)
    assert hits==[(14,1,L0,H0)]
    for u,v in [(-9999,-9999*700001),(499950000,0),(0,-499950000),
                (10014,5000001),(50001,650001)]:
        assert R(L0+u,H0+v)>RHO1
    assert (RHO1-RHO)*H0/(1-RHO1)<86
    assert 4860001*RHO-14>R('.42955')
    assert 4870001*RHO-13>R('1.45924')
    assert 86<210*R('.42955')
    assert 50000-210>86
    assert 486>86
    assert (650001-210)*RHO-1>R('.929')
    assert (700001-210)*RHO-1>R('1.077')
    assert 86<93*R('.929')
    assert H0-210*4870013-93*700001>3407400000000
    assert 3407400000000-L0>3407300000000
    return dict(count=count,exact=hits,second=second)


def envelope(u,t):
    # Rational enclosure for the maximum after replacing q by exp(-t).
    qa,qb=negative(t)
    lo=1/t-qb/(1-qb)
    hi=1/t-qa/(1-qa)
    lower=(1-qb)/t*negative(t*hi)[0]-qb
    upper=(1-qa)/t*negative(t*lo)[1]-qa
    return (100*negative(u)[0]*lower,100*negative(u)[1]*upper),(lo,hi)


def narrow():
    cap,r0=envelope(RHO,T0)
    assert cap[1]-GOAL[0]<EXCESS
    assert negative(R(2))[1]<R(1,7)
    assert negative(R(1))[0]>R(100,272)
    assert R(1,21*9)*R('.495')*R('.28')>R('.0006')>RHO/(1-RHO)
    assert envelope(RHO,T0-R(1,500000))[0][1]<GOAL[0]
    assert cap[1]*R(99899999,99900000)<GOAL[0]
    assert envelope(RHO*(1-TAU),T0-(1-RHO)*TAU)[0][1]<GOAL[0]
    assert envelope(RHO+DB,T0-DB)[0][1]<GOAL[0]
    assert DB/(1-TAU)<RHO1-RHO
    lower=GOAL[0]+SCORE_H[0]
    assert lower>R('21.77')
    eps=R('4.8e-6')
    assert lower*(1-eps)*eps**2/2>EXCESS
    r1=envelope(RHO,T1)[1]
    low=r0[0]-eps/T1
    high=r1[1]+eps/T1
    assert R('.343618')<low<high<R('.343624')
    assert 100*negative(RHO+DB+T0*high)[0]*(1-high)>32
    assert 100*negative(RHO+DB)[0]*(1-(1-low)*negative(T1*low)[1])>66
    qlo=R(text(negative(T0)[0],False,19))-R('8e-12')
    qhi=R(text(negative(T0)[1],True,19))+R('4e-11')
    assert qlo<negative(T0)[0]-EXCESS/32
    assert qhi>negative(T1)[1]+EXCESS/66
    assert R('.1356')<qlo<qhi<R('.13561')
    assert (1-qhi)*49900000>43000000
    dr=EXCESS/lower/BETA
    assert P*low>171465 and P*(high+dr)<171468
    assert dr*49900000*P<281
    assert EXCESS/lower*H0/(1-TAU)<40
    return dict(cap=en(cap),w_band=en((low,high)),q_band=en((qlo,qhi),19),
                residual_upper=text(dr*49900000*P,True,12)),qlo,qhi


def physical():
    # One missing hot output or a price unit modifies T by bounded amounts.
    for w in [R('.343618'),R('.343624')]:
        assert 4860000-w*4859987<3200000
        assert 4870014-w*4869988<3200000
        assert 14+w*4870014<1680000
    assert R(3200000)/R('.42955')>R(700000)/R('.929')
    assert R(1680000)/R('.42955')>R(700000)/R('.929')
    assert R('.343618')*D0-2342*CROSS>35*1680000/R('.42955')
    assert BASE-13*50000-R(171467,P)*D0-40>35*3200000/R('.42955')
    # Weighted endpoint score strictly increases with z, for fixed lambda.
    assert R('.343624')+RHO1< R('.344')
    assert R('.13561')+R('.343624')*(1-R('.13561'))<R('.434')
    assert R('43.4')*negative(R('.343618')*(1-TAU)+R(171466,500000))[1]<22
    assert R('.344')*22<R(8,13)*SCORE_H[0]
    assert (1-R('.343624'))*R('21.77')>R(5,13)*R('13.561')
    # Must also hold with actual C_M/C_H including up to 40 fee units.
    assert R('.343624')+RHO1+R(40,3407400000000)<R('.344')


def scalar(qlo,qhi):
    lam=RHO+R(35,H0)
    survivors=[]
    tested=[]
    for m in (171466,171467):
        for first in range(P):
            ell=m*first%P
            if ell>280:continue
            start=first+P*((43000001-first+P-1)//P)
            for width in range(start,49900001,P):
                a=(m*width-ell)//P
                assert 0<a<width and m*width==P*a+ell
                for n in range(max(49900000,int(width/(1-qlo))+1),int(width/(1-qhi))+1):
                    q=1-R(width,n)
                    w=R(a,width)
                    if not qlo<q<qhi:continue
                    assert R('.343618')<w<R('.343624')
                    candidate=scaled(100*(q+R(a,n)),w+(1-w)*lam+R(m,500000))
                    cheap=scaled(100*q,lam)
                    bound=candidate[1]-max(SCORE_H[0],(8*SCORE_H[0]+5*cheap[0])/13)
                    row=(m,ell,width,n,a)
                    tested.append((row,text(bound,True,27)))
                    if bound>=GOAL[0]:
                        survivors.append(row)
    assert survivors==[(RISK,8,W,N,A)]
    assert len(tested)==20
    return dict(relaxed=tested,survivors=survivors)


def narrowed_fees():
    w=R(A,W)
    jlim=(R(M,H)-RHO-(1-RHO)*w)*H0/(1-w)
    j=R('45.534')
    assert jlim<j and (1-w)*j<30
    assert w*D0-2342*CROSS>j*1680000/R('.42955')
    assert BASE+CROSS-w*D0-13*50000-30>j*3200000/R('.42955')
    assert BASE-w*D0-13*50000-30>273398000
    assert j<R('.42955')*107
    assert R(3200000)*83+R(700000)*(j-R('.42955')*83)/R('.929')<273398000
    assert 84*R('.42955')+10*R('1.02969')>j
    assert 84*R('.42955')+11*R('.929')>j
    assert (2343-5)//6==389
    assert 3890000-w*4859987<2221000
    assert 2221000*106+3200000*9+700000*10<273398000
    return dict(jlim=en((jlim,jlim),23),crossings_plus_rank=2343,
                p=[84,106],s=[0,9],h=[0,10],k=[0,4])


if __name__=='__main__':
    assert __debug__
    scope,qlo,qhi=narrow()
    physical()
    result=dict(box=box(),continuous=scope,quality=scalar(qlo,qhi),fees=narrowed_fees(),
                target=en(GOAL))
    print(result['continuous'],result['quality']['survivors'],result['fees'])
    verify({'projection.json':result})
