"""Independent finite checks of the all-crossing inequalities and equality cases."""

from fractions import Fraction as Q
from hashlib import sha256
from itertools import combinations
from json import dumps, loads
from pathlib import Path
import gzip

from fixture import tasks, params, path, bill

SOURCE = Path(__file__).resolve().parents[2] / 'parent-circles'


def inverse(i, j):
    if i == j:
        return 0
    return (1 if i < j else -1) * (-1 if (i+j)%2 else 1)


def product_is_identity(size):
    for j in range(size):
        column = [inverse(i,j) for i in range(size)]
        remaining, prior = sum(column), 0
        for i, x in enumerate(column):
            remaining -= x
            assert remaining - prior == (i == j)
            prior += x


def compare_all(m, mask, word):
    k = 2*m
    pos = {x:i for i,x in enumerate(word)}
    indices = {x:[j for j,u in enumerate(mask) if u < x <= u+k] for x in word}
    for x in word:
        for y in word:
            delta = int(pos[x]<pos[y])-int(x<y)
            assert delta == sum(inverse(i,j) for i in indices[x] for j in indices[y])


def six(m,s,d,use_d0):
    h,g,r,j = params(m)
    radius = Q((m-1)*d*d,2) if use_d0 else Q(s*(s*s-1),3)+Q((m-s)*s*s,2)
    value = s*h*(h+1) - Q(2*h+1,2)*(s-1)*(s-d)-Q(g*d*d,4)-radius
    return value*m/2


def sharp(m,s,h,g):
    return s*h*(h+1) - s*(s*s-1)//3 - (g+2*(m-s))*(s*s//4)


def witnesses(m,s):
    k=2*m
    if s==1:
        for x in range(k-1):
            if x+1 != m-m%2:
                yield (x,x+1)
    elif s%2:
        for x in range(s-1,k-s,2):
            yield (*range(s-1),x,x+1,*range(k-s+1,k))
    else:
        yield (*range(s),*range(k-s,k))


def expand(mask,m,h,g,r,j):
    # Both formulas are scaled by two, to keep all computations integral.
    pts = [(x+1,h+(x+1)%2,r+x+1+g*(x+1>j)) for x in mask]
    direct = sum((-1 if (a+b)%2==0 else 1)*u*v*(y-x)
                 for a,(_,u,x) in enumerate(pts) for b,(_,v,y) in enumerate(pts) if a<b)
    u,v = (sum((-1)**a*p for a,(x,p,_) in enumerate(pts) if (x>j)==side)
           for side in (False,True))
    jump = -g*u*v
    terms = []
    internal = 0
    for (x,p,_),(y,q,_) in zip(pts[::2],pts[1::2]):
        internal += p*q*(y-x)
        terms.append((p-q,x+y,(p+q)*(y-x)))
    cross2 = sum((c-f)*d*e + z*d - w*e
                 for (d,c,w),(e,f,z) in combinations(terms,2))
    assert 2*direct==2*(internal+jump)+cross2
    return direct


def finite(m):
    k = 2*m
    h,g,r,j = params(m)
    p,o = tasks(m)
    assert min(o[1:])>=0 and max(o)<=50000 and min(p[1:])>=1 and max(p)<=10000
    assert g*3>8*(h+Q(1,2))
    old = bill(path(m),p,o)
    end = bill(path(m,range(k)),p,o)
    assert 2*(end-old)==m*sharp(m,m,h,g)<0
    assert 0 < end < old <= 10**15
    cells = [six(m,s,d,flag) for s in (1,m-1)
             for d,flag in ((0,True),(Q(s,2),False),(s,False))]
    assert min(cells)>0
    table = []
    for s in range(1,m):
        exact = sharp(m,s,h,g)
        assert 2*h*(h-1)>(s-1)*(2*h+3)
        assert six(m,s,0,True)>six(m,s,s,False)>0
        assert six(m,s,Q(s,2),True)>=six(m,s,Q(s,2),False)>six(m,s,s,False)
        if s>=2:
            for d in range(s):
                d1 = s*(s*s-1)//3+2*(m-s)*(s*s//4)
                d0 = (2*m-2)*(d*d//4)
                assert 2*s*h*(h+1)-(2*h+1)*(s-1)*(s-d)-2*g*(d*d//4)-2*min(d1,d0)>2*exact
        w = next(witnesses(m,s))
        assert 2*(bill(path(m,w),p,o)-old)==m*exact
        table.append(m*exact//2)
    assert min(table)==table[-1] and table.count(table[-1])==1
    if m<=8:
        for size in range(k+1):
            minima = set()
            for mask in combinations(range(k),size):
                word=path(m,mask)
                assert (word is None)==(size%2==1)
                if word is None:
                    continue
                if m<=4:
                    compare_all(m,mask,word)
                fee=bill(word,p,o)-old
                assert 2*fee==m*expand(mask,m,h,g,r,j)
                if 0<size<k:
                    assert fee>=table[size//2-1]
                    if fee==table[size//2-1]:
                        minima.add(mask)
            if 0<size<k and size%2==0:
                assert minima==set(witnesses(m,size//2))
    return dict(m=m,old=old,new=end,six=[str(x) for x in cells],min_gap=table[-1],
                min_count=len(list(witnesses(m,m-1))),by_s=table if m==125 else None)


def check_source(last):
    raw=gzip.decompress((SOURCE/'isolated-500.in.gz').read_bytes())
    tokens=iter(map(int,raw.split()))
    assert [next(tokens) for _ in range(3)]==[500,1,last['old']]
    p,o=tasks(125)
    for i in range(1,501):
        assert [next(tokens) for _ in range(4)]==[1,o[i],p[i],1]
    assert all(next(tokens)==0 for _ in range(500000+1))
    assert list(tokens)==[1,500]*500
    source=loads((SOURCE/'verify_capacity.json').read_bytes())
    assert source['largest']['sha256_unpacked']==sha256(raw).hexdigest()
    assert source['largest']['old']==path(125)
    assert source['largest']['new']==path(125,range(250))
    return sha256(raw).hexdigest()


def check():
    for size in range(2,251,2):
        product_is_identity(size)
    results=[finite(m) for m in range(2,126)]
    return dict(raw_sha256=check_source(results[-1]),orders_checked=sum(4**m for m in range(2,9)),
                integer_inverse_sizes=125, cardinalities=sum(range(1,125)), rows=results)


if __name__=='__main__':
    print(dumps(check(),separators=(',',':')))
