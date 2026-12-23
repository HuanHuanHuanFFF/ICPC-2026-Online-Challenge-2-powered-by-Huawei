"""Two fixed window examples. Decimal locator and independent interval checks."""
from decimal import Decimal as D, localcontext
from full import c, step_derivative


def left_derivatives(t,E,X,Xp,Y,x,ex):
    f=ex(x)
    Yp=((t-x)*(1-1/f)*Xp+X*(1-1/f)+E*(1-Y*x/f))/(x*(E/f-1))
    Hxx=(X*t+(Y*E-X)*(x-2))/f
    xp=((1-(1+t-x)/f)*Xp+(E*(1-x)/f-1)*Yp+(Y*E*(1-x)-X)/f)/(-Hxx)
    return Yp,xp


def right_derivatives(x,P,Q,d,Qp,ex,ln):
    Pp=step_derivative(x,P,Q,d,Qp,ex,ln)
    f=ex(x)
    U=(Q*x-d*f)/(f-1)
    Ux=(Q*(1-x)-U)/(f-1)
    Uxx=(-Q-(1+f)*Ux)/(f-1)
    Uv=(Qp*x-f)/(f-1)
    Uxv=(Qp*(1-x)-Uv)/(f-1)
    Jxx=(P/U-1)*Uxx-P*(Ux/U)**2
    xp=(Pp-Qp+(Pp/U-P*Uv/U**2)*Ux+(P/U-1)*Uxv)/(-Jxx)
    return Pp,xp


def contact(t,x,X,Xp,branch,ex):
    E,f=ex(t),ex(x)
    V=1/E
    A=X*(t-x)+f
    d=(1-V*f)/A
    P=X*d
    h=(V+d)*f
    Q=(h-V)/x
    sigma=E-1 if branch=="r" else P*E-1
    cond=sigma*(Q-h)-(Q-P)*(f-1)
    def change(dt,dx):
        dd=((V*f-P-d*Xp*(t-x))*dt+(P-h)*dx)/A
        dP=X*dd+Xp*d*dt
        dh=(dd-V*dt)*f+h*dx
        dQ=(dh+V*dt-Q*dx)/x
        ds=E*dt if branch=="r" else (dP+P*dt)*E
        dcond=ds*(Q-h)+sigma*(dQ-dh)-(dQ-dP)*(f-1)-(Q-P)*f*dx
        return dcond,dd,dQ
    St,dt,Qt=change(1,0)
    Sx,dx,Qx=change(0,1)
    xp=St/(-Sx)
    return cond,Sx,xp,d,dt+dx*xp,P,h,Q,Qt+Qx*xp


def width_params(t,ex):
    E,a,V,p,d,c0,r,beta=c.constants(t,ex)
    f=ex(a)
    b=t-a
    da=(t*E-E+1)/(E-1)**2
    du=(t*E-E+1)/t**2
    dl=(E-f*da)/(E-f)-(1-da)/b-f*da/(f-1)+da/a
    dm=f*da/(f-1)-da/a-(du-f*da)/((E-1)/t-f)+(1-da)/b
    C=f*(1/a+1/b)
    U=C/(1-r)
    W=C/(1-beta)
    L1=-f/b*(1+1/b)
    L2=-p/(2*b)
    T1=f/a*(1-1/a)
    T2=p/(2*a)
    def edge(i):
        y=(i*L1-T1)/(2*(T2-i*L2))
        return (L1*y+L2*y*y)/U+(T1*y+T2*y*y)/W
    return dl,dm,edge(r),edge(1/beta)


def left_path(t,n):
    E,a,V,p,g,_,r,_=c.constants(t,D.exp)
    X=D(1).exp()
    Xp=D(0)
    P=g*X
    path=[]
    for _ in range(1,n):
        x,Q=c.next_hint(t,g,E,a,p+r*(P-p),P,True)
        Y=Q/g
        Yp,_=left_derivatives(t,E,X,Xp,Y,x,D.exp)
        path.append((x,Q))
        X,Xp,P=Y,Yp,Q
    return X,Xp,path


def right_path(t,d,m):
    E,a,V,p,g,_,_,beta=c.constants(t,D.exp)
    Q=D(".65")
    for _ in range(12):
        Q+=(Q*(1-Q.ln())+d-1)/Q.ln()
    Qp=1/Q.ln()
    path=[]
    for _ in range(1,m):
        x,P=c.next_hint(t,d,E,a,p+beta*(Q-p),Q,False)
        Pp,_=right_derivatives(x,P,Q,d,Qp,D.exp,D.ln)
        path.append((x,P))
        Q,Qp=P,Pp
    return Q,Qp,path


def trial(t,n,m,branch):
    E,a,V,p,g,_,_,_=c.constants(t,D.exp)
    X,Xp,_=left_path(t,n)
    x=a
    if branch=="c":
        xp=(t*E-E+1)/(E-1)**2
        d=(p+a.exp()*g/(t-a))/(X+a.exp()/(t-a))
        ds=(V-p)/t
        dl=a.exp()/(t-a)
        dl1=dl*(xp-(1-xp)/(t-a))
        dg=(ds-p*xp)/a.exp()+V
        dp=(ds+dl1*g+dl*dg-d*(Xp+dl1))/(X+dl)
        Q=((V+d)*a.exp()-V)/a
        Qp=((dp-V)*a.exp()+(V+d)*a.exp()*xp+V-Q*xp)/a
    else:
        for _ in range(10):
            F,Fx,*_=contact(t,x,X,Xp,branch,D.exp)
            x+=F/(-Fx)
            if abs(F)<c.STOP:
                break
        _,_,_,d,dp,P,h,Q,Qp=contact(t,x,X,Xp,branch,D.exp)
    R,Rp,_=right_path(t,d,m)
    return R-Q,Rp*dp-Qp,x,d


def locate(k):
    n=m=k//2
    t=D("1.53256")+D(2)/k
    sol={}
    for branch in ("c","r","s"):
        if branch!="c":
            t=sol["c"][0]
        for _ in range(12):
            F,Ft,x,d=trial(t,n,m,branch)
            if abs(F)<D("1e-64"):
                break
            t-=F/Ft
        assert abs(F)<D("1e-64")
        sol[branch]=(t,x,d,Ft)
    return sol


def present(k,sol):
    t,x,d,_=sol["c"]
    dl,dm,Zr,Zs=width_params(t,D.exp)
    g=c.constants(t,D.exp)[4]
    e=d-g
    width=sol["s"][0]-sol["r"][0]
    approx=e*(Zs-Zr)/((dl-dm)*(k//2))
    print("K",k)
    for key,(t,x,d,Ft) in sol.items():
        print(key,"t",f"{t:.28f}","x",f"{x:.24f}","d",f"{d:.24f}","der",f"{Ft:.7E}")
    print("e, width, estimate, ratio",*(f"{v:.12E}" for v in (e,width,approx,width/approx)))


if __name__=="__main__":
    with localcontext() as ctx:
        ctx.prec=90
        c.STOP=D("1e-77")
        for k in (24,48):
            sol=locate(k)
            present(k,sol)
