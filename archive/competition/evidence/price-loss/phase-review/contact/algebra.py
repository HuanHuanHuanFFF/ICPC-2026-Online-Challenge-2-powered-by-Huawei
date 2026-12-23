"""Exact algebra checks. SymPy is optional for the C++ enclosure."""
import sympy as sp


def zero(x):
    assert sp.cancel(x)==0, x


def physical():
    a,b,v,x,t,E,r=sp.symbols("a b v x t E r")
    w=b-a
    c=a-v
    J=(v+b*x)/E-v
    A=b*x+a*(t-x)+v-1
    B=c*(b*(1-x)-v)-v*w*(E-1)
    # Treat v=exp(-t), E=exp(x) before imposing stationarity.
    def dt(f):
        return sp.diff(f,t)-v*sp.diff(f,v)
    def dx(f):
        return sp.diff(f,x)+E*sp.diff(f,E)
    def on_shell(f):
        return f.subs({E:1+c*r/v,x:(b-v-w*r)/b},simultaneous=True)
    G=c*b+v*w*E
    D=w*(v*c+a*w*r)+c*G
    zero(on_shell(B))
    zero(on_shell(E*J-(b-v)*(1-r)))
    zero(on_shell(dx(A)*dt(B)-dt(A)*dx(B)-D))
    zero(on_shell(dx(A)*sp.diff(B,a)-sp.diff(A,a)*dx(B)
                  -(t-x)*G-w*r*(b-v)))
    zero(on_shell(dx(A)*sp.diff(B,b)-sp.diff(A,b)*dx(B)
                  -c*(w+a*x)-v*w*(1-(1-x)*E)))
    zero(on_shell(E*(sp.diff(J,a)-dx(J)*sp.diff(A,a)/w)+r*(t-x)))
    zero(on_shell(E*(sp.diff(J,b)-dx(J)*sp.diff(A,b)/w)-(1-r)*x))
    print("physical derivatives exact")


def scaling():
    t,a,d,k,z,p=sp.symbols("t alpha d k z rho")
    V=1-t*a
    P,Q=1-t*d*z,1+t*d*(1-z)
    c,h=a-d*z,a+d*(1-z)
    A,B,v,x=P*p,Q*p,p*V,t*z
    w=B-A
    r=1-t*k
    Y=v+(A-v)*r
    G=(A-v)*B+w*Y
    D=w*(v*(A-v)+A*w*r)+(A-v)*G
    g=c*Q+d*(V+t*c*r)
    det=d*(V*c+P*d*r)+c*g
    i=(1-z)*g+d*r*h
    j=c*(d+P*z)+d*(z*V-(1-t*z)*c*r)
    zero(G-p**2*t*g)
    zero(D-p**3*t**2*det)
    zero((t-x)*G+w*r*(B-v)-p**2*t**2*i)
    zero((A-v)*(w+A*x)+w*(v-(1-x)*Y)-p**2*t**2*j)
    zero(g-P*h-t*d*c*r)
    zero(det-P*h*h+t*d*k*(P*d+t*c*c))
    zero(j-z*P*h-d*t*c*k*(1-t*z))
    zero(g-c*Q-d*(P-t*t*c*k))
    zero(j-z*g-d*c*(1-t*z-r))
    print("scaled Jacobian and both independent forms exact")


def expression(t,a,d,C,k,r,h,P,Q,u,i,j,D):
    y1=(t*h*k+u)*D-C*P*i*h*k
    y2=(u+t*d*r*k)*D-d*r*k*C*P*i
    return C*(1-a)*y1-t*a*(1-h)*y2-a*(1-h)*u*C*Q*j


def speed():
    t,a,d,C,k,r,h,P,Q,u,i,j,D=sp.symbols("t alpha d C k theta h P Q u i j Delta")
    b=t*a*(1-h)
    B=C*(1-a)/b-1
    U,W=u/(t*h*k),(h-d*r)/h
    I,H=P*i/(t*D),Q*j/(t*D)
    F=expression(t,a,d,C,k,r,h,P,Q,u,i,j,D)
    den=t*h*k*b*D
    zero(F-den*(B*(1+U-C*I)+W-C*(I*W+H*U)))
    G=(C*(1-a)-b)*(t*h*k+u)+b*t*(h-d*r)*k
    zero(G*D-den*(B*(1+U)+W))
    zero(F-(C*(1-a)-b)*((t*h*k+u)*D-C*P*i*h*k)
         -b*(h-d*r)*k*(t*D-C*P*i)+a*(1-h)*C*Q*j*u)
    cross=(C*(1-a)*h-b*d*r)*((t*h*k+u)*D-C*P*i*h*k)
    cross-=a*(1-h)*u*(t*(h-d*r)*D+h*C*Q*j)
    zero(cross-h*F)
    print("positive multiplier and numerator exact")


def axes():
    t,d,a,z,Z,C=sp.symbols("t d alpha z Z C")
    h=a+d*(1-z)
    c=h-d
    k=z-z*z*Z/h
    P=1-t*d*z
    Q=P+t*d
    r=1-t*k
    g=P*h+t*d*c*r
    D=P*h*h-t*d*k*(P*d+t*c*c)
    i=(1-z)*g+d*r*h
    j=z*P*h+d*t*c*k*(1-t*z)
    u=P*r*(1-z)
    F=expression(t,a,d,C,k,r,h,P,Q,u,i,j,D)
    # On the d axis, the first t coefficients follow from B2.
    z0=1/(2*(1+d))
    z1=(-sp.Rational(1,12)+d*z0**2*(1-sp.Rational(1,2)/(z0+d)))/(1+d)
    T0={t:0,a:sp.Rational(1,2),z:z0,C:2,Z:sp.Rational(1,2)}
    rates={t:1,a:-sp.Rational(1,12),z:z1,C:-sp.Rational(1,2),
           Z:z0/6-sp.Rational(1,4)}
    zero(F.subs(T0,simultaneous=True))
    zero(F.subs({d:0,z:a,C:(1-a)*(1/(a*(1-Z))-t)},simultaneous=True))
    Ft=sp.factor(sum(sp.diff(F,y).subs(T0,simultaneous=True)*r0 for y,r0 in rates.items()))
    D0=(z0+d)**2*(1-z0)
    zero(sp.diff(Ft,d).subs(d,0)-sp.Rational(1,64))
    zero(Ft.subs(d,1)-sp.Rational(597,2048))
    zero(sp.diff(8*Ft-d*D0,d).subs(d,0))
    print("both axes exact")
    print("F_t(0,d) =",Ft)
    print("F_td(0,0) = 1/64, G_td(0,0) = 0, F_t(0,1) = 597/2048")


if __name__=="__main__":
    assert __debug__
    print("sympy",sp.__version__)
    physical()
    scaling()
    speed()
    axes()
