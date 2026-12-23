"""Reproduce the failed quadratic modes using only exact decimal operations."""
from decimal import Decimal as D


def value(parameters,d,x,y,z,e):
    eps,eta,s,t,r,de,k=map(D,parameters.split())
    h=(3*(1+eps)-de)*(x-1)+(1+eps)*y+z+eta*e-d
    return s*(d+3*(1-x)-y-z)+t*(y-3*(1-x))+r*e+(1-x)*de**2-x*k-h**2


initial=".59 .25 -.14 .327 .064 .004 .0008"
later=".634 .278 -.206 .341 .077575 .001 .000124"
for d in (9,10,12):
    outcomes=[max(value(initial,d,0,0,z,e) for z in range(5) for e in range(m+1))
              for m in (4*d,4*d+2)]
    assert outcomes[0]<0<=outcomes[1]
    print("first",d,*outcomes)
best=max(value(later,9,0,0,z,e) for z in range(9) for e in range(32))
last=value(later,9,1,0,0,36)
assert best<0 and last<0
print("second",9,best,last)
