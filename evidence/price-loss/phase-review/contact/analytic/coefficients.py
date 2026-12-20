"""Ordinary coefficients to tensor-product Bernstein coefficients, over Q."""
from fractions import Fraction
from itertools import product
from math import comb, factorial, lcm, prod


def poly(x):
    return x if isinstance(x,Poly) else Poly({(0,0,0,0):x})


class Poly:
    """Integer numerators with one common positive denominator."""
    def __init__(self,p,q=1):
        assert type(q) is int and q>0
        assert all(type(v) is int for v in p.values())
        self.p={k:v for k,v in p.items() if v}
        self.q=q

    def __add__(self,y):
        y=poly(y)
        m=lcm(self.q,y.q)
        a,b=m//self.q,m//y.q
        result={k:a*v for k,v in self.p.items()}
        for k,v in y.p.items():
            result[k]=result.get(k,0)+b*v
        return Poly(result,m)

    __radd__=__add__

    def __neg__(self):
        return Poly({k:-v for k,v in self.p.items()},self.q)

    def __sub__(self,y):
        return self+(-poly(y))

    def __rsub__(self,y):
        return (-self)+y

    def __mul__(self,y):
        y=poly(y)
        result={}
        for (i,j,k,l),v in self.p.items():
            for (a,b,c,d),w in y.p.items():
                idx=(i+a,j+b,k+c,l+d)
                result[idx]=result.get(idx,0)+v*w
        return Poly(result,self.q*y.q)

    __rmul__=__mul__

    def __truediv__(self,n):
        assert type(n) is int and n>0
        return Poly(self.p,self.q*n)

    def __pow__(self,n):
        assert type(n) is int and n>=0
        x=poly(1)
        for _ in range(n):
            x=x*self
        return x

    def degree(self):
        return tuple(max(k[i] for k in self.p) for i in range(4))


def formulas():
    T,D,L,V=[Poly({tuple(int(i==j) for j in range(4)):1}) for i in range(4)]
    t=2*T
    d=11*D/12
    q=1+d*L
    slope=(9+V)/7200
    a=poly(1)/2-t/12+t**3*slope
    b=1-a
    r=poly(1)/6-2*t*t*slope
    A=t*a
    E=2+t*t/10
    C=E-t*b
    B=E*a-b
    j=1-t/8
    m=q-a
    P=q-t*d*a
    Q=q+t*d*m
    h=a*q+d*m
    om=(1-A)*(poly(1)/6+A/12+A*A/30)
    eta=q*q*(poly(1)/12-t*t/300)-d*a*(q-t*a)/8
    R=8-t*d
    G=a*(q-h)*(1+d)*(j*q*R-C*Q)+C*R*((1+d)*m*(a*d*m+q*(b/8-r))-b*eta)
    U=a*(1+d)*(m*(q*(b-poly(1)/8)-B)-q*q*t/10+r*q-E*a*a*om)-m*eta
    W=R*(P*(q*(1+d)*(B-a)+t*eta)+h*(j*a*q*(1+d)-t*eta))-C*h*q*(1+d)*P
    F0=U*E*h*P*R+(E*h-B)*a*W
    F1=U*h*P*R+(h-(1-A)*a/2)*a*W
    return G,F0,F1


def bernstein(p,degrees):
    # For each variable the matrix is multiplied by n!, preserving all signs.
    table=p.p
    denom=p.q
    for pos,n in enumerate(degrees):
        denom*=factorial(n)
        mat=[[factorial(k)//factorial(k-j)*factorial(n-j) for k in range(j,n+1)]
             for j in range(n+1)]
        new={}
        for key,c in table.items():
            k=key[pos]
            for j,v in enumerate(mat[k],k):
                idx=key[:pos]+(j,)+key[pos+1:]
                new[idx]=new.get(idx,0)+c*v
        table=new
    return table,denom


def recover(p,degrees,table,denom):
    # Expand the Bernstein basis back into powers, checking all coefficients.
    for pos,n in enumerate(degrees):
        new={}
        for key,c in table.items():
            k=key[pos]
            for j in range(k,n+1):
                idx=key[:pos]+(j,)+key[pos+1:]
                v=(-1)**(j-k)*comb(n,k)*comb(n-k,j-k)
                new[idx]=new.get(idx,0)+c*v
        table=new
    for key in set(table)|set(p.p):
        assert p.q*table.get(key,0)==denom*p.p.get(key,0)


if __name__=="__main__":
    assert __debug__
    for name,p in zip(("g","f_low","f_high"),formulas()):
        degree=p.degree()
        table,denom=bernstein(p,degree)
        count=prod(n+1 for n in degree)
        zeros=0
        for key in product(*(range(n+1) for n in degree)):
            z=table.get(key,0)
            if key[0]+key[1]==0:
                assert z==0
                zeros+=1
            else:
                assert z>0
        value,key=min((v,k) for k,v in table.items() if v>0)
        recover(p,degree,table,denom)
        print(name,"degree",degree,"monomials",len(p.p))
        print("bernstein",count,"zeros",zeros,"positive",count-zeros)
        print("minimum positive",key,Fraction(value,denom))
