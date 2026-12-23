"""Independent rational enclosures at the possible period-two resonance."""
from fractions import Fraction as Q
from math import factorial


SCALE=10**33


class Box:
    """Endpoints are fractions. Every operation rounds out to the working grid."""
    def __init__(self,lo,hi=None):
        if type(lo) is float or type(hi) is float:
            raise TypeError("decimal strings only")
        self.lo=Q((Q(lo)*SCALE)//1,SCALE)
        self.hi=Q(-((-Q(hi if hi is not None else lo)*SCALE)//1),SCALE)
        assert self.lo<=self.hi

    def __neg__(self):
        return Box(-self.hi,-self.lo)

    def __add__(self,y):
        y=box(y)
        return Box(self.lo+y.lo,self.hi+y.hi)

    __radd__=__add__

    def __sub__(self,y):
        return self+-box(y)

    def __rsub__(self,y):
        return box(y)+-self

    def __mul__(self,y):
        y=box(y)
        t=[a*b for a in (self.lo,self.hi) for b in (y.lo,y.hi)]
        return Box(min(t),max(t))

    __rmul__=__mul__

    def __truediv__(self,y):
        y=box(y)
        assert y.lo>0
        return self*Box(1/y.hi,1/y.lo)

    def __rtruediv__(self,y):
        return box(y)/self

    def __pow__(self,n):
        assert n>=0
        r=Box(1)
        for _ in range(n):
            r=r*self
        return r

    def inside(self,a,b):
        assert Q(a)<self.lo<=self.hi<Q(b),(self,a,b)

    def size(self):
        return max(abs(self.lo),abs(self.hi))

    def __repr__(self):
        scale=10**13
        def show(x):
            return ("-" if x<0 else "")+f"{abs(x)//scale}.{abs(x)%scale:013d}"
        return "["+show(self.lo*scale//1)+", "+show(-((-self.hi*scale)//1))+"]"


def box(v):
    return v if isinstance(v,Box) else Box(v)


def exp(x):
    x=box(x)
    if x.hi<0:
        return 1/exp(-x)
    assert 0<=x.lo<=x.hi<=2
    val=Box(1)
    for k in range(40,0,-1):
        val=1+val*x/k
    return val+Box(0,Q(2**42,factorial(41)))


def log(x):
    x=box(x)
    z=(x-1)/(x+1)
    r=z.size()
    assert r<Q(2,3)
    u=z*z
    value=Box(0)
    for k in reversed(range(1,179,2)):
        value=1/box(k)+u*value
    err=Q(2)*Q(2,3)**179/(179*(1-Q(2,3)**2))
    return 2*z*value+Box(-err,err)


def constants(t):
    E=exp(t)
    a=1-t/(E-1)
    v=1/E
    p=(1-v)/t
    d=p/exp(a)-v
    c=(exp(a)-1)/a
    l=(E-exp(a))/(t-a)
    b=((E-1)/t-exp(a))/(t-a)
    return E,a,v,p,d,c,c/l,c/b,l*b-c*c


T=Box("1.532566201590516990","1.532566201590516992")
E,a,v,p,d,c,r,s,_=constants(T)


def resonance():
    assert constants(Box(T.lo))[-1].hi<0
    assert constants(Box(T.hi))[-1].lo>0
    h=2-constants(Box(2))[1]
    assert h.hi<Q("1.314") and exp("1.314").hi<1+Q("1.314")+Q("1.314")**2
    r.inside(".453",".454")
    print("t root [1.532566201590516990, 1.532566201590516992]")
    print("a,p,d,r,s",a,p,d,r,s)


def left(x,P,Qp):
    z=P*T+(Qp*E-P)*x
    value=z/exp(x)-(Qp-P)*x-P*T-d*(E-1)
    derivative=(Qp*E-P-z)/exp(x)-Qp+P
    return value,derivative


def right(x,P,Qp):
    ex=exp(x)
    U=(Qp*x-d*ex)/(ex-1)
    V=(Qp*(ex*(1-x)-1)+d*ex)/(ex-1)**2
    Z=(d-Qp*x)*ex/(ex-1)**2-2*ex*V/(ex-1)
    value=1-(Qp-P)*x-U+P*log(U)
    derivative=P-Qp+(P/U-1)*V
    return value,derivative,U,V,Z


# Decimal centres suggest brackets only. The proof is by inequalities at
# both ends, independent of how the centres were found.
CENTRES="""
0.3669489890936864322 0.5943080516043532819 0.5605369679753377640 0.4241604676225026135
0.4459125193989009771 0.5852230800409230794 0.5319810855647635034 0.5191055788119600723
0.4817701834634005009 0.5811586869915865165 0.5205087239794588682 0.5529659664319508000
0.4980472408762953941 0.5793266378256056033 0.5155646911670316749 0.5668722973192915816
0.5054347302442486507 0.5784978351881870940 0.5133716482989516207 0.5729131930778122618
0.5087873540652202581 0.5781222605915936086 0.5123865649423440125 0.5756015381040060754
0.5103088045316772503 0.5779519363078171721 0.5119415933828358745 0.5768108134078973583
0.5109992414741283559 0.5778746665063237159 0.5117400878787711630 0.5773573980563034414
0.5113125607713792114 0.5778396064558388130 0.5116487319267615455 0.5776049890179465587
"""


def first_ten():
    error=Q("0.00000000002")
    def bracket(x):
        return Box(x-error,x+error)
    P=d*exp(1)
    q=bracket(Q("0.6474929521809466364"))
    assert d.hi*exp(1).hi<1 and T.lo>1
    assert (q.lo*(1-log(q.lo))+d-1).hi<0
    assert (q.hi*(1-log(q.hi))+d-1).lo>0
    assert v.hi<q.lo and q.hi<1-d.hi
    print("n=1",P,q)
    for n,line in enumerate(CENTRES.strip().splitlines(),2):
        target,x,back,y=map(Q,line.split())
        grow=bracket(target)
        shrink=bracket(back)
        assert 0<P.lo<=P.hi<grow.lo<grow.hi<p.lo
        assert p.hi<shrink.lo<shrink.hi<q.lo<q.hi<Q(".65")
        assert 0<x<T.lo and 0<y<T.lo
        # Forward: global strict concavity at the lower bracket, at
        # the upper bracket use a strict uncovered-interval witness.
        assert ((2-T)*(E-1)-T).lo>0
        val,der=left(x,P.lo,grow.lo)
        assert val.hi+der.size()**2/(2*Q(".005"))<0
        assert (P.lo*((2-T)*(E-1)-T)/E).lo>Q(".005")
        assert left(x,P.hi,grow.hi)[0].lo>0
        test=(grow.hi*x-d*exp(x))/(exp(x)-1)
        assert 0<test.lo<test.hi<v.lo and ((test+d)*exp(x)).hi<1
        # Backward: globally v(x)<price, so the derivative can only
        # change from positive to negative. Use tangent at the centre.
        assert (Q(".65")-d*exp(1)).hi<p.lo
        peak,dy,U,V,_=right(y,shrink.hi,q.hi)
        h=Q("0.000001")
        assert V.lo>0
        assert right(y-h,shrink.hi,q.hi)[1].lo>0
        assert right(y+h,shrink.hi,q.hi)[1].hi<0
        assert peak.hi+h*dy.size()<0
        val,_,U,_,_=right(y,shrink.lo,q.lo)
        assert val.lo>0 and U.lo>v.hi and ((U+d)*exp(y)).hi<1
        P,q=grow,shrink
        print(f"n={n}",P,q)
    return p-P,q-p


def tails(vl,vr):
    vl.inside(0,".0003")
    vr.inside(0,".0001")
    # Left, q=p-r*z-z^2 and P=p-z.
    z=Q(".0003")
    assert ((p-z)*((2-T)*(E-1)-T)/E).lo>Q(".016")
    assert ((1+T-a)/exp(a)-1).size()<Q(".1")
    assert (a*(exp(T-a)-1)).lo>Q(".9")
    assert Q(".1")**2/(2*Q(".016"))<Q(".9")
    # Right, input p+z and output p+r*z.
    z=Q(".0001")
    h=1/(c*v)
    assert (-p*h**2/2+r*h+p*z*h**3/3).hi<Q("-1.4")
    assert (-p*h**2/2).lo>Q("-3.1")
    assert (T-a-z*h).lo>Q(".95") and 4*Q(".95")>Q("3.1")
    assert ((v+z/c+d)*exp(a)).hi<1
    mu=(exp(a)*(1-a)-1)/(exp(a)-1)**2
    assert mu.hi<0
    slope=r-1+((p+r*Box(0,z))/(v+Box(0,z)/c)-1)*mu
    assert slope.size()<Q("1.12")
    a.inside(".577",".579")
    x=Box(".576",".579")
    price=p+r*Box(0,z)
    _,_,U,V,Z=right(x,price,p+Box(0,z))
    assert U.lo>0 and U.hi<price.lo
    assert ((price/U-1)*Z).hi<Q("-.65")
    assert Q(".65")*(a.lo-Q(".576"))>Q("1.12")*z
    assert Q("1.12")**2/(2*Q(".65"))<Q("1.4")
    # Product estimates.
    assert (r+Q(".0003")).hi<Q(".455")
    A10=vl/r**10
    B10=vr/r**10
    L=vl/(r*Q(".545"))
    R=4*vr/(r*Q(".545"))
    A=Box(A10.lo,(A10*exp(L)).hi)
    B=Box((B10*(1-R)).lo,B10.hi)
    assert (A/B).lo**20>s.hi**31
    assert (A/B).hi**100<s.lo**157
    print("A10,B10",A10,B10)
    print("A,B",A,B)
    print("1.55 < log_s(A/B) < 1.57")


if __name__=="__main__":
    assert __debug__
    resonance()
    tails(*first_ten())
