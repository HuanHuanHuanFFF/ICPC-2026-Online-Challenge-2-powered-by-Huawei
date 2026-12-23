"""Rational necessary inequalities for three early and three late champions."""
from fractions import Fraction as F

Q = 10000


def bounds():
    assert 100000*480 > 99792*481 and 100000*479 <= 99792*480
    assert F(499000*100007,99792) < 501000
    assert F(99793**2,501000*500) > F(397,10)
    assert 20*(1+F(10,99793-20)) < 21
    assert F(500000,481)*(F(1,99792)-F(1,100007))+F(501000*10,481*99793*(99793-10)) < F(1,10500)
    assert F(99793,99793+21) > F(999,1000)
    assert F(99793**2,(99793+10)**2) > F(999,1000)
    err = 2*(F(100,99793-10)+F(21,2)*(1-F(99793**2,(99793+21)**2)))
    assert err < F(2,100)
    for k in range(3):
        cap = F(4,27)*(F(802,100)+k)**3/F(397,10)
        assert int(cap)==k+1
    print("sum of two scaled curvature errors <",float(err),"det maxima 1,2,3")


def allow(x,y):
    # Entries are i, m_i, q_i, z_low, z_high, sum of prior lower bounds.
    i,m,k,z,Z,s = x
    j,n,l,w,W,t = y
    det = m*n-k*l
    if det<=0:
        return False
    return (500*(z+w)*Z*W + 39700*det*Q**3 + 999*Q*(s*W+t*Z)
            <= (8020+1000*(i+j))*Q*Z*W)


def sides(x,y):
    _,_,_,a,A,_ = x
    _,_,_,b,B,_ = y
    result = []
    def upper(m,k):
        return m*(A if m >= 0 else a) + k*(B if k >= 0 else b)
    for i in (1,2):
        group = []
        for m in range(1,i+2):
            for k in range(-51,22):
                if upper(m-1,k) <= 0:
                    continue
                z = m*a + k*(b if k>=0 else B)
                Z = m*A + k*(B if k>=0 else b)
                if Z<=a or z>=21*Q:
                    continue
                item=(i,m,k,max(a,z),min(Z,21*Q),i*a)
                if allow(item,y):
                    group.append(item)
        if not group:
            return []
        result.append(group)
    return [(u, (2,m,k,max(u[3],z),Z,a+u[3]))
            for u in result[0] for _,m,k,z,Z,_ in result[1]
            if upper(m-u[1],k-u[2])>0 and Z > u[3] and allow((2,m,k,max(u[3],z),Z,a+u[3]),y)]


def possible(a,b,h):
    x=(0,1,0,a,a+h,0)
    y=(0,1,0,b,b+h,0)
    if not allow(x,y):
        return False
    xs=sides(x,y)
    if not xs:
        return False
    ys=sides(y,x)
    return any(allow(u,v) and allow(t,v) and allow(u,w) and allow(t,w)
               for u,t in xs for v,w in ys)


if __name__=="__main__":
    assert __debug__
    bounds()
    # The two axes can be exchanged in this necessary system. Start at side
    # length one, discard only with outward interval bounds, then subdivide.
    regions=[(Q,Q,16*Q)]
    for h in (Q,Q//10,Q//100,Q//1000,1):
        left=[]
        tested=0
        for A,B,W in regions:
            for a in range(A,A+W,h):
                for b in range(B,B+W,h):
                    if a<b:
                        continue
                    tested+=1
                    if possible(a,b,h):
                        left.append((a,b,h))
        print("width",F(h,Q),"checked",tested,"not excluded",len(left),flush=True)
        if len(left)>1000:
            raise ValueError("loose interval bound",left[:4])
        regions=left
        if not regions:
            break
    assert not regions, regions[:2]
