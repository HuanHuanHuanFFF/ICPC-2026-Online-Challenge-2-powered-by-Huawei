"""Actual contact ratio for the given continuous reading problem."""
from fractions import Fraction
from functools import lru_cache
from hashlib import sha256
from pathlib import Path
from math import factorial
from decimal import Decimal, localcontext
import json

S=10**35

def decimal(n):
    a,b=divmod(abs(n),S)
    return ("-" if n<0 else "")+f"{a}.{b:035d}"


def ceil(a,b):
    return -((-a)//b)

def wrap(x):
    if isinstance(x,Box):
        return x
    if type(x) is int:
        return Box(x*S,x*S)
    assert not isinstance(x,float)
    q=Fraction(x)
    return Box(q.numerator*S//q.denominator,ceil(q.numerator*S,q.denominator))


class Box:
    __slots__=("l","h")
    def __init__(self,l,h):
        assert type(l) is int and type(h) is int and l<=h
        self.l,self.h=l,h
    def __repr__(self):
        return str(self.text())
    def __neg__(self):
        return Box(-self.h,-self.l)
    def __add__(self,b):
        b=wrap(b)
        return Box(self.l+b.l,self.h+b.h)
    __radd__=__add__
    def __sub__(self,b):
        return self+(-wrap(b))
    def __rsub__(self,b):
        return wrap(b)+(-self)
    def __mul__(self,b):
        b=wrap(b)
        vals=(self.l*b.l,self.h*b.h,self.l*b.h,self.h*b.l)
        return Box(min(vals)//S,ceil(max(vals),S))
    __rmul__=__mul__
    def __truediv__(self,b):
        b=wrap(b)
        assert b.l>0,b
        return Box(self.l*S//(b.h if self.l>=0 else b.l),
                   ceil(self.h*S,b.l if self.h>=0 else b.h))
    def __rtruediv__(self,b):
        return wrap(b)/self
    def __lt__(self,b):
        return self.h<wrap(b).l
    def __gt__(self,b):
        return self.l>wrap(b).h
    def low(self):
        return Box(self.l,self.l)
    def high(self):
        return Box(self.h,self.h)
    def meet(self,b):
        x,y=max(self.l,b.l),min(self.h,b.h)
        return Box(x,y) if x<=y else None
    def text(self):
        return [decimal(u) for u in (self.l,self.h)]


assert 2*3**53*S<factorial(53)
@lru_cache(maxsize=20000)
def exp_at(n):
    assert abs(n)<=3*S
    if n<0:
        return 1/exp_at(-n)
    l=h=S
    for i in range(52,0,-1):
        l=S+n*l//(S*i)
        h=S+ceil(n*h,S*i)
    return Box(l,h+1)


def exp(x):
    x=wrap(x)
    return Box(exp_at(x.l).l,exp_at(x.h).h)


assert 4*S<2**125
@lru_cache(maxsize=20000)
def log_at(n):
    assert 3*n>=S and n<=S,n
    z=(S-n)*S//(S+n)
    Z=ceil((S-n)*S,S+n)
    l=h=0
    for j in range(123,0,-2):
        l=S//j+l*z*z//(S*S)
        h=ceil(S,j)+ceil(h*Z*Z,S*S)
    return Box(-ceil(2*Z*h,S)-1,-(2*z*l//S))


def log(x):
    x=wrap(x)
    return Box(log_at(x.l).l,log_at(x.h).h)


def R(b):
    return 1-b+b*log(b)


def PH(t,x):
    den=exp(t)-1
    return x*(exp(t-x)-1)/den,(t-x)*(1-exp(-x))/den


def peak(t,s):
    # Decimal guesses are accepted only after both signs are certified.
    with localcontext() as ctx:
        ctx.prec=52
        a=Decimal(t.l)/S
        b=Decimal(s.l+s.h)/(2*S)
        E=a.exp()
        x=a/2
        for _ in range(9):
            z=x*((a-x).exp()-1)/(b*(E-1)+(a-x)*(1-(-x).exp()))
            f=E*(1-x)-z*(1+a-x)-(1-z)*x.exp()
            x+=f/(E-z+(1-z)*x.exp())
        guess=int(x*S)
    def test(x):
        p,h=PH(t,x)
        z=p/(s+h)
        return exp(t)*(1-x)-z*(1+t-x)-(1-z)*exp(x)
    for k in range(31,5,-2):
        e=S//10**k
        u=Box(guess-e,guess+e)
        if 0<u<t and test(u.low())>0>test(u.high()):
            return u
    raise AssertionError((t,s))


@lru_cache(maxsize=None)
def point(n):
    t=Box(n,n)
    E=exp(t);V=exp(-t)
    A=1-t/(E-1)
    q=exp(-A)-1+A
    C=(1-A)*(t-A)*(1-exp(-A))/q
    rho=(1-V)/t
    tau=t if n<=S else wrap(1)
    s=tau*exp(-tau)
    rows=[]
    for i in range(2,6):
        x=peak(t,s)
        p,h=PH(t,x)
        ratio=p/(s+h)
        s=ratio*s
        rows.append((s,ratio,x/t))
    return E,V,A,q,C,rho,rows


def region(a,b):
    # Endpoints enclose S_j, S_(j+1)/S_j and X/t by low-side monotonicity.
    E,V,A,q,C,rho,left=point(a)
    e,v,aa,qq,cc,rr,right=point(b)
    t=Box(a,b)
    E=Box(E.l,e.h);V=Box(v.l,V.h)
    leftA=A
    A=Box(A.l,aa.h); q=Box(q.l,qq.h)
    C=Box(cc.l,C.h);rho=Box(rr.l,rho.h)
    s=Box(max(0,S-b),max(0,S-a))
    alpha=Box((aa/t.high()).l,(leftA/t.low()).h)
    for i in range(2,6):
        sig=Box(left[i-2][0].l,right[i-2][0].h)
        z=Box(left[i-2][1].l,right[i-2][1].h)
        u=Box(right[i-2][2].l,left[i-2][2].h)
        x=t*u
        p,h=PH(t,x)
        n=(1-exp(-x))*E/((E-1)*(E-1))*(x+z*(t-1+V-x))
        s=s*z*h/p+t*n/p
        yield (i,t,rho,A,alpha,q,C,sig,s,V)


def terminal_pairs():
    # Certify a single extra-price continuation at five fixed starting prices.
    triples=((490,606,91,"1.4403884741"),(520,623,83,"1.3145507974"),
             (560,647,72,"1.1598111494"),(600,672,61,"1.0183407511"),
             (640,699,51,".8867438923"))
    for a1,b1,d1,guess in triples:
        a,b,cap=map(lambda v:wrap(v)/1000,(a1,b1,d1))
        w=b-a
        def test(L):
            v=exp(-L)
            x=(1-v-a*L)/w
            phi=b*(1-x)-v
            assert 0<x<L and v<a and 0<phi<w
            return (a-v)*phi-v*w*(exp(x)-1),(v+b*x)*exp(-x)-v
        t=wrap(guess)
        L=Box(t.l-S//10**10,t.h+S//10**10)
        assert test(L.low())[0]<0<test(L.high())[0]
        assert test(L)[1]<cap and R(b)<cap
        yield a,b,cap,L

def necessary(row,tails):
    # Assume the normalized speed is at most 2.8. The contact must have d>d0.
    i,t,rho,A,alpha,q,C,sig,s,v=row
    E=C+t-A
    d=((1-s/C)/(t*wrap("2.8"))).low()
    if not d>0:
        return "split",None
    if d>t/6:
        return "width",None
    j=rho*q*(1+E*d/(1+d))
    lower=rho*(1- A*d/(1+d))
    b0=rho*(1+(t-A)*d)
    if sig*lower<j:
        return "prefix",None
    if b0>1 or (b0>wrap("1/3") and R(b0.low())<j):
        return "last",None
    if i>=4:
        return "split",None
    if not any(b0>a and j>cap for a,b,cap,L in tails):
        return "split",None
    if i==2:
        return "suffix",None
    return "terminal",d


def narrow(row,dlo,iters,sign_only=False):
    i,t,rho,A,alpha,q,C,sig,s,v=row
    # The auxiliary three-price sign tests cannot yet assume the suffix equation.
    upper=S//4 if sign_only else (t/6).h
    d=Box(dlo.l,upper)
    z=Box((alpha/(1+d)).l,alpha.h)
    for _ in range(iters):
        x=t*z
        def b2(y):return (exp(y)-1-y)/(y*y)
        R2=(1-A)*Box(b2(x.low()).l,b2(x.high()).h)
        h=alpha+d*(1-z)
        e=z*z*(1-R2/h)
        zl=(alpha+t*d.high()*e)/(1+d.high())
        zh=(alpha+t*d.low()*e)/(1+d.low())
        z=z.meet(Box(zl.l,zh.h))
        if z is None:return None
        x=t*z
        p0,h0=PH(t.low(),Box(min(x.l,A.l),min(x.l,A.l)))
        # Both P and Q increase on x<=A. Q(A) equals q.
        if x.h<A.l:
            p1,h1=PH(t.high(),x.high())
            qmax=(p1-h1).h
        else:
            p1,_=PH(t.high(),A)
            qmax=q.h
        p=Box(p0.l,p1.h)
        diff=sig-Box((p0-h0).l,qmax)
        if diff.h<=0:return None
        dlo=Box(max(0,diff.l),max(0,diff.l))
        dhi=diff.high()
        d=d.meet(Box((dlo/(t*p+x*dlo)).l,(dhi/(t*p+x*dhi)).h))
        if d is None:return None
    x=t*z
    a=rho*(1-d*x)
    b=rho*(1+d*(t-x))
    if not wrap("1/3")<b<1 or not a>v:return False
    if sign_only:
        return R(b)-sig*a
    if (sig*a).meet(R(b)) is None:return None
    c=a-v
    w=t*rho*d
    theta=v*(exp(x)-1)/c
    if not 0<theta<1:return False
    U=a*theta*(t-x)/((b-v)*(1-theta))
    W=b*x/(b-v)
    G=c*b+v*w*exp(x)
    D=w*(v*c+a*w*theta)+c*G
    I=a*((t-x)*G+w*theta*(b-v))/(t*D)
    H=b*(c*(w+a*x)+v*w*(1-(1-x)*exp(x)))/(t*D)
    if not R(b)>0:return False
    B=-b*log(b)/R(b)
    speed=s*(I*(B+W)+H*U)/(B*(1+U)+W)
    ratio=(1-speed)/(t*d)
    return ratio,d,z,a,b,speed


def cover(first,count):
    assert first*6==count
    boxes={i:[] for i in range(2,6)}
    tails=list(terminal_pairs())
    hist={}
    signature=sha256()
    total=0
    largest=0
    at3=[]
    def visit(a,b,indices,depth):
        nonlocal total,largest
        missing=[]
        for row in region(a,b):
            i=row[0]
            if i not in indices:continue
            verdict,dlo=necessary(row,tails)
            if verdict=="terminal":
                if b-a>S//500:
                    verdict="split"
                else:
                    trial=narrow(row,dlo,6)
                    if trial is None:
                        verdict="inconsistent"
                    elif trial and trial[0]>wrap("2.8"):
                        verdict="direct"
                        at3.append((a,b,trial[0].l))
                    else:
                        verdict="split"
            if verdict=="split":
                missing.append(i)
            else:
                boxes[i].append((a,b))
                signature.update(f"{i},{a},{b},{verdict}\n".encode())
                key=f"{i}.{verdict}"
                hist[key]=hist.get(key,0)+1
                total+=1;largest=max(largest,depth)
        if missing:
            assert depth<16,(a,b,missing)
            mid=(a+b)//2
            visit(a,mid,missing,depth+1)
            visit(mid,b,missing,depth+1)
    for n in range(first,count):
        visit(2*n*S//count,2*(n+1)*S//count,[2,3,4,5],0)
    for ranges in boxes.values():
        last=S//3
        for u,v in sorted(ranges):
            assert u==last<v
            last=v
        assert last==2*S
    return dict(cells=total,depth=largest,hist=hist,signature=signature.hexdigest(),
                direct_cells_hull=[decimal(min(x for x,_,_ in at3)),decimal(max(x for _,x,_ in at3))],
                direct_lower=decimal(min(x for _,_,x in at3)))



if __name__=="__main__":
    assert __debug__
    # Recheck both signs at independent rational endpoints around the known root.
    lo=wrap("1.45233643303323301926285903").l
    hi=wrap("1.45233643303323301926285904").h
    row=next(region(lo,hi))
    _,t,rho,A,alpha,q,C,sigma,s,v=row
    u=wrap(1)/4
    assert q<sigma<q*(1+(C+t)*u/(1+(1-A)*u))
    left=narrow(next(region(lo,lo)),wrap(0),40,True)
    right=narrow(next(region(hi,hi)),wrap(0),40,True)
    assert isinstance(left,Box) and isinstance(right,Box) and left<wrap("-1e-27")<0<wrap("3e-28")<right
    ratio,d,z,a,b,speed=narrow(row,wrap(0),40)
    assert wrap("2.77752557657553346942")<ratio<wrap("2.77752557657553346943")
    assert wrap("0.15327706364058265471")<d<wrap("0.15327706364058265473")
    assert wrap("0.38169540949315683880")<speed<wrap("0.38169540949315683881")
    three=dict(t=Box(lo,hi).text(),d=d.text(),z=z.text(),a=a.text(),b=b.text(),
               speed=speed.text(),ratio=ratio.text(),left=left.text(),right=right.text())
    tails=[[a.text()[0],b.text()[0],cap.text()[0],L.text()] for a,b,cap,L in terminal_pairs()]
    data=dict(three=three,tails=tails,proof=cover(16,96),different_grid=cover(21,126))
    body=json.dumps(data,indent=2,sort_keys=True)+"\n"
    Path(__file__).with_name("sharp.json").write_bytes(body.encode())
    print(body,end="")
