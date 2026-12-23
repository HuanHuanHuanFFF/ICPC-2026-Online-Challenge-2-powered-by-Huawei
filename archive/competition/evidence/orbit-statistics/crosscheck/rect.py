"""Check analytic interval envelopes for the two detour halves."""

from fixture import params,tasks


def constants(m):
    p,o=tasks(m)
    h,g,r,j=params(m)
    l=j-1
    k=2*m
    P=sum(p[k+1:k+l+1])
    U=sum(o[k+1:k+l+1])
    W=P*(r+1)-2*m*U
    a=(l-1)//2
    right=(m-1-a,m*h-P,P,W+P*(j+g-1))
    left=(a,P,-P-m*(h+1),-W)
    return left,right


def cap(m,side,d):
    n,p,D,W=side
    total=m*d*W
    for t in range(2*n):
        r=t//2
        lo_b = 1-n+r
        hi_b = n-r-t%2
        options=[]
        for odd in range(2):
            if t==0:
                if odd:
                    continue
                lo_a=hi_a=0
            else:
                lo_a=1-r-(t%2)*(1-odd)
                hi_a=r+(t%2)*odd
            lo=max(lo_a,d+lo_b if odd else d-hi_b)
            hi=min(hi_a,d+hi_b if odd else d-lo_b)
            if lo<=hi:
                for a in (lo,hi):
                    b=a-d if odd else d-a
                    options.append((p+m*a)*(p+m*b+D) if odd else m*b*(D-m*a))
        assert options,(m,side,d,t)
        total+=max(options)
    return total


def interval_value(m,side,mask):
    n,p,D,W=side
    d=sum((i%2)*(-1)**j for j,i in enumerate(mask))
    value=m*d*W
    a,r=0,0
    for t in range(2*n):
        if t in mask:
            a+=(-1)**r*(t%2)
            r+=1
        if r%2:
            value+=(p+m*a)*(p+m*(a-d)+D)
        else:
            value+=m*(d-a)*(D-m*a)
    return d,value
