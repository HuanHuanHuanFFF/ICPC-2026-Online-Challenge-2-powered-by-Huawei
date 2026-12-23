"""Two predetermined native instances testing a parent tangent, not a solver."""
import gzip
from hashlib import sha256
import json
from pathlib import Path
from fractions import Fraction as F
import sys
from tempfile import TemporaryDirectory

from bounds import diff,nexp,scale,show

BASE=Path(__file__).resolve().parent
JUDGE=BASE.parent/'structural-discovery'/'scripts'
assert sha256((JUDGE/'judge.py').read_bytes()).hexdigest()=='90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3'
sys.path.insert(0,str(JUDGE))
from judge import Instance

B=3408509470013
C=10120013
T=F('1.998')
U=49900000
rho=F(C,B)
a=list(range(1,501))
w=a[::-1]
p=a[::2]+a[1::2]


def fixture(q,loss):
    def milli(i):
        return f"{i//1000}.{i%1000:03d}" if i else '0'
    rows=[f'500 1 {B}']
    for v in a:
        rows.append(f'{milli(q if v==1 else 0)} {50000 if v>=487 else 0} {10000 if v<=487 else 1} 1')
    for i in a:
        rows.append(' '.join(milli(100000-(loss if i==1 else 0)) if j==i+1 else
                              '100' if j+1==i else '0' for j in a))
    for i in a:
        rows.append(' '.join('1' if j==i-1 else '0' for j in a))
    return ('\n'.join(rows+['0']+['1 500']*500)+'\n').encode()


def check(q,loss):
    assert (q,loss) in ((1,2),(1000,1998))
    raw=fixture(q,loss)
    fp=BASE/f'tangent-{q}.in.gz'
    if not fp.exists():
        fp.write_bytes(gzip.compress(raw,mtime=0))
    assert raw==gzip.decompress(fp.read_bytes())
    with TemporaryDirectory() as tmp:
        path=Path(tmp)/'tangent.in'
        path.write_bytes(raw)
        g=Instance(path)
    assert g.B==B and g.Q==q and g.n==500 and not g.edges and set(g.windows)=={(1,500)}
    assert all(0<=e<=1000 and 0<=h<=100000 for e,h in zip(g.R,g.S,strict=True))
    assert sum(x>0 for x in g.R)==499 and sum(x>0 for x in g.S)==998
    def audit(b):
        report=g.judge((' '.join(map(str,b))+'\n').encode())
        assert report['valid']
        c,h,e=report['cost'],report['quality_milli'],report['risk_milli']
        t=F(c,B)+F(e,500000)
        return report,F(h,q)-t,scale(F(100*h,U+q),nexp(t))
    A,L,V=audit(a),audit(w),audit(p)
    assert A[0]['cost']==C and A[0]['quality_milli']==U+q-loss and A[0]['risk_milli']==0
    assert L[0]['cost']==B and L[0]['quality_milli']==U+q and L[0]['risk_milli']==499000
    assert V[0]['quality_milli']==q and V[0]['risk_milli']==0
    assert L[1]>A[1]>V[1] and A[2][0]>L[2][1]>L[2][0]>V[2][1]
    # Every other word misses >=1 undirected path edge, so loses >=100000 milligains.
    assert L[1]>F(U+q-100000,q)
    assert loss<100000
    exact=scale(100,diff(scale(1-F(loss,U+q),nexp(rho)),nexp(T)))
    assert diff(A[2],L[2])==exact
    assert 100*(1-nexp(F('1.997'))[0])<exact[0]
    assert F(1997,1000)*1001/(U+1001)>F(1998,U+1000)
    return {'sha':sha256(raw).hexdigest(),'target':A[0],'linear':L[0],'parent':V[0],
            'linear_margin_over_true':str(L[1]-A[1]),'gap':show(*exact)}


if __name__=='__main__':
    print(json.dumps([check(1,2),check(1000,1998)], indent=2))
