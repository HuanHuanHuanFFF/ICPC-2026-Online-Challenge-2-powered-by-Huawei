"""Exact constants and two failed scalar comparisons for a fixed contact."""
from fractions import Fraction as Q
from math import factorial
from pathlib import Path
import json


def constants():
    e0,e1=Q(27,10),Q(68,25)
    s=sum(Q(1,factorial(k)) for k in range(6))
    assert e0<s<s+Q(7,6*factorial(6))<e1
    assert Q(1,8*90)/(e1/2)>Q(1,1000)
    assert Q(9,2197)>Q(1,250)
    coeffs=[sum(a*b for i,a in enumerate((1,Q(1,2),Q(1,12)))
               for j,b in enumerate((Q(1,48),-Q(1,250))) if i+j==k) for k in range(4)]
    assert coeffs[2]<0 and coeffs[3]<0
    assert coeffs[1]+4*coeffs[2]+12*coeffs[3]>0
    maximum=sum(a*2**k for k,a in enumerate(coeffs))
    assert maximum==Q(539,18000)<Q(3,100)
    assert e1*Q(18,17)<Q(26,9)
    p,r=Q(80,81),Q(9,26)
    floor=Q(7,24)*p*r/(1+p*r)/(1-r)
    assert p/4>floor==Q(910,8007)>Q(17,150)==Q(1,12)+Q(3,100)
    assert Q(3,8)**2*Q(5,8)>Q(1,12)
    assert Q(1,3)+Q(8,1000)>Q(17,50)
    u=Q(449,100)
    assert e1**3<u*u and Q(4,9)-u/(u-1)**2<Q(17,50)**2*Q(33,50)
    jump=(e0-1)*(e0-2)**2*Q(9,16)**2
    assert jump>Q(1,4)
    return dict(cubic=list(map(str,coeffs)),maximum=str(maximum),
                low_difference=str(floor-Q(17,150)),joint_jump_margin=str(jump-Q(1,4)))


class I:
    """Rational intervals. All divisions below have positive denominators."""
    def __init__(self,a,b=None):
        self.lo=Q(a)
        self.hi=Q(b) if b is not None else self.lo
        assert self.lo<=self.hi
    def __neg__(self):
        return I(-self.hi,-self.lo)
    def __add__(self,other):
        o=box(other)
        return I(self.lo+o.lo,self.hi+o.hi)
    __radd__=__add__
    def __sub__(self,other):
        return self+(-other)
    def __rsub__(self,other):
        return other+(-self)
    def __mul__(self,other):
        o=box(other)
        products=[x*y for x in (self.lo,self.hi) for y in (o.lo,o.hi)]
        return I(min(products),max(products))
    __rmul__=__mul__
    def __truediv__(self,other):
        o=box(other)
        assert o.lo>0
        return self*I(1/o.hi,1/o.lo)
    def __rtruediv__(self,other):
        return box(other)/self
    def endpoints(self):
        return [self.lo.numerator*10**9//self.lo.denominator,
                -((-self.hi.numerator)*10**9//self.hi.denominator)]


def box(a):
    return a if isinstance(a,I) else I(a)


def exp(x):
    a=box(x)
    assert 0<=a.lo<=a.hi<=1
    def partial(b):
        return sum(b**i/factorial(i) for i in range(23))
    # For 0<=x<=1, the tail starting at 23 is less than 2/23!.
    return I(partial(a.lo),partial(a.hi)+Q(2,factorial(23)))


def example():
    v=1/exp(1)
    rho=1-v
    A=1-v/rho
    C=(1-A)*(1-A)/(A-1+A/(exp(A)-1))
    w=rho/10
    def evaluate(x):
        a=rho-w*x
        b=a+w
        c=a-v
        phi=b*(1-x)-v
        assert c.lo>0 and phi.lo>0 and b.hi<1
        return c*phi-v*w*(exp(x)-1),a,b,c
    x=I("0.38414","0.38416")
    left=evaluate(I(x.lo))[0]
    right=evaluate(I(x.hi))[0]
    assert left.lo>0>right.hi
    _,a,b,c=evaluate(x)
    theta=v*(exp(x)-1)/c
    assert 0<theta.lo<=theta.hi<1
    G=c*b+v*w*exp(x)
    D=w*(v*c+a*w*theta)+c*G
    i=a*((1-x)*G+w*theta*(b-v))/D
    h=b*(c*(w+a*x)+v*w*(1-(1-x)*exp(x)))/D
    u=a*theta*(1-x)/((b-v)*(1-theta))
    W=b*x/(b-v)
    B=C*(1-rho)/(A*(1-b))-1
    f=1+u-W-C/A
    g=i+h-1/A
    z=B*(1+u-C*i)+W-C*(i*W+h*u)
    assert f.hi<0<g.lo and z.lo>0
    return {k:v.endpoints() for k,v in dict(x=x,psi_left=left,psi_right=right,
          a=a,b=b,theta=theta,one_plus_U_minus_W_minus_C_over_A=f,
          I_plus_H_minus_inverse_A=g,combined=z).items()}


if __name__=="__main__":
    assert __debug__
    output=dict(exact=constants(),scaled_by_1e9=example())
    data=json.dumps(output,indent=2)+"\n"
    Path(__file__).with_name("checks.json").write_bytes(data.encode())
    print(data,end="")
