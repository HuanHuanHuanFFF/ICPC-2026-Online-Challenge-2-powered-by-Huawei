"""498 legal insertion positions with the maximal number of distinct nonempty neighborhoods."""
from pathlib import Path
from tempfile import TemporaryDirectory
from fractions import Fraction as F
from hashlib import sha256
import sys
import json
import gzip

from bounds import scale,nexp,diff,show
BASE=Path(__file__).resolve().parent
JUDGE=BASE.parent/'structural-discovery'/'scripts'
assert sha256((JUDGE/'judge.py').read_bytes()).hexdigest()=='90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3'
sys.path.insert(0,str(JUDGE))
from judge import Instance

X=35000250
H=248
# Row 0 is the unique true champion, 1 the single trigger. Odd/even gaps are not colors.
rows=[('champion',0),('single',0)]+[('lower',j) for j in range(1,H+1)]+[('upper',j) for j in range(1,H+1)]
assert len(rows)==498


def instance():
    bills={}
    for i,(role,k) in enumerate(rows,1):
        if role in ('single','lower'):
            bills[i,i+1]=(70000+k,1000)
        elif role=='upper':
            bills[i,500]=(250*k,1000)
            bills[500,i+1]=(250*k,1000)
    q=X-sum(bills.get((i,i+1),(0,0))[0] for i in range(1,499))
    assert 0<=q<=50000000
    def milli(a):
        return f'{a//1000}.{a%1000:03d}' if a else '0'
    labels=range(1,501)
    lines=['500 1 500']
    lines.extend(milli(q//500+(i<=q%500))+' 0 1 1' for i in labels)
    for item in (0,1):
        for i in labels:
            lines.append(' '.join(milli(bills.get((i,j),(0,0))[item]) for j in labels))
    lines+=['498']+[f'{i} {i+1}' for i in range(1,499)]
    lines+=['1 500']*499+['2 499']
    return ('\n'.join(lines)+'\n').encode()


def audit():
    fp=BASE/'chain.in.gz'
    raw=instance()
    if not fp.exists():
        fp.write_bytes(gzip.compress(raw,mtime=0))
    assert gzip.decompress(fp.read_bytes())==raw
    with TemporaryDirectory() as folder:
        path=Path(folder)/'chain.in'
        path.write_bytes(raw)
        g=Instance(path)
    assert (g.n,g.B,g.L)==(500,500,1)
    assert all(g.S[501*i]==g.R[501*i]==0 for i in range(500))
    assert all(0<=s<=100000 and 0<=r<=1000 for s,r in zip(g.S,g.R,strict=True))
    assert g.edges==[(i,i+1) for i in range(498)]
    assert g.windows==[(1,500)]*499+[(2,499)]
    q=[]
    r=[]
    score=[]
    for i,(role,k) in enumerate(rows,1):
        word=list(range(1,i+1))+[500]+list(range(i+1,500))
        obs=g.judge(' '.join(map(str,word)).encode())
        assert obs['valid'] and obs['cost']==500
        h,e=obs['quality_milli'],obs['risk_milli']
        assert h==X+(-70000-k if role in ('lower','single') else 500*k)
        assert e==249000+(-1000 if role in ('lower','single') else 2000 if role=='upper' else 0)
        q.append(h)
        r.append(e)
        score.append(scale(F(100*h,g.Q+49900000),nexp(1+F(e,500000))))
    assert score[0][0]>max(h for l,h in score[1:])
    # Every possible one- or two-opponent obstruction checked on the actual input.
    def loss(i,j):
        denom=max(q[0],q[i],q[j])
        a,b,c=[500000*q[v]-denom*r[v] for v in (0,i,j)]
        return a<max(b,c)
    edges=0
    for i in range(1,len(rows)):
        assert loss(i,i)==(i==1)
        for j in range(i+1,len(rows)):
            need=i==1 or (rows[i][0]=='lower' and rows[j][0]=='upper' and rows[i][1]<=rows[j][1])
            assert loss(i,j)==need
            edges+=int(need and i!=1)
    assert edges==H*(H+1)//2
    # For the whole family proof, allow even the crude 497 equal maximal subtractions.
    assert X-497*(70000+H)>0
    assert X*nexp(F(1,500))[0]>X-70000
    assert (X+500*H)*nexp(F(1,250))[1]<X
    return {'raw_sha256':sha256(raw).hexdigest(),'q_milli':g.Q,'words':len(rows),'singletons':1,
            'distinct_nonempty_neighborhoods':H,'pairs':edges,
            'true_score':show(*score[0]),'lead':show(*diff(score[0],max(score[1:])))}


if __name__=='__main__':
    print(json.dumps(audit(),indent=2))
