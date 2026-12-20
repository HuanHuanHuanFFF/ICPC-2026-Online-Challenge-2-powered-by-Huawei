"""Fixed-span comparisons for the first four actual contact speeds.

All acceptance tests use rational boxes. Decimal supplies hints only.
"""
from decimal import Decimal as D, localcontext
from fractions import Fraction
from math import factorial
from pathlib import Path
import sys

BASE=Path(__file__).resolve().parent
sys.path.insert(0,str(BASE.parents[2]))
from comparison import box, exp, log, I, S, constants, next_hint


CENTRES={
    (2,0):"1.45233643303323301926285903736451128",
    (3,0):"1.11430567938577340489402007042540700",
    (4,0):"0.91507370040025127291052755146401541",
    (5,0):"0.78138300968272497694296452884184615",
    (6,0):"0.68519799203757091582145122583642762",
    (7,0):"0.61244715975275121727812741156967071",
    (2,1):"1.97462660172962958566047907449032467",
    (3,1):"1.57573261639178047324520793094649683",
    (4,1):"1.32975098956460864292349022181628165",
    (5,1):"1.15969329318942695141001019996639644",
    (3,2):"1.86526221027398648234201908372365389",
}
SPAN=D("1e-29")


def mid(x):
    return D(x.a+x.b)/(2*S)


def inputs(t,e):
    v=1/e(t)
    rho=(1-v)/t
    A=1-v/rho
    q=1/e(A)-1+A
    C=(1-A)*(t-A)*(1-1/e(A))/q
    return v,rho,A,q,C


def step(t,X,x,ex):
    E=ex(t)
    b=(E-1+X*(t-x)*(1-1/ex(x)))/(x*(E/ex(x)-1))
    v=X*t+(b*E-X)*x
    f=(b*E-X-v)/ex(x)-b+X
    curv=(v-2*(b*E-X))/ex(x)
    return b,f,curv


def prefix(T,i):
    # X=1/S_i. Enclose the minimizing x at every stage, then differentiate.
    assert T.b<=S or T.a>=S
    tau=T if T.b<=S else box(1)
    X=exp(tau)/tau
    derivative=X*(1-1/tau)
    E=exp(T)
    for _ in range(1,i):
        t,b=mid(T),mid(X)
        x=t/2
        for it in range(15):
            _,f,curv=step(t,b,x,D.exp)
            x-=f/curv
        for j in range(62,12,-2):
            radius=D(10)**(-j)
            y=box(x-radius,x+radius)
            if not 0<y.a<y.b<min(T.a,S):
                continue
            if step(T,X,I(y.a),exp)[1].a>0 and step(T,X,I(y.b),exp)[1].b<0:
                break
        else:
            raise AssertionError(("prefix bracket",i,t,x))
        Y,_,curv=step(T,X,y,exp)
        assert Y.a>X.b and curv.b<0
        derivative=((T-y)*(1-1/exp(y))*derivative+X*(1-1/exp(y))
                    +E*(1-Y*y/exp(y)))/(y*(E/exp(y)-1))
        X=Y
    return 1/X,-T*derivative/X


def gap_eq(t,d,z,ex):
    A=1-t/(ex(t)-1)
    x=t*z
    h=A/t+d*(1-z)
    R=(1-A)*(ex(x)-1-x)/(x*x)
    return (1+d)*z-A/t-t*d*z*z*(1-R/h)


def hint(t,sigma):
    A=1-t/(t.exp()-1)
    z,d=A/t,D(".12")
    for _ in range(90):
        z-=gap_eq(t,d,z,D.exp)/(1+d)
        x=t*z
        P=x*((t-x).exp()-1)/(t.exp()-1)
        H=(t-x)*(1-(-x).exp())/(t.exp()-1)
        delta=sigma-P+H
        d=delta/(t*P+x*delta)
    return d


def contact(T,d):
    t,u=mid(T),mid(d)
    z=(1-t/(t.exp()-1))/t
    for _ in range(90):
        z-=gap_eq(t,u,z,D.exp)/(1+u)
    for j in range(62,12,-2):
        radius=D(10)**(-j)
        Z=box(z-radius,z+radius)
        if gap_eq(T,d,I(Z.a),exp).b<0 and gap_eq(T,d,I(Z.b),exp).a>0:
            break
    else:
        raise AssertionError(("contact bracket",T,d))
    V,rho,A,q,C=inputs(T,exp)
    x=T*Z
    a=rho*(1-d*x)
    b=rho*(1+d*(T-x))
    theta=V*(exp(x)-1)/(a-V)
    J=(V+b*x)/exp(x)-V
    assert 0<d.a<=d.b<S//4 and 0<x.a<=x.b<A.a
    assert V.b<a.a<=a.b<rho.a and rho.b<b.a<=b.b<S
    assert 0<theta.a<=theta.b<S and J.a>0
    return a,b,x,J


def high(a,b):
    # The strict stationary point on the unbounded high-quality branch.
    def state(p,q,t,ex):
        V=1/ex(t)
        x=(1-V-p*t)/(q-p)
        phi=q*(1-x)-V
        return (p-V)*phi-V*(q-p)*(ex(x)-1),V,x,phi
    p,q=mid(a),mid(b)
    lo,hi=-p.ln(),D(2)
    for _ in range(235):
        t=(lo+hi)/2
        if state(p,q,t,D.exp)[0]>0:hi=t
        else:lo=t
    for j in range(57,11,-2):
        radius=D(10)**(-j)
        T=box(t-radius,t+radius)
        if not 0<T.a<=T.b<=2*S:
            continue
        if state(a,b,I(T.a),exp)[0].b<0 and state(a,b,I(T.b),exp)[0].a>0:
            break
    else:
        raise AssertionError(("right bracket",a,b,t))
    _,V,x,phi=state(a,b,T,exp)
    assert a.b<b.a and b.b<S and V.b<a.a and 0<x.a<=x.b<T.a
    assert 0<phi.a<=phi.b<(b-a).a
    J=(V+b*x)/exp(x)-V
    assert J.a>0
    theta=phi/(b-a)
    return J,theta*(T-x)/exp(x),(1-theta)*x/exp(x)


def last(b):
    return 1-b+b*log(b)


def terminal_y(J):
    y=D(".65")
    for _ in range(15):
        y+=(y*(1-y.ln())+mid(J)-1)/y.ln()
    return y


def one_extra(B,J):
    y=terminal_y(J)
    for j in range(56,12,-2):
        radius=D(10)**(-j)
        Y=box(y-radius,y+radius)
        if last(I(Y.a)).a>J.b and last(I(Y.b)).b<J.a:
            break
    else:
        raise AssertionError("terminal bracket")
    _,left,right=high(B,Y)
    slope=-log(Y)
    return B*left*slope/((slope+right)*J)


def fixed_cut(i,m,t,before):
    T=box(t)
    sigma,_=prefix(T,i)
    direction=1 if before else -1
    d=box(hint(t,mid(sigma))-direction*D("1e-36"))
    a,b,x,J=contact(T,d)
    gaps=[direction*(a*sigma-J)]
    added=[]
    if m:
        E,A,_,rho,_,_,_,beta=constants(t,D.exp)
        move=direction*D("1e-36")
        y=terminal_y(J)+move
        added.append(box(y))
        for _ in range(1,m):
            x,y=next_hint(t,mid(J),E,A,rho+beta*(y-rho),y,False)
            y+=move
            added.insert(0,box(y))
        for c in added:
            gaps.append(direction*(J-high(b,c)[0]))
            b=c
    gaps.append(direction*(J-last(b)))
    assert len(added)==m and all(x.a>0 for x in gaps),(i,m,t,before,gaps)
    print("cut",i,m,t,"before" if before else "after",
          "d",d.show(39),"extra",*[p.show(39) for p in added],
          "min signed margin",I(min(g.a for g in gaps)).show(5))


def at_contact(i,m,t):
    fixed_cut(i,m,t-SPAN,True)
    fixed_cut(i,m,t+SPAN,False)
    T=box(t-SPAN,t+SPAN)
    sigma,s=prefix(T,i)
    V,rho,A,q,C=inputs(T,exp)
    y=hint(t,mid(sigma))
    for j in range(26,12,-1):
        radius=D(10)**(-j)
        d=box(y-radius,y+radius)
        a1,_,_,J1=contact(T,I(d.a))
        a2,_,_,J2=contact(T,I(d.b))
        if (J1-a1*sigma).b<0<(J2-a2*sigma).a:
            break
    else:
        raise AssertionError(("d bracket",i,m))
    a,b,x,J=contact(T,d)
    w=b-a
    theta=V*(exp(x)-1)/(a-V)
    c=a-V
    G=c*b+V*w*exp(x)
    det=w*(V*c+a*w*theta)+c*G
    # U,W from J itself, H from the unexpanded Jacobian.
    U=a*theta*(T-x)/(exp(x)*J)
    W=b*(1-theta)*x/(exp(x)*J)
    I0=a*((T-x)*G+w*theta*(b-V))/(T*det)
    H=b*(x*G+w*c*(1-x-theta))/(T*det)
    if m==0:
        B=-b*log(b)/last(b)
    elif m==1:
        B=one_extra(b,J)
    else:
        B=C*(1-rho)/(A*(1-b))-1
    assert B.a>0 and s.a>0 and min(U.a,W.a,I0.a,H.a)>0
    speed=s*(I0*(B+W)+H*U)/(B*(1+U)+W)
    rate=rho*(1-speed)/w
    print("rate" if m<=1 else "lower estimate",i,m,rate.show(25))
    return rate


def large_span(i,u):
    # A necessary price-gap bound at the cutoff suffices for every larger t.
    t=box(u)
    _,_,A,q,C=inputs(t,exp)
    sigma,_=prefix(t,i)
    r=sigma/q-1
    L=2+t/2+t*t/120
    delta=r/(L-(1-A)*r)
    B1=q/(1/exp(1)-q)
    rate=L/(1+(1-A)*delta)*(B1/t+(i-1)*(exp(t/2)-1)/(2*t))
    print("uniform",i,u,rate.show(10))
    assert rate.a>437*S//100


def small_span(i,u):
    t=box(u)
    L=2+t/2+t*t/120
    denominator=1+t/6-t*t/12+t**3/72
    q=(box(5)/12)**3
    B=q/((2-t)*(1/exp(t)-t*q))
    rate=L/denominator*(B+(i-1)*(exp(t/2)-1)/(2*t))
    print("uniform",i,u+"..1",rate.show(10))
    assert rate.a>437*S//100


if __name__=="__main__":
    assert __debug__
    assert 2**122*S<factorial(121)
    r=Fraction(77,100)
    assert 2*S*r**1001<1001*(1-r*r)
    with localcontext() as ctx:
        ctx.prec=126
        for (i,m),t in CENTRES.items():
            rate=at_contact(i,m,D(t))
            if i==2 and m==0:rate.inside("2.77752557657553346942","2.77752557657553346943")
            elif i==3 and m==0:rate.inside("3.40693780971151511296","3.40693780971151511297")
            elif i==4 and m==0:rate.inside("4.02337438206259183300","4.02337438206259183307")
            elif i==2 and m==1:rate.inside("4.35133412171950868915","4.35133412171950868916")
            else:assert rate.a>437*S//100
        for i,m,t in ((2,2,"2"),(3,3,"2"),(4,2,"1.6"),(5,2,"1.3"),(6,1,"1"),(7,1,".8"),(8,0,".5")):
            fixed_cut(i,m,D(t),True)
        for i,t in ((4,"1.6"),(5,"1.3"),(6,"1")):
            large_span(i,t)
        for i,t in ((7,".8"),(8,".5"),(9,".2")):
            small_span(i,t)
