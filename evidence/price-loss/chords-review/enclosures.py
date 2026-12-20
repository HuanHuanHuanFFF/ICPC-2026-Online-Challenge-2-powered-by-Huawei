"""Independent exact-rational enclosures. No production imports or graph search."""
from fractions import Fraction as F
from functools import lru_cache
from math import floor,ceil
import json,sys
from pathlib import Path
from hashlib import sha256

HERE=Path(__file__).resolve().parent
T0=F(867839,187134800000)
T1=T0+F(5018,10**15)
BAR=F(4638,10**9)
M=50000
D=F(998,1000)
CAP=49900
QA,QB=F('7828.362'),F('7828.361')
q=QA/(CAP+QA)
alpha=F(171467,499000)
target=F('8.21391094197308815')
Dcap=F('7.514')
SCALE=10**52


def decimal(x,up=False,digits=35):
    scale=10**digits
    a=ceil(x*scale) if up else floor(x*scale)
    sign='-' if a<0 else ''
    return sign+f'{abs(a)//scale}.{abs(a)%scale:0{digits}d}'


def interval(L,U):
    assert L<=U
    return decimal(L),decimal(U,True)


@lru_cache(512)
def neg(v):
    """Bound exp(-v) via a *positive* Taylor sum for exp(v/16),
    reciprocal, then four squarings. Directed rounding at each operation."""
    assert 0<=v<=3 and isinstance(v,F)
    a,b=v.numerator,16*v.denominator
    n,d=1,1
    for j in range(32,0,-1):
        n,d=b*j*d+a*n,b*j*d
    # n/d = sum to degree 32, d=32! b^32. Tail < 2*first omitted term.
    l=SCALE*d*b*33//(n*b*33+2*a**33)
    u=(SCALE*d+n-1)//n
    for _ in range(4):
        l,u=l*l//SCALE,(u*u+SCALE-1)//SCALE
    assert 0<=u-l<=32
    return F(l,SCALE),F(u,SCALE)


@lru_cache(16)
def span(ability):
    """Rational enclosure of log(1+49900/Q), by monotone sign comparisons."""
    h=ability/(ability+CAP)
    grid=10**42
    left,right=19*grid//10,2*grid
    assert h<neg(F(left,grid))[0] and neg(F(right,grid))[1]<h
    while left+1<right:
        a=(left+right)//2
        lo,hi=neg(F(a,grid))
        if lo>h: left=a
        elif hi<h: right=a
        else: raise ArithmeticError('unresolved logarithm')
    return F(left,grid),F(right,grid)


def lower_residual(r,y,gamma,threshold):
    """Evaluate the minimum linear form through cumulative tail constraints.
    The sum of the first h masses is >= max(0,1-(r-h) gamma)."""
    assert gamma*r>=1 and r>=1
    a=(threshold-gamma/M)*499/(2*y-1)
    assert 0<=a<F(2,10000)
    coeff=[F(2*(r-j)+1)-9999*a*max(0,y+1-j) for j in range(1,r+1)]
    assert all(u>v for u,v in zip(coeff,coeff[1:]))
    return (coeff[-1]+sum((coeff[j-1]-coeff[j])*max(F(0),1-(r-j)*gamma)
                          for j in range(1,r))+2*r*gamma/M-a*10001*y)


def all_vertices(threshold,gap):
    """Keep every r, including the extra empty positions. The minimum is
    concave between successive breakpoints, separately in each y-piece."""
    trace=[]
    for r in range(5,66):
        for y,a,b in [(7,F(0),F(1,10)),(4,F(1,10),M*BAR)]:
            # A zero-length interval at 1/10 is included deliberately.
            lo=max(a,F(1,r))
            hi=min(b,M*threshold)
            if r==8:
                lo=max(lo,gap)
            if lo>hi: continue
            cuts={lo,hi}|{F(1,j) for j in range(1,r+1) if lo<=F(1,j)<=hi}
            for g in sorted(cuts):
                val=lower_residual(r,y,g,threshold)
                assert val>0,(r,y,g,val)
                trace.append((val,r,y,g))
    m,r,y,g=min(trace)
    return dict(checks=len(trace),worst=dict(r=r,y=y,gamma=str(g),positive_min=str(m)))


def fee():
    assert T0==F(1,400000)+(8+F(2,M))/3742696
    assert T0<T1<BAR and F(2,9999)>BAR
    assert F(20000*249)/(1-BAR*9999/2)<5120000
    assert F(4,M)/BAR**2>3710000
    assert F(4,5120000*M)>F(3952,10**9)**2
    z=(BAR-F(3952,10**9))*9999/(2-9999*BAR)
    assert z<F('0.00352')
    assert F(3710000,20000*249)*(F(2,499)-F('0.00352'))>F('0.00036')
    assert 3710000*(1-F('0.00352'))>184*20000
    assert 4*M*BAR<1
    for y,l in ((4,F(1,10)),(7,F(0))):
        a=(BAR-l/M)*499/(2*y-1)
        assert a<F('0.0002')
        assert F('0.00036')-a>F('0.00016')
        assert 2-9999*(BAR+a)>F('0.07')
    exception=lower_residual(8,4,F(1,8),T0)
    assert -F(8,10**8)<exception<0
    assert exception+min(F('0.00016'),F('0.07')/400000,F(1,400000))>0
    wcap=F(499,7)*(40004+9999*F(10,8))
    assert floor(8*wcap)==8*3742696
    plain=all_vertices(T0,F(1,8)+F(1,8*400000))
    narrow=all_vertices(T1,F(50000,399998))
    near=lower_residual(8,4,F(1,8),T1)
    limit=F('0.000022121')
    assert -limit<near<0
    assert (F(1,399992)-F(1,399998))*3710000*(1-z)>limit
    assert min(F(1,400000)*17,F(49999,400000),F('0.00016'))>limit
    high=F(499,7)*(40004+9999*10*F(50000,399998)+9999*limit/F('.07'))
    assert high<3743000
    assert (T1-T0)*400000*3743000<Dcap
    return dict(primary=plain,near=narrow,exception=str(exception),near_exception=str(near),
                price_limit=str(wcap),max_9999Z_over_W=str(z),near_W_upper=decimal(high,True))


def quality_gap_at(ability,low,high,balanced,threshold=T0):
    """Evaluate the stationary-quality upper envelope at a fixed ability."""
    p=ability/(CAP+ability)
    assert 0<1/high-ability/CAP<=1/low-ability/CAP<1
    exp_low=neg(1-low*ability/CAP)[0]
    exp_high=neg(1-high*ability/CAP)[1]
    base_low,base_high=(p,p) if balanced else (neg(high)[0],neg(low)[1])
    lower=(1-p)*exp_low/high-base_high
    upper=(1-p)*exp_high/low-base_low
    assert 0<lower<=upper
    return (100*neg(threshold*(high-D))[0]*lower,
            100*neg(threshold*(low-D))[1]*upper)


def grid_gap(quality,t=T0):
    lo,hi=span(QA)
    return (100*neg(t*(hi-D))[0]*((q+(1-q)*quality)*neg(hi*quality)[0]-q),
            100*neg(t*(lo-D))[1]*((q+(1-q)*quality)*neg(lo*quality)[1]-q))


def envelope():
    # Uniform derivative and stationary-point comparisons in the proof.
    E2=neg(F(2))
    E1=neg(F(1))
    E0=neg(D)
    assert E2[0]>F(5,37) and neg(F(3))[0]>F(1,21)
    assert F(1,2)-E2[1]/(1-E2[1])>F('.34')
    assert 1/D-E0[0]/(1-E0[0])<F('.42')
    assert F('.34')*D*(1-F('.42')*F('2.2'))/21>T1
    assert E2[0]-E1[1]/F('1.9')**2>T1
    dmax=D+1/(1+T0)
    assert QB/(QB+CAP)<neg(dmax)[0]<=neg(dmax)[1]<q
    lo,hi=span(QA)
    assert hi<dmax
    lower_q=quality_gap_at(QB,dmax,dmax,False)
    upper_q=quality_gap_at(QA,lo,hi,True)
    next_q=quality_gap_at(QA+F('.001'),*span(QA+F('.001')),True)
    assert max(lower_q[1],next_q[1])<target<upper_q[0] and upper_q[1]<F('8.213910942028289')
    # At d=1.99, for the unconstrained balanced envelope it suffices to
    # ignore the positive base fee factor.
    h=F('1.99')
    el,eu=neg(h)
    short=100*((1-el)*neg(1-h*eu/(1-eu))[1]/h-el)
    assert short<target
    assert F('.3')<1/h-QA/CAP<F('.4')
    for s in [F('.3'),F('.4')]:
        assert 100*((q+(1-q)*s)*neg(h*s)[1]-q)<target
    # This holds also if the cost-grid surplus m/Delta up to .001 is retained.
    assert E2[0]-F('.401')*(q+(1-q)*F('.4'))*neg(h*F('.3'))[1]>F('.02')
    assert (1+F(1,50_000_000))*target>upper_q[1]
    x_min=F('.992')
    best_min,best_max=grid_gap(alpha)
    assert F(171466,499000)<1/hi-QA/CAP<1/lo-QA/CAP<alpha
    neighbors={i:interval(*grid_gap(F(i,499000))) for i in (171466,171467,171468)}
    assert max(grid_gap(F(i,499000))[1] for i in (171466,171468))<target
    assert grid_gap(alpha,T1)[1]<target
    # Gain of the true champion and penalty-budget relation imply m<3.
    assert target+100*q*neg(T1)[0]>F('21.7')
    assert (best_max-target)*1497200000000/x_min<3*F('21.7')
    return dict(T0=str(T0),T1=str(T1),upper=interval(*upper_q),lower_Q=interval(*lower_q),
                upper_Q_next=interval(*next_q),balanced_span=interval(lo,hi),
                dmax_upper=decimal(dmax,True),short_bound=decimal(short,True),risk_bounds=neighbors,
                joint_grid_at_T1_upper=decimal(grid_gap(alpha,T1)[1],True))


def save(name,body):
    path=HERE/name
    if sys.argv[1:]==['--record'] and not path.exists(): path.write_bytes(body)
    else: assert path.read_bytes()==body
    print(path.name,sha256(body).hexdigest())


if __name__=='__main__':
    result=dict(fee=fee(),score=envelope())
    body=(json.dumps(result,indent=2)+'\n').encode()
    print(body.decode())
    save('bounds.json',body)
