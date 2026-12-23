"""Outward checks of two entire exceptional intervals at K=24 and K=48."""
from decimal import Decimal as D, localcontext
import full
from full import c, I, box, S, exp, log
from window_test import contact, left_path, right_path, left_derivatives, right_derivatives, width_params


CENTRES={
    24:("1.6162173710928337610928954084","1.6162174430070107794558458663",
        "1.6162179190881079931597604788"),
    48:("1.5724566688389256254478249816","1.5724566688415814037571792341",
        "1.5724566688598609331589610961"),
}
PAD=D("1e-25")


def hull(*intervals):
    return I(min(i.a for i in intervals),max(i.b for i in intervals))


def support(x,radius):
    return I(x.a-radius,x.b+radius)


def decimal_hint(t,n,branch):
    X,Xp,_=left_path(t,n)
    x=c.constants(t,D.exp)[1]
    if branch!="c":
        for _ in range(10):
            f,fx,*_=contact(t,x,X,Xp,branch,D.exp)
            x+=f/(-fx)
            if abs(f)<c.STOP:
                break
    return x,contact(t,x,X,Xp,branch,D.exp)[3]


def left_anchor(t,n):
    X,Xp,path=left_path(t,n)
    T=box(t)
    E,a,V,p,g,*_=c.constants(T,exp)
    e0,a0,v0,p0,d0,*_=c.constants(t,D.exp)
    _,front=c.first(t,T,d0,g,p,V,True)
    output=[]
    for x,Q in path:
        nxt=c.checked_step(t,T,d0,g,e0,E,V,x,Q,front,True)
        z=box(x-full.X_RADIUS,x+full.X_RADIUS)
        def slope(xx):
            return (nxt*E-front-front*T-(nxt*E-front)*xx)/exp(xx)-nxt+front
        assert 0<z.a<=z.b<S
        assert slope(I(z.a)).a>0 and slope(I(z.b)).b<0
        output.append((nxt/g,z))
        front=nxt
    return dict(t=T,X=front/g,pairs=output)


def right_anchor(t,d,m):
    Q,Qp,path=right_path(t,d,m)
    T=box(t)
    E,a,V,p,g,*_=c.constants(T,exp)
    e=t.exp()
    loss=box(d)
    assert g.b<loss.a<loss.b<c.constants(box(2),exp)[4].a
    _,front=c.first(t,T,d,loss,p,V,False)
    q1=front
    output=[]
    for x,P in path:
        nxt=c.checked_step(D(2),box(2),d,loss,e,E,V,x,P,front,False)
        z=full.peak_bracket(x,nxt,front,loss)
        output.append((nxt,z))
        front=nxt
    return dict(d=loss,Q=front,q1=q1,pairs=output)


def left_bounds(A,T,create,second=False):
    T0=A["t"]
    dt=T-T0
    r=abs(dt).b
    X,Xp=exp(1),box(0)
    Xpp=box(0)
    E=exp(T)
    if create:
        A["domain"]=T
        A["rates"]=[]
    else:
        assert A["domain"].a<=T.a<=T.b<=A["domain"].b
    for idx,(Y0,x0) in enumerate(A["pairs"]):
        if create:
            Y=support(Y0,30*r)
            x=support(x0,10*r)
        else:
            Yp,xp=A["rates"][idx]
            Y=Y0+Yp*dt
            x=x0+xp*dt
        Yp,xp=left_derivatives(T,E,X,Xp,Y,x,exp)
        if second:
            f=exp(x)
            B=Y*E-X
            Bp=(Yp+Y)*E-Xp
            Bpp=E*(Y+2*Yp)-Xpp
            Z=X*T+B*x
            Zp=Xp*T+X+Bp*x+B*xp
            Zpp=Xpp*T+2*Xp+Bpp*x+2*Bp*xp
            Hpp=(Zpp-2*Zp*xp+Z*xp**2)/f+Xpp*x-2*(Yp-Xp)*xp-Xpp*T-2*Xp-E
            Xpp=-Hpp/(x*(E/f-1))
        if create:
            assert abs(Yp).b<30*S and abs(xp).b<10*S
            A["rates"].append((Yp,xp))
        X,Xp=Y,Yp
    return (X,Xp,Xpp) if second else (X,Xp)


def right_bounds(A,d,create,second=False):
    h=d-A["d"]
    r=abs(h).b
    if create:
        A["domain"]=d
        A["rates"]=[]
        Q=support(A["q1"],10*r)
    else:
        assert A["domain"].a<=d.a<=d.b<=A["domain"].b
        Q=A["q1"]+A["rate1"]*h
    Qp=-1/(-log(Q))
    Qpp=1/(Q*(-log(Q))**3)
    if create:
        assert abs(Qp).b<10*S
        A["rate1"]=Qp
    for idx,(P0,x0) in enumerate(A["pairs"]):
        if create:
            P=support(P0,200*r)
            x=support(x0,200*r)
        else:
            Pp,xp=A["rates"][idx]
            P=P0+Pp*h
            x=x0+xp*h
        Pp,xp=right_derivatives(x,P,Q,d,Qp,exp,log)
        if second:
            f=exp(x)
            U=(Q*x-d*f)/(f-1)
            Up=(Qp*x+Q*xp-f-(d+U)*f*xp)/(f-1)
            Upp=(Qpp*x+2*Qp*xp-(d+U)*f*xp**2-2*(1+Up)*f*xp)/(f-1)
            Jpp=(P/U-1)*Upp-P*(Up/U)**2+2*Pp*Up/U-Qpp*x-2*(Qp-Pp)*xp
            Qpp=Jpp/(-x-log(U))
        if create:
            assert abs(Pp).b<200*S and abs(xp).b<200*S
            A["rates"].append((Pp,xp))
        Q,Qp=P,Pp
    return (Q,Qp,Qpp) if second else (Q,Qp)


def exact_point(t,n,branch,Y):
    x,d=decimal_hint(t,n,branch)
    A=left_anchor(t,n)
    T=A["t"]
    X=A["X"]
    if branch=="c":
        U=c.constants(T,exp)[1]
    else:
        U=box(x-full.X_RADIUS,x+full.X_RADIUS)
        assert contact(T,I(U.a),X,box(0),branch,exp)[0].a>0
        assert contact(T,I(U.b),X,box(0),branch,exp)[0].b<0
    assert Y.a<U.a<=U.b<Y.b
    _,_,_,loss,_,P,h,Q,_=contact(T,U,X,box(0),branch,exp)
    B=right_anchor(t,d,n)
    D0=hull(B["d"],loss)
    assert c.constants(T,exp)[4].b<D0.a and D0.b<c.constants(box(2),exp)[4].a
    right_bounds(B,D0,True)
    actual,_=right_bounds(B,loss,False)
    return actual-Q


def positions(T,X,Xp,Y,branch):
    if branch=="c":
        E=exp(T)
        U=1-T/(E-1)
        up=(T*E-E+1)/(E-1)**2
        _,_,_,loss,_,P,h,Q,_=contact(T,U,X,Xp,branch,exp)
        V=1/E
        f=exp(U)
        dp=((V*f-P-loss*Xp*(T-U))+(P-h)*up)/(X*(T-U)+f)
        Qp=((dp-V)*f+h*up+V-Q*up)/U
        return loss,dp,Q,Qp
    U=Y
    for _ in range(2):
        mid=I((U.a+U.b)//2)
        F=contact(T,mid,X,Xp,branch,exp)[0]
        Fx=contact(T,U,X,Xp,branch,exp)[1]
        tile=mid+F/(-Fx)
        U=I(max(U.a,tile.a),min(U.b,tile.b))
    _,_,_,loss,dp,_,_,Q,Qp=contact(T,U,X,Xp,branch,exp)
    return loss,dp,Q,Qp


def slope_range(A,B,T,Y,branch):
    X,Xp=left_bounds(A,T,False)
    loss,dp,Q,Qp=positions(T,X,Xp,Y,branch)
    _,Rp=right_bounds(B,loss,False)
    return Rp*dp-Qp,Rp


def intervals(X,n):
    z=[X.a+(X.b-X.a)*i//n for i in range(n+1)]
    return [I(a,b) for a,b in zip(z,z[1:])]


def whole_rectangle(A,T,Y,D0):
    X,Xp=left_bounds(A,T,False)
    E=exp(T)
    V=1/E
    a=1-T/(E-1)
    assert 0<Y.a<a.a<=a.b<Y.b<T.a
    for branch in ("r","s"):
        assert contact(T,I(Y.a),X,Xp,branch,exp)[0].a>0
        assert contact(T,I(Y.b),X,Xp,branch,exp)[0].b<0
        assert contact(T,Y,X,Xp,branch,exp)[1].b<0
    for tile in intervals(Y,20):
        _,_,_,d,_,P,h,Q,_=contact(T,tile,X,Xp,"r",exp)
        assert D0.a<=d.a<=d.b<=D0.b
        assert 0<P.a<=P.b<h.a<=h.b<Q.a<=Q.b<S
        assert P.a>V.b
        assert (P*(1+log((V+d)/P))).a>V.b
        assert (Q*(1+log((V+d)/Q))).a>(1-Q*T).b


def curvature(A,B,T,x):
    X,Xp,Xpp=left_bounds(A,T,False,True)
    V=1/exp(T)
    f=exp(x)
    C=X*(T-x)+f
    d=(1-V*f)/C
    P=X*d
    h=(V+d)*f
    Q=(h-V)/x
    assert P.b<h.a and h.b<Q.a
    _,Rp,Rpp=right_bounds(B,d,False,True)
    assert Rp.b<0
    dt=(V*f-P-d*Xp*(T-x))/C
    dx=(P-h)/C
    Qt=((dt-V)*f+V)/x
    Qx=(dx*f+h-Q)/x
    Fx=Rp*dx-Qx
    xp=(Qt-Rp*dt)/Fx
    dp=dt+dx*xp
    Pp=Xp*d+X*dp
    Qp=Qt+Qx*xp
    hp2=V*f+2*(dp-V)*f*xp+h*xp**2
    dpp=-((d*Xpp+2*Xp*dp)*(T-x)+2*Pp*(1-xp)+hp2)/C
    Qpp=(dpp*f+hp2-V-2*Qp*xp)/x
    Fpp=Rpp*dp**2+Rp*dpp-Qpp
    return dpp-dx*Fpp/Fx


def verify(k):
    n=k//2
    tr,t0,ts=map(D,CENTRES[k])
    T=box(tr-PAD,ts+PAD)
    C=box(t0-PAD,t0+PAD)
    r,s=(box(x-PAD,x+PAD) for x in (tr,ts))
    assert c.upper("1.4")<r.a<=r.b<C.a<=C.b<s.a<=s.b<c.lower("1.8")
    xr,_=decimal_hint(t0,n,"r")
    xs,_=decimal_hint(t0,n,"s")
    _,d=decimal_hint(t0,n,"c")
    A=left_anchor(t0,n)
    B=right_anchor(t0,d,n)
    left_bounds(A,T,True)
    span=T.b-T.a
    Y=I(c.lower(xs)-2*span,c.upper(xr)+2*span)
    D0=support(B["d"],span)
    assert c.constants(I(T.b),exp)[4].b<D0.a
    assert D0.b<c.constants(box(2),exp)[4].a
    assert ((1+T)/exp(T)+D0).b<S
    right_bounds(B,D0,True)
    for sub in intervals(T,8):
        whole_rectangle(A,sub,Y,D0)
    print("K",k,"n=m",n)
    for branch in ("r","s","c"):
        slope,_=slope_range(A,B,T,Y,branch)
        assert slope.a>0
        print("slope",branch,slope)
    for centre,branch in ((tr,"r"),(ts,"s"),(t0,"c")):
        lo=exact_point(centre-PAD,n,branch,Y)
        hi=exact_point(centre+PAD,n,branch,Y)
        assert lo.b<0<hi.a
        print(branch,"t",box(centre-PAD,centre+PAD).show(28),"values",lo.show(4),hi.show(4))
    X,Xp=left_bounds(A,C,False)
    loss=positions(C,X,Xp,Y,"c")[0]
    E,a,V,p,g,*_=c.constants(C,exp)
    e=loss-g
    dl,dm,Zr,Zs=width_params(C,exp)
    slope,Rp=slope_range(A,B,C,Y,"c")
    exact_rate=slope/(e*(exp(a)/a-Rp))
    approx=e*(Zs-Zr)/(n*(dl-dm))
    refined=e*(Zs-Zr)/exact_rate
    width=s-r
    ratio=width/approx
    print("e",e.show(12),"width",width.show(12),"leading",approx.show(12))
    print("ratio",ratio.show(12),"adjusted_ratio",(width/refined).show(12))
    (width/refined).inside(".998","1.002")
    if k==24:
        ratio.inside("1.09","1.10")
    else:
        ratio.inside("1.04","1.05")
    val=curvature(A,B,C,a)
    assert val.b<-S
    print("curvature at centre",val.show(9))
    cover=hull(*(curvature(A,B,sub,tile) for sub in intervals(T,2) for tile in intervals(Y,20)))
    assert cover.b<-S
    print("curvature on whole interval",cover.show(8))
    print("checked",k)
    return val


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=167
        full.configure()
        x,y=(verify(k) for k in (24,48))
        assert y.b<3*x.a
