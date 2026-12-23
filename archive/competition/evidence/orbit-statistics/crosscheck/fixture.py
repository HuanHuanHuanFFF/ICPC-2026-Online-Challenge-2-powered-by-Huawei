"""Independent direct billing of the specified fixed family; indices start at 1."""

from fractions import Fraction as F


def params(m):
    h = m+2
    target = F(m*(h*(h+1) - F(m*m-1,3)), m*m//4)
    g = 2*(target//2+1)
    cut = m-(m%2)
    r = (m-cut//2)*g + (h+1)%2
    return h,g,r,cut


def tasks(m):
    h,g,r,cut = params(m)
    k = 2*m
    n = 2*k-1+int(m==125)
    p,o = [1]*(n+1), [0]*(n+1)
    p[0]=0
    for x in range(1,k+1,2):
        p[x]=m+1
        p[k+x-1]=m+1
    target = [(h+j%2)*F(r+j+g*(j>cut),2) for j in range(1,k+1)]
    assert all(x.denominator==1 for x in target)
    for i in range(1,k):
        a = int(target[i]-target[i-1])
        o[k+i if a>=0 else i] = abs(a)
    o[k] = int(target[-1])-sum(o[k+1:])
    assert all(sum(o[i:i+k])==target[i-1] and sum(p[i:i+k])==m*(h+i%2) for i in range(1,k+1))
    return p,o


def path(m, part=(), ell=None):
    """Trace the two prescribed endpoint circles or a member of the stated family."""
    k = 2*m
    p = list(range(1,2*k))+[0]
    if ell is not None:
        p[0],p[k],p[k+ell]=p[k],p[k+ell],p[0]
    for i in part:
        p[i],p[k+i]=p[k+i],p[i]
    v, word = p[0], []
    while v:
        word.append(v)
        v=p[v]
    if len(word)!=2*k-1:
        return None
    if m==125:
        word.append(2*k)
    return word


def bill(word,p,o):
    assert sorted(word) == list(range(1,len(p)))
    value,tokens=0,1
    for v in word:
        value += tokens*p[v]+o[v]
        tokens += o[v]
    return value
