"""Finite checks of the second term, independent of the upstream price generator.

Decimal is used for point proposals only, and to display proved rational boxes.
All signs, enclosures and integer minima are checked on outward integer grids.
"""
from decimal import Decimal as D, localcontext, ROUND_FLOOR, ROUND_CEILING
from fractions import Fraction
from math import factorial
from pathlib import Path
import hashlib
import json


S = 10**96
KS = (20,30,40,48,60,64,72,80,96,100,120)
DELTA = D("1e-73")
END = D("1e-31")
STOP = D("1e-98")


def fraction(x):
    assert not isinstance(x,float)
    return Fraction(x)


def lower(x):
    return fraction(x)*S//1


def upper(x):
    return -((-fraction(x))*S//1)


def display(v,direction,n):
    with localcontext() as ctx:
        ctx.prec=n
        ctx.rounding=direction
        return format(D(v)/D(S),f".{n-1}E")


class I:
    """Internal endpoints in units 1/S. Use box() with ordinary numbers."""
    __slots__ = ("a","b")
    def __init__(self,a,b=None):
        self.a=a
        self.b=a if b is None else b
        assert type(self.a) is int and type(self.b) is int and self.a<=self.b

    def __neg__(self):
        return I(-self.b,-self.a)

    def __add__(self,y):
        y=box(y)
        return I(self.a+y.a,self.b+y.b)

    __radd__=__add__

    def __sub__(self,y):
        return self+-box(y)

    def __rsub__(self,y):
        return box(y)+-self

    def __mul__(self,y):
        if type(y) is int:
            return I(self.a*y,self.b*y) if y>=0 else I(self.b*y,self.a*y)
        y=box(y)
        z=(self.a*y.a,self.a*y.b,self.b*y.a,self.b*y.b)
        return I(min(z)//S,-(-max(z)//S))

    __rmul__=__mul__

    def __truediv__(self,y):
        if type(y) is int and y>0:
            return I(self.a//y,-(-self.b//y))
        y=box(y)
        assert y.a>0
        return self*I(S*S//y.b,-(-S*S//y.a))

    def __rtruediv__(self,y):
        return box(y)/self

    def __pow__(self,n):
        assert type(n) is int and n>=0
        v=box(1)
        x=self
        while n:
            if n%2:
                v=v*x
            x=x*x
            n//=2
        return v

    def __abs__(self):
        return I(max(0,self.a,-self.b),max(-self.a,self.b))

    def show(self,n=8):
        return "["+display(self.a,ROUND_FLOOR,n)+", "+display(self.b,ROUND_CEILING,n)+"]"

    __repr__=show

    def inside(self,lo,hi):
        assert upper(lo)<self.a<=self.b<lower(hi),(self,lo,hi)


def box(x,y=None):
    if isinstance(x,I):
        assert y is None
        return x
    if type(x) is int and y is None:
        return I(x*S)
    return I(lower(x),upper(x if y is None else y))


def exp(x):
    x=box(x)
    assert 0<=x.a<=x.b<=2*S
    a=b=S
    for k in range(120,0,-1):
        a=S+a*x.a//(S*k)
        b=S-(-b*x.b//(S*k))
    return I(a,b+1)


def log(x):
    x=box(x)
    assert 0<x.a<=x.b<=S
    y=(1-x)/(1+x)
    assert 0<=y.a<=y.b<=77*S//100
    z=y*y
    a=b=0
    for k in range(999,0,-2):
        a=S//k+a*z.a//S
        b=-(-S//k)-(-b*z.b//S)
    return -2*y*I(a,b)+I(-1,0)


def constants(t,ex):
    e=ex(t)
    a=1-t/(e-1)
    v=1/e
    f=ex(a)
    p=(1-v)/t
    d=p/f-v
    c=(f-1)/a
    r=c*(t-a)/(e-f)
    beta=((e-1)/t-f)/((t-a)*c)
    return e,a,v,p,d,c,r,beta


def coefficients(t):
    e,a,v,p,d,c,r,beta=constants(t,exp)
    f=exp(a)
    da=(t*e-e+1)/(e-1)**2
    dp=(v-p)/t
    dg=(dp-p*da)/f+v
    F=1-(1-a)*f
    dF=a*f*da
    y=1-F/a
    dy=F*da/a**2-dF/a
    kappa=(dF/F-(1-da)/(t-a)-dy/y)/dg
    H=p/d-dp/dg
    assert kappa.a>0 and H.a>0
    return H,kappa


def equations(x,P,Q,t,d,e,left,ex,ln):
    """Return Phi(U)-(Q-P)x and its x and variable-price derivatives."""
    f=ex(x)
    U=(Q*x-d*f)/(f-1)
    Up=(Q*(1-x)-U)/(f-1)
    Upp=(-Q-(1+f)*Up)/(f-1)
    if left:
        F=(e-1)*U-P*t-(Q-P)*x
        slope=e-1
        Fxx=slope*Upp
        Fy=(e-1)*x/(f-1)-x
        Fxy=(e-1)*(f-1-f*x)/(f-1)**2-1
    else:
        F=1-U+P*ln(U)-(Q-P)*x
        slope=P/U-1
        Fxx=slope*Upp-P*(Up/U)**2
        Fy=ln(U)+x
        Fxy=Up/U+1
    Fx=slope*Up-(Q-P)
    return F,Fx,Fxx,Fy,Fxy,U,Up


def next_hint(t,d,e,x,y,q,left):
    # Approximate either frontier, using two equations in two unknowns.
    for _ in range(20):
        P,Q=(q,y) if left else (y,q)
        f,fx,fxx,fy,fxy,*_=equations(x,P,Q,t,d,e,left,D.exp,D.ln)
        if max(abs(f),abs(fx))<STOP:
            return x,y
        det=fx*fxy-fxx*fy
        x,y=x+(fxy*(-f)+fy*fx)/det,y+(fxx*f-fx*fx)/det
    raise AssertionError((x,y,q))


def test_signs(X,T,E,d,V,P,Q,left):
    assert 0<X.a<=X.b<T.a and 0<P.a<=P.b<Q.a<=Q.b<S
    F,Fx,_,_,_,U,Up=equations(X,P,Q,T,d,E,left,exp,log)
    assert 0<U.a and (U.b<V.a if left else U.a>V.b)
    assert ((U+d)*exp(X)).b<S
    return F,Fx,U,Up


def checked_step(t,T,d0,d,e0,E,V,x,y,inp,left):
    """Enclose next price using the two corners with opposite conclusions."""
    out=box(y-DELTA,y+DELTA)
    P,Q=(inp,out) if left else (out,inp)
    # No missing interval at this corner. Re-centre x at the perturbed
    # prices, then use global support lines with a verified slope error.
    P0,Q0=(I(P.a),I(Q.a)) if left else (I(P.b),I(Q.b))
    z=x
    for _ in range(2):
        _,fx,fxx,*_=equations(z,D(P0.a)/S,D(Q0.a)/S,t,d0,e0,left,D.exp,D.ln)
        z-=fx/fxx
    F,Fx,U,Up=test_signs(box(z),T,E,d,V,P0,Q0,left)
    assert Up.a>0 and (left or P0.a>U.b)
    assert (F+T*abs(Fx)).b<0,(F,Fx,x,y,left)
    # Strict witness at the opposite corner. Reduce v=U(x) by an
    # infinitesimal amount to get strict loss at both prices.
    P1,Q1=(I(P.b),I(Q.b)) if left else (I(P.a),I(Q.a))
    F,*_=test_signs(box(x),T,E,d,V,P1,Q1,left)
    assert F.a>0,(F,x,y,left)
    return out


def first(t,T,d0,d,p,V,left):
    if left:
        tau=min(t,D(1))
        price=d*exp(tau)/box(tau)
        assert (d*exp(tau)).b<S
        return d0*tau.exp()/tau,price
    y=D(".66")
    for _ in range(15):
        y+=(y*(1-y.ln())+d0-1)/y.ln()
    out=box(y-DELTA,y+DELTA)
    assert (I(out.a)*(1-log(I(out.a)))+d-1).b<0
    assert (I(out.b)*(1-log(I(out.b)))+d-1).a>0
    assert out.a>max(V.b,p.b) and (out+d).b<S
    return y,out


def tail(T):
    """Check constants in the 1000*z^2 two-sided remainder, z in (0,1e-6]."""
    E,a,V,p,d,c,r,beta=constants(T,exp)
    f=exp(a)
    Z=box(0,"1e-6")
    for rho in (r,beta):
        (rho-1000*Z).inside(".01",".7")
        (rho+1000*Z).inside(".01",".7")
    # Left, H on x<=1. H' < 0 thereafter.
    assert (a*(exp(T-a)-1)).a>upper(".2")
    assert ((p-Z)*(E-1-T)/exp(1)).a>upper(".02")
    assert abs((1+T-a)/f-1).b<S
    assert (V-r*Z/c).a>0 and ((V+d)*f).b<S
    assert Fraction(1,1)/(2*Fraction(".02"))<200
    # Right, J near x=a. Globally U<=Q-ed<p for these small z.
    assert (Z-d*exp(1)).b<0
    h=1/(c*V)
    assert (p*h**2/2+beta*h).b<20*S
    assert (T-a-Z*h).a>upper(".57")
    slope=(f*(1-a)-1)/(f-1)**2
    R=beta+1000*Z
    der=R-1+((p+R*Z)/(V+Z/c)-1)*slope
    assert -6*S<der.a<=der.b<0
    X=I(a.a-upper(".001"),a.b)
    top=p+R*Z
    _,_,Jxx,_,_,U,_=equations(X,top,p+Z,T,d,E,False,exp,log)
    assert U.a>0 and Jxx.b<lower("-.2")
    assert 6*Z.b<lower(".0002")
    assert Fraction(36,1)/(2*Fraction(".2"))+20<570
    assert ((V+Z/c+d)*f).b<S


def frontier(t,T,left):
    e0,a0,v0,p0,d0,c0,r0,beta0=constants(t,D.exp)
    E,a,V,p,d,c,r,beta=constants(T,exp)
    rho0,rho=(r0,r) if left else (beta0,beta)
    q,front=first(t,T,d0,d,p,V,left)
    n=1
    while abs(q-p0)>END:
        x,y=next_hint(t,d0,e0,a0,p0+rho0*(q-p0),q,left)
        front=checked_step(t,T,d0,d,e0,E,V,x,y,front,left)
        q=y
        n+=1
        assert n<500
    z=p-front if left else front-p
    z.inside(0,"1e-6")
    est=z/rho**n
    err=1000*z/(box(".3")*rho)
    assert err.b<lower("1e-25")
    result=I((est*(1-err)).a,(est*exp(err)).b)
    print(("A" if left else "B")+f" n={n}",result.show(24))
    return result


def minimum(values):
    """Find integer minimizing the entire enclosure, check strict separation."""
    a,i=min((v.a,j) for j,v in enumerate(values))
    b=min(v.b for v in values)
    assert b<min(v.a for j,v in enumerate(values) if j!=i)
    return i+1,I(a,b)


def compare(k,limits,T,A,B):
    _,_,_,_,d,_,r,beta=constants(T,exp)
    H,kappa=coefficients(T)
    exact=box(*limits)-d
    assert exact.a>0
    one=[]
    two=[]
    for n in range(1,k+1):
        m=k+1-n
        R=B*beta**m
        one.append((A*r**n+R)/H)
        two.append(one[-1]*(1+kappa*m*R/H))
    i,v=minimum(one)
    j,w=minimum(two)
    gap=w-v
    assert gap.a>0
    residual=exact-v
    residual2=exact-w
    low_quality=20*(exact.b-exact.a)>gap.a
    ratio=abs(residual2)/abs(residual) if residual.a>0 else None
    status="coarse" if low_quality else "ok" if ratio is not None and ratio.b<S//5 else "outside"
    print(k,i,j,residual.show(6),gap.show(6),str(ratio) if ratio else "?",status)
    return status


def main():
    assert __debug__
    assert 2**122*S<factorial(121)
    y=Fraction(77,100)
    assert 2*S*y**1001<1001*(1-y*y)
    upstream=Path(__file__).resolve().parent.parent/"wave_check.json"
    content=upstream.read_bytes()
    print("wave_check.json sha256",hashlib.sha256(content).hexdigest())
    data=json.loads(content)["results"]
    for span in ("0.998","1.998"):
        print("t",span)
        t,T=D(span),box(span)
        tail(T)
        A=frontier(t,T,True)
        B=frontier(t,T,False)
        H,kappa=coefficients(T)
        print("H",H.show(24),"kappa",kappa.show(24))
        print("K n1 n2 true_minus_first second_minus_first abs_ratio status")
        limits={row["k"]:row["d"] for row in data[span]}
        stats=[compare(k,limits[k],T,A,B) for k in KS]
        print("from K=40",{key:stats[2:].count(key) for key in ("ok","outside","coarse")})


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=126
        main()
