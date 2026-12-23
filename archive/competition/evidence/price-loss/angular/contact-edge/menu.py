"""Read and verify a fixed explicit menu on one n=500 input; no optimizer."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
from instances import render
from bounds import neg,show

SLOTS=[200]*265+[1,2,4,8,16,8,40,80,40]
B=3571799649826
K=99800
M=53138


def order(s):
    if s=='high':
        double=[[226+3*j,228+3*j] for j in range(62)]
        used=set(x for group in double for x in group)
        bundles=double+[[x] for x in range(226,500) if x not in used]
        assert len(bundles)==212
        return list(range(13,-1,-1))+[u for i,row in enumerate(bundles) for u in row+[14+i]]
    n,residue=divmod(s,200)
    chosen=set(range(265-n,265))
    chosen.update(265+i for i in range(3) if residue>>i&1)
    for j,num in enumerate(((residue//8)%5,residue//40)):
        start=268+3*j
        chosen.update(start+r for r in [(),(2,),(0,2),(1,2),(0,1,2)][num])
    return (list(range(14,226))+[226+i for i in range(274) if i not in chosen]
            +list(range(14))+[226+i for i in sorted(chosen,reverse=True)])


def input_data():
    p=45*K-1-45*sum(SLOTS)
    q,r=divmod(p,212)
    jobs=[(50000,1)]*14+[(0,q+int(i<r)) for i in range(212)]+[(0,45*w) for w in SLOTS]
    gains={}
    for j,w in enumerate(SLOTS):
        for i in [13,*range(227+j,500)]:
            gains[i,226+j]=(500*w,5*w)
    hi=order('high')
    for i,j in zip(hi,hi[1:]):
        assert (i,j) not in gains
        gains[i,j]=(100000,1000)
    return render(500*18010,1,B,jobs,gains,[],[(1,500)]*500,uniform=True)


def verify():
    data=gzip.decompress((HERE/'menu.in.gz').read_bytes())
    assert data==input_data()
    it=iter(data.split())
    def units():
        a,_,b=next(it).partition(b'.')
        return 1000*int(a)+int(b.ljust(3,b'0'))
    assert [int(next(it)) for _ in range(3)]==[500,1,B]
    jobs=[(units(),int(next(it)),int(next(it)),int(next(it))) for _ in range(500)]
    assert all(q==18010 and 0<=o<=50000 and 1<=p<=10000 and z==1 for q,o,p,z in jobs)
    s,r=[[[units() for _ in range(500)] for _ in range(500)] for _ in range(2)]
    assert all(0<=g<=100000 and g==100*x for row,err in zip(s,r) for g,x in zip(row,err))
    assert all(s[i][i]==0 for i in range(500))
    assert int(next(it))==0
    assert all((int(next(it)),int(next(it)))==(1,500) for _ in range(500))
    assert next(it,None) is None

    def physical(word):
        assert sorted(word)==list(range(500))
        c=g=e=0
        tokens=1
        for j,x in enumerate(word):
            _,o,p,q=jobs[x]
            c+=tokens*p+o*q
            tokens+=o
            if j:
                g+=s[word[j-1]][x]
                e+=r[word[j-1]][x]
        assert c<=B
        return c,g,e

    low,high=physical(order(0)),physical(order('high'))
    assert low==(9741013,0,0) and high==(3143709041013,49900000,499000)
    digest=sha256()
    for j in range(53200):
        row=physical(order(j))
        assert row==(low[0]+31500000*j,500*j,5*j)
        if j:
            assert (row[0]-low[0])*K>j*(high[0]-low[0])
        digest.update(('%d,%d,%d,%d\n'%(j,*row)).encode())
    L=1/(F(31500000,B)+F(1,100000))
    t=F(high[0]-low[0],B)+F(499,500)
    assert M-1<K/t<M and F('53137.54')<L<F('53137.56')
    h=M-L
    delta=(1-h)**2/(2*L*(L+1-h))-h*h/(2*L*(L-h))
    raw_lower=18*delta/(1+delta)
    assert raw_lower>F('3e-10')
    e0=neg(F(low[0],B))
    e1=neg(F(high[0],B)+F(499,500))
    a,b=neg(t)
    assert 18010<K*a/(1-a)<K*b/(1-b)<18011
    def scores(j):
        y=M-j
        primal=neg(F(low[0],B)+F(y,L))
        win=[100*M*z/(j+K) for z in primal]
        ends=[max(100*j*z/(j+K),100*v) for z,v in zip(e0,e1)]
        return win[0]-ends[1],win[1]-ends[0]
    peak,other=scores(18010),scores(18011)
    assert peak[0]>max(F(8),other[1])
    # An explicit off-menu legal word with baseline cost and positive gain.
    extra=order(0)
    extra[215],extra[216]=extra[216],extra[215]
    witness=physical(extra)
    assert witness[0]==low[0] and witness[1]>0
    return dict(input_sha256=sha256(data).hexdigest(),word_bill_sha256=digest.hexdigest(),
                n=500,words=53201,M=M,L=show(L),t=show(t),peak_j=18010,
                D_scaled_12=[peak[0]*10**12//1,-(-peak[1]*10**12//1)],
                low=low,high=high,off_menu=witness)


if __name__=='__main__':
    assert __debug__
    print(json.dumps(verify(),indent=2))
