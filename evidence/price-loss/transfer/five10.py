"""Parameter rows for the second physical construction, with a four-step rebate."""
from pathlib import Path
from fractions import Fraction as F
from hashlib import sha256
import argparse
import gzip

HERE=Path(__file__).resolve().parent
K=(98,98,98,98,97)
SHIFT=(1,0,0,0,-1)
H=75
S=400
P=4700
J=(1,98,103,200)
Q=97


def weights():
    a,d,o=[0],[0],[0]
    for b,(k,w) in enumerate(zip(K,SHIFT)):
        A=[5]+[70]*6+[5*k-420]
        O=[(S*5+w)*v//5 for v in A]
        z=round(F(sum(O[1:]),H))
        D=[64 if b<4 else 83]+[z//7+(i<z%7) for i in range(7)]
        if b<4:
            A.extend([5,0])
            O.extend([S*5+w,0])
            D.extend([8,6])
        else:
            A.extend([4,1])
            O.extend([S*4+w,S])
            D.extend([2,6])
        a.extend(A)
        o.extend(O)
        d.extend(D)
    return a,d,o


def step(t):
    return sum(t>=j for j in J)


def table():
    a,d,o=weights()
    fee=[P*(x-S*y) for x,y in zip(o,a)]
    stage=[x-H*v for x,v in zip(o,d)]
    end=200*sum(fee)+len(J)*sum(stage)
    return a,d,o,fee,stage,end


def primitive():
    a,d,o,fee,stage,end=table()
    c=1
    base=0
    for out,p in [(H*(j in J),P-1+(j in J)) for j in range(200,0,-1)]+list(zip(o[1:],[t-1 for t in d[1:]])):
        base+=c*p+out
        c+=out
        base+=c
    return base,P*S*499000+end


if __name__=="__main__":
    import bound
    a,d,o,fee,stage,end=table()
    print("A",a,"d",d,"O",o,"fee",fee,"stage",stage,"end",end)
    print("primitive",primitive())
    print("B",*[round(primitive()[1]/(bound.logratio(j)[0]-bound.R)) for j in (58081,58082)])
