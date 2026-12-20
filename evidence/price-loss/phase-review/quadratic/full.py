"""Full quadratic term for 22 agreed rows. Decimal supplies trial points only."""
import sys
import json
import hashlib
from decimal import Decimal as D, localcontext
from fractions import Fraction
from math import factorial, isqrt
from pathlib import Path


BASE=Path(__file__).resolve().parent
sys.path.insert(0,str(BASE.parent))
import comparison as c
from comparison import I, box


S=10**150
X_RADIUS=D("1e-99")
D_RADIUS=D("1e-76")


def exp(x):
    x=box(x)
    assert 0<=x.a<=x.b<=201*S//100
    a=b=S
    for k in range(180,0,-1):
        a=S+a*x.a//(S*k)
        b=S-(-b*x.b//(S*k))
    return I(a,b+1)


def log(x):
    x=box(x)
    assert 0<x.a<=x.b<=S
    # Six outward square roots reduce the atanh argument below .02.
    for _ in range(6):
        x=I(isqrt(x.a*S),min(S,isqrt(x.b*S)+1))
    y=(1-x)/(1+x)
    assert 0<=y.a<=y.b<=S//50
    z=y*y
    a=b=0
    for k in range(99,0,-2):
        a=S//k+a*z.a//S
        b=-(-S//k)-(-b*z.b//S)
    return -128*y*I(a,b)+I(-1,0)


def configure():
    assert __debug__
    assert 2*Fraction(201,100)**181*S<factorial(181)
    y=Fraction(1,50)
    assert 128*S*y**101<101*(1-y*y)
    c.S=S
    c.DELTA=D("1e-116")
    c.END=D("1e-48")
    c.STOP=D("1e-136")
    c.exp=exp
    c.log=log


def extended_limit():
    T=box(2,"2.01")
    E,a,V,p,_,_,_,_=c.constants(T,exp)
    da=(T*E-E+1)/(E-1)**2
    dp=(V-p)/T
    assert ((dp-p*da)/exp(a)+V).a>0
    return c.constants(box("2.01"),exp)[4]


def derivatives(T):
    e,a,V,p,g,_,_,_=c.constants(T,exp)
    f=exp(a)
    da=(T*e-e+1)/(e-1)**2
    dda=T*e/(e-1)**2-2*da*e/(e-1)
    dp=(V-p)/T
    ddp=(-V-2*dp)/T
    dg=(dp-p*da)/f+V
    ddg=(ddp-p*dda-2*dp*da+p*da**2)/f-V
    return dp/dg,(ddp*dg-dp*ddg)/dg**3


def jet(x):
    return x if isinstance(x,Jet) else Jet(x)


class Jet:
    """Taylor coefficients in a,b modulo a^3=b^2=0."""
    def __init__(self,x):
        self.s={(0,0):box(x)}

    def __getitem__(self,key):
        return self.s.get(key,I(0))

    def __setitem__(self,key,value):
        self.s[key]=box(value)

    def __neg__(self):
        val=Jet(0)
        val.s={k:-v for k,v in self.s.items()}
        return val

    def __add__(self,y):
        y=jet(y)
        val=Jet(0)
        val.s={k:self[k]+y[k] for k in set(self.s)|set(y.s)}
        return val

    __radd__=__add__

    def __sub__(self,y):
        return self+-jet(y)

    def __rsub__(self,y):
        return jet(y)+-self

    def __mul__(self,y):
        y=jet(y)
        val=Jet(0)
        for (i,j),x0 in self.s.items():
            for (k,l),y0 in y.s.items():
                if i+k<=2 and j+l<=1:
                    val[i+k,j+l]=val[i+k,j+l]+x0*y0
        return val

    __rmul__=__mul__

    def power(self,n):
        val=Jet(1)
        for _ in range(n):
            val=val*self
        return val

    def tail(self):
        val=Jet(0)
        val.s=dict(self.s)
        val[0,0]=0
        return val

    def reciprocal(self):
        a=1/self[0,0]
        x=-self.tail()*a
        return (1+x+x.power(2)+x.power(3))*a

    def __truediv__(self,y):
        return self*jet(y).reciprocal()

    def exp(self):
        x=self.tail()
        return (1+x+x.power(2)/2+x.power(3)/6)*exp(self[0,0])

    def log(self):
        x=self.tail()/self[0,0]
        return x-x.power(2)/2+x.power(3)/3+log(self[0,0])


def right_coefficients(T,neighbourhood):
    """Solve J=Jx=0 coefficient by coefficient with a triangular Jacobian."""
    E,a,V,p,g,_,_,_=c.constants(T,exp)
    dotp,_=derivatives(T)
    X=I(a.a-S//1000,a.b) if neighbourhood else a
    P0=p+box(0,"1e-6") if neighbourhood else p
    Q0=P0
    _,_,Jxx,JP,JxP,U,_=c.equations(X,P0,Q0,T,g,E,False,exp,log)
    assert Jxx.b<c.lower("-.2") and JP.b<c.lower("-.5")
    if neighbourhood:
        f=exp(a)
        mu=(f*(1-a)-1)/(f-1)**2
        assert mu.b<0
        assert (1-(P0/V-1)*mu).b<6*S
        assert U.b<P0.a and U.a>0
    x,q,d,P=Jet(X),Jet(Q0),Jet(g),Jet(P0)
    q[1,0]=1
    q[0,1]=dotp
    d[0,1]=1
    for key in [(1,0),(0,1),(2,0),(1,1),(2,1)]:
        f=x.exp()
        u=(q*x-d*f)/(f-1)
        up=(q*(1-x)-u)/(f-1)
        J=1-u+P*u.log()-(q-P)*x
        Jx=P-q+(P/u-1)*up
        P[key]=J[key]/(-JP)
        x[key]=(Jx[key]+JxP*P[key])/(-Jxx)
    return P[2,0],P[2,1]


def high_coefficients(T,A,B):
    E,a,V,p,g,c0,r,beta=c.constants(T,exp)
    f=exp(a)
    Jxx=-p*(E-1)/(f-1)
    JQ=a*(E-1)/(f-1)-a
    JxQ=(E-1)*(f*(1-a)-1)/(f-1)**2-1
    left=(1+r*JxQ)**2/(-2*JQ*Jxx)
    right,_=right_coefficients(T,False)
    return -left*A**2/(r-r**2),-right*B**2/(beta-beta**2)


def step_derivative(X,P,Q,d,previous,ex,ln):
    f=ex(X)
    U=(Q*X-d*f)/(f-1)
    JQ=(P/U-1)*X/(f-1)-X
    Jd=-(P/U-1)*f/(f-1)
    return (JQ*previous+Jd)/(-X-ln(U))


def peak_bracket(x,P,Q,d):
    X=box(x-X_RADIUS,x+X_RADIUS)
    def slope(xx):
        f=exp(xx)
        U=(Q*xx-d*f)/(f-1)
        Up=(Q*(1-xx)-U)/(f-1)
        assert 0<U.a<=U.b<P.a and Up.a>0
        return P-Q+(P/U-1)*Up
    slope(X)
    assert slope(I(X.a)).a>0 and slope(I(X.b)).b<0
    return X


def critical(t,T,left):
    e0,a0,v0,p0,d0,c0,r0,beta0=c.constants(t,D.exp)
    E,a,V,p,d,cc,r,beta=c.constants(T,exp)
    rho0,rho=(r0,r) if left else (beta0,beta)
    q,front=c.first(t,T,d0,d,p,V,left)
    deriv=None if left else -1/(-log(front))
    prices=[None,front]
    hints=[None,q]
    while abs(q-p0)>c.END:
        x,y=c.next_hint(t,d0,e0,a0,p0+rho0*(q-p0),q,left)
        nxt=c.checked_step(t,T,d0,d,e0,E,V,x,y,front,left)
        if not left:
            X=peak_bracket(x,nxt,front,d)
            deriv=step_derivative(X,nxt,front,d,deriv,exp,log)
        q,front=y,nxt
        prices.append(front)
        hints.append(q)
    n=len(prices)-1
    z=p-front if left else front-p
    z.inside(0,"1e-6")
    est=z/rho**n
    err=1000*z/(box(".3")*rho)
    assert err.b<c.lower("1e-42")
    result=I((est*(1-err)).a,(est*exp(err)).b)
    assert result.b<S
    print(("A" if left else "B")+f" n={n}",result.show(42))
    if left:
        return result,prices,hints
    dotp,_=derivatives(T)
    _,kappa=c.coefficients(T)
    Tn=(deriv-dotp-n*kappa*z)/rho**n
    assert abs(Tn).b<99*S
    L=10**8
    x2,x2d=right_coefficients(T,True)
    assert max(abs(x2).b,abs(x2d).b)<L*S
    bnd=L*rho**(n-1)*((201+abs(kappa)*(3*n+1))/(1-rho)+3*abs(kappa)*rho/(1-rho)**2)
    assert bnd.b<c.lower("1e-30")
    dotB=Tn+I(-bnd.b,bnd.b)
    print("dotB",dotB.show(26))
    return result,dotB


def right_run(t,T,dc,centres,proof):
    E,a,V,p,_,_,_,_=c.constants(T,exp)
    e=t.exp()
    d=box(dc)
    q,out=c.first(t,T,dc,d,p,V,False)
    dq=1/q.ln()
    path=[]
    for x,y in centres:
        x,y=c.next_hint(t,dc,e,x,y,q,False)
        if proof:
            out=c.checked_step(t,T,dc,d,e,E,V,x,y,out,False)
        dq=step_derivative(x,y,q,dc,dq,D.exp,D.ln)
        q=y
        path.append((x,y))
    return q,dq,path,out


def true_loss(t,T,row,n,price,hint):
    """Use d +/- radius, and the right frontier only at the centre."""
    k=row["K"]
    dc=D(row["d"])
    centres=[(D(row["contacts"][j][0]),D(row["prices"][j]))
             for j in reversed(range(n-1,k-1))]
    d0=c.constants(t,D.exp)[4]
    assert all(row["contacts"][j][2]==("l" if j<n-1 else "r") for j in range(k-1))
    q,dq,path,_=right_run(t,T,dc,centres,False)
    dc+=(q-dc*hint/d0)/(hint/d0-dq)
    _,_,_,Q=right_run(t,T,dc,path,True)
    bounds=box(dc-D_RADIUS,dc+D_RADIUS)
    E,a,V,p,g,cc,r,beta=c.constants(T,exp)
    assert bounds.a>g.b
    assert (price*I(bounds.a)/g).b<Q.a<=Q.b<(price*I(bounds.b)/g).a
    # For all possible roots, the shared price leaves strict room on both
    # sides at v=V. Check globally using a single exponential minimum.
    P=price*bounds/g
    val=P*(1+log((V+bounds)/P))
    assert val.a>max(V.b,(1-P*T).b)
    assert ((1+T)*V+bounds).b<S
    return bounds


def show_table(t,T,rows,upstream):
    c.tail(T)
    A,prices,hints=critical(t,T,True)
    B,dotB=critical(t,T,False)
    A2,B2=high_coefficients(T,A,B)
    E,a,V,p,g,cc,r,beta=c.constants(T,exp)
    dotp,ddotp=derivatives(T)
    H,kappa=c.coefficients(T)
    print("A2",A2.show(26),"B2",B2.show(26),"ddotp",ddotp.show(26))
    ceiling=extended_limit()
    print("K n D_K true_minus_first true_minus_full abs_ratio_to_step_error status")
    for k in c.KS:
        Xs=[]
        Ys=[]
        for n in range(1,k+1):
            Xs.append(A*r**n)
            Ys.append(B*beta**(k+1-n))
        ss=[x+y for x,y in zip(Xs,Ys)]
        index,M=c.minimum(ss)
        selected=[]
        step=[]
        full=[]
        for j,q in enumerate(ss):
            if q.a>2*M.b:
                continue
            assert q.b<2*M.a
            selected.append(j+1)
            n=j+1
            m=k+1-n
            z,w=r**n,beta**m
            one=q/H
            two=one+one*kappa*m*Ys[j]/H
            three=two+(A2*z**2+B2*w**2)/H+one*(Xs[j]/g+dotB*w)/H+ddotp*one**2/(2*H)
            step.append(two)
            full.append(three)
        i,old=c.minimum(step)
        j,new=c.minimum(full)
        assert selected[i-1]==index==selected[j-1]
        n=index
        truth=true_loss(t,T,rows[k],n,prices[n],hints[n])
        assert truth.b<ceiling.a
        assert upstream[k].a<truth.a<=truth.b<upstream[k].b
        initial=truth-g-M/H
        gap=truth-g-new
        before=truth-g-old
        assert initial.a>0
        assert abs(before).a>0
        rel=abs(gap)/abs(before)
        status="ok" if gap.a>0 and rel.b<S//100 else "outside"
        print(k,n,truth.show(79),initial.show(8),gap.show(8),rel.show(8),status)


def main():
    configure()
    source=BASE.parent.parent/"wave.json"
    content=source.read_bytes()
    print("wave.json sha256",hashlib.sha256(content).hexdigest())
    data=json.loads(content)
    upstream=(source.parent/"wave_check.json").read_bytes()
    print("wave_check.json sha256",hashlib.sha256(upstream).hexdigest())
    limits=json.loads(upstream)["results"]
    assert {item["t"] for item in data}=={"0.998","1.998"}
    assert set(sys.argv[1:])<={"0.998","1.998"}
    for item in data:
        span=item["t"]
        if len(sys.argv)>1 and span not in sys.argv[1:]:
            continue
        print("t",span)
        earlier={r["k"]:box(*r["d"]) for r in limits[span]}
        show_table(D(span),box(span),{r["K"]:r for r in item["entries"]},earlier)


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=167
        main()
