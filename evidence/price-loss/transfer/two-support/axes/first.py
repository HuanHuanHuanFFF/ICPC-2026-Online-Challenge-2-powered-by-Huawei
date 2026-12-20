"""Physical order and charges of a single closed-price candidate."""
from pathlib import Path
import sys
from fractions import Fraction as F
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from support import L,H,M,D,P,Q,N,G0,W,eta,beta,alpha,nexp,show
from menus import range_at
HOT=(8,7,9,6,10,5,11,2,12,3,13,4,14,1)
TAIL=(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
A=[i for i in range(15,486,2) if i!=441]
slot=[0]+[x for x in range(1,501) if x not in A]


def orders():
    L=list(range(1,501))
    def place(hot,cold):
        q=L.copy()
        it=iter(cold)
        for p in slot[1:]:
            q[p-1]=486+hot[p] if p in hot else next(it)
        return q
    Y=slot[1:252]
    highcold=Y[:237]+[Y[236+i] for i in TAIL]
    H=place(dict(enumerate(HOT,1)),highcold)
    M=place(dict(zip((9,90,*range(356,377,2),441),[1,2]+[x for x in HOT if x not in (1,2)],strict=True)),highcold)
    cold=[v for i in range(1,13,2) for v in (i+1,i)]+Y[12:]
    U=place({1:1,**{486+i:i for i in range(2,15)}},cold)
    return L,H,M,U


def bill(word):
    result=0
    length=1
    for i in word:
        p=(10000 if i<=487 else 1)-(i in (1,2,3,15,487))
        o=50000*(i>=487)-87*(i==487)-2*(i==488)
        result+=p*length+o
        length+=o
    return result


if __name__=="__main__":
    words=orders()
    edges=[set(zip(q,q[1:])) for q in words]
    for r,q in enumerate(words):
        assert sorted(q)==words[0]
        print(r,bill(q),[i for i,x in enumerate(q,1) if x>486])
        for mask in range(1,16):
            if mask>>r&1:
                group={(a,b)for a,b in edges[r] if sum(1<<i for i in range(4) if (a,b)in edges[i])==mask}
                if group:print(mask,len(group),sorted(group)[:5])
    fee=bill(words[3])-L
    print("max-risk",499000-1000*len(edges[3]&edges[0]))
    for r in range(481000,488000,1000):
        print(r,range_at(fee,r))
