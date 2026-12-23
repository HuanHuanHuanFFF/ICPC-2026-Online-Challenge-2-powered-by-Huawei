"""All terms in the six-versus-six comparison, and the seed expansion."""
from itertools import product


def combined(row):
    return tuple(map(sum,zip(*row)))


def quality(p):
    return sum(w*z for w,z in zip((529,177,100,26),p))


def check_all():
    V=(0,3,3,0)
    U=(1,1,1,0)
    minimum=[10**6]*5
    count=0
    for b,i,e in product(range(2),range(4),range(13)):
        h=(0,b,i,e)
        parts=[(e+j)//4 for j in range(4)]
        P=[U,U,h,V,V,V]
        Q=[(1,0,i,0),(1,0,2+b,0),(0,2+b,3-b,parts[0])]
        Q.extend((0,3,2,z) for z in parts[1:])
        assert combined(P)==combined(Q)
        for x in Q[2:]:
            assert 1<=sum(abs(w-v) for w,v in zip(x,V))<=4
            assert x[-1]<=e
        x=sorted(map(quality,P),reverse=True)
        y=sorted(map(quality,Q),reverse=True)
        for j in range(1,6):
            gap=sum(x[:j])-sum(y[:j])
            assert gap>0
            minimum[j-1]=min(minimum[j-1],gap)
        count+=1
    print("cases",count,"minimum descending prefix gaps",minimum)


def check_seed():
    # Exact integers, quadratic values multiplied by 10^6.
    high=[]
    for a,b,i,e in product(range(2),range(4),range(4),range(166)):
        h=5990*(a-1)+2000*b+1000*(i-3)+25*e
        excess=-h*h-500000*(i-3)-150000*b+850*e-200+(1-a)*450300
        if excess>=0:
            high.append((a,b,i,e))
    V=(0,3,3,0)
    assert len(high)==818 and V in high
    assert min(sum(abs(w-v) for w,v in zip(x,V)) for x in high if x!=V)==5
    assert (1,0,0,165) in high
    print("seed high count",len(high),"nearest distance to V",5)


if __name__=="__main__":
    check_all()
    check_seed()
