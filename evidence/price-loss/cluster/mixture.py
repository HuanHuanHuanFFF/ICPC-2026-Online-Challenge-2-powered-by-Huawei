"""Integer sign certificates for every nonnegative mixture of the four observed h strata."""

from collections import defaultdict
from fractions import Fraction as F
from hashlib import sha256
from itertools import combinations,pairwise
from json import loads,dumps
from math import lcm

from menu import HERE
from basis import curve
from shape import homogeneous,delta,variation


def families():
    rows=loads((HERE/'basis.json').read_bytes())
    width=max(x['n'] for x in rows.values())
    by_group=[defaultdict(lambda:[0,0]) for _ in range(4)]
    size=[0]*4
    empty=0
    for g in rows.values():
        if g['n']<50:
            continue
        h=g['safe']
        if not h:
            empty+=1
            continue
        tag=0 if h>=11 else 1 if h>=6 else 2 if h>=2 else 3
        size[tag]+=1
        for q,w,c,v in g['series']:
            by_group[tag][q,w+width-g['n']][0]+=c
    assert size==[29,10,12,4] and empty==2
    return size,[curve(width,series)[0] for series in by_group]


def wronskian(a,b):
    A,B=delta(a),delta(b)
    W=[0]*(len(a)+len(A)-1)
    for i,(u,v) in enumerate(zip(a,b)):
        if u==v==0:
            continue
        for j,(p,q) in enumerate(zip(A,B)):
            W[i+j]+=u*q-v*p
    # Independently check the derivative and product factors at rational arguments.
    for x in (F(1,20),F(3,5)):
        h=homogeneous
        assert h(W,x)==h(a,x)*h(B,x)-h(A,x)*h(b,x)
    return W


def structure(c):
    signs=[]
    previous=None
    for k,x in enumerate(c):
        if x and (x>0)!=previous:
            signs.append([k,'+' if x>0 else '-'])
            previous=x>0
    return dict(changes=signs,nonzero=sum(x!=0 for x in c),
                coefficient_sha=sha256((' '.join(map(str,c))+'\n').encode()).hexdigest())


def bracket(c,lo,hi,steps):
    positive=homogeneous(c,lo)>0
    assert homogeneous(c,lo)*homogeneous(c,hi)<0
    for _ in range(steps):
        x=(lo+hi)/2
        value=homogeneous(c,x)
        if not value:
            return x,x
        if (value>0)==positive:
            lo=x
        else:
            hi=x
    assert homogeneous(c,lo)*homogeneous(c,hi)<0
    return lo,hi


def endpoints(c,lo,hi):
    # The return values have the same positive denominator m^(len(c)-1) for all c.
    m=lcm(lo.denominator,hi.denominator)
    a,b=int(lo*m),int(hi*m)
    r=s=1
    pos=neg=0
    negmax=posmax=0
    for z in reversed(c):
        pos=a*pos+r*max(z,0)
        neg=a*neg+r*max(-z,0)
        posmax=b*posmax+s*max(z,0)
        negmax=b*negmax+s*max(-z,0)
        r*=m-b
        s*=m-a
    return pos-negmax,posmax-neg


def critical(W,a,b,m,n,bounds):
    lo,hi=bracket(W,*bounds,47)
    l,r=endpoints(a,lo,hi)
    u,v=endpoints(b,lo,hi)
    assert l<=r<0<u<=v
    # A,C are the raw derivatives. The second group's *probability* is
    # (-n A) / (m C - n A). m,n are the sizes of the two groups.
    scale=10**10
    low=(-r*n*scale)//(v*m-r*n)
    high=-((l*n*scale)//(u*m-l*n))
    assert 0<low<high<scale and high-low<=2
    return dict(x_interval=[str(lo),str(hi)],x=float((lo+hi)/2),prob_floor=low,prob_ceil=high)


def ratio_certificate(W):
    a,b,d=W
    assert all(x[2]<0 and x[3]<0 for x in W)
    assert all(v>=0 for x in W for v in x[5:183]+x[839:])
    assert all(x[5]>0 and x[183]>0 and x[838]>0 for x in W)
    assert all(x>0 for x in d[183:839])
    # On the central interval, lambda*(-a/d)+mu*(-b/d) has one maximum.
    points=[(-F(a[k],d[k]),-F(b[k],d[k])) for k in range(183,839)]
    steps=[(u-x,v-y) for (x,y),(u,v) in pairwise(points)]
    middle=[]
    for k,(x,y) in enumerate(steps,183):
        assert (x>0)==(k<294) and (y>0)==(k<571)
        assert x and y
        if 294<=k<571:
            middle.append(-y/x)
    assert all(v<u for u,v in pairwise(middle))
    c,index=max((max(x,0)+max(y,0),k) for k,(x,y) in enumerate(points,183))
    assert 0<c<F(1,2)
    assert all(homogeneous(x,F(1,20))>0 for x in W)
    return dict(window=[183,838],sign_changes=[294,571],strict_drops=len(middle)-1,
                peak_index=index,bound=str(c),bound_dec=float(c),reciprocal=float(1/c))


def example(size,records,weights,marks):
    factor=lcm(*size)
    vals=[sum(x*w*(factor//n) for x,w,n in zip(row,weights,size)) for row in zip(*records)]
    c=delta(vals)
    points=[F(x,100) for x in marks]
    assert [homogeneous(c,x)>0 for x in points]==[True,False,True,False]
    roots=[]
    for u,v in pairwise(points):
        l,r=bracket(c,u,v,34)
        x=(l+r)/2
        den=factor*sum(weights)*(x.denominator**(len(vals)-1))
        roots.append(dict(left=str(l),right=str(r),x=float(x),y=float(F(homogeneous(vals,x),den))))
    return dict(masses=weights,sign_marks_percent=marks,roots=roots)


def run():
    size,records=families()
    slopes=[delta(z) for z in records]
    windows=[(7,8),(15,16),(28,29),(65,66)]
    for c,(l,r) in zip(slopes,windows):
        assert variation(c)==1 and homogeneous(c,F(l,100))>0>homogeneous(c,F(r,100))
    pairs={}
    long=[]
    for i,j in combinations(range(4),2):
        W=wronskian(slopes[i],slopes[j])
        info=structure(W)
        if j==3:
            long.append(W)
        samples={(0,1):[1,2],(0,2):[5],(0,3):[5,20,65],
                 (1,2):[4,5,7],(1,3):[5,40,65],(2,3):[5]}[i,j]
        signs=[homogeneous(W,F(t,100)) for t in samples]
        assert all(signs) and signs[-1]>0
        assert variation(signs)+int((signs[0]>0)!=(info['changes'][0][1]=='+'))==variation(W)
        info['marks']=[[t,'+' if q>0 else '-'] for t,q in zip(samples,signs)]
        if j==3 and i<2:
            assert variation(W)==3
            info['weight_limits']=[critical(W,slopes[i],slopes[j],size[i],size[j],(F(l,100),F(r,100)))
                                   for l,r in pairwise(samples)]
            assert info['weight_limits'][0]['prob_floor']>info['weight_limits'][1]['prob_ceil']
        else:
            assert samples[-1]<windows[i][0]
        pairs[f'{i}-{j}']=info
    ratio=ratio_certificate(long)
    combined=list(map(sum,zip(*long)))
    assert variation(combined)==1 and homogeneous(combined,F(1,20))>0
    cases=[example(size,records,*args) for args in (
        ([49,0,0,1],[5,15,40,67]),
        ([0,23,0,2],[5,30,50,67]),
        ([978,1,1,20],[5,15,40,67]))]
    return dict(size=size,peak_percent=windows,weight_scale=10**10,pairs=pairs,
                ratio_test=ratio,combined=structure(combined),examples=cases)


if __name__=='__main__':
    print(dumps(run(),indent=2))
