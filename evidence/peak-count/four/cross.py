"""A fixed obstruction to central mismatch pairing, on amplitudes 1,1,1,3."""
from itertools import product


def obstruction():
    M=range(3,7)
    ordinary=list(product(M,M))
    special=[(7,i) for i in range(3)]+[(i,7) for i in range(3)]
    positive=[a+b for a in special for b in ordinary]
    negative=[a+b for a in ordinary for b in special]
    q=[-1]*3+[0]*4+[3]
    def weight(x):
        return sum(v*q[i] for i,v in zip(x,(1,1,-1,-3)))
    def linked(x,y):
        if weight(x)>weight(y): x,y=y,x
        for pos,(a,b,f) in enumerate(zip(x,y,(1,1,-1,-3))):
            if f<0:a,b=b,a
            if a<3 and (b==6 or b==7 or (3<=b<6 and b!=a+3)) or (3<=a<6 and b==7):
                if weight(y)-weight(x)>=abs(f)*(q[b]-q[a]):return True
        return False
    assert all(not linked(x,y) for y in negative if y[2]==7 for x in positive)
    sources=[x for x in positive if x[3]!=6]
    targets=[y for y in negative if y[3]==7]
    assert all(linked(x,y) for x in sources for y in targets)
    assert len(sources)>=len(targets)
    print("both mismatch sides",len(positive),len(negative),
          "fully linkable targets",len(targets),"unreachable targets",len(negative)-len(targets))


if __name__=="__main__":
    obstruction()
