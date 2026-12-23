"""Verify one and three given physical seams, including the integer crossing table."""
import csv
from fractions import Fraction as F
from functools import lru_cache
import gzip
from hashlib import sha256
from io import StringIO
import itertools
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

BASE=Path(__file__).resolve().parent
E=BASE.parent.parent
sys.path.insert(0,str(E/'price-loss'))
from bounds import nexp,show
JUDGE=E/'structural-discovery'/'scripts'
assert sha256((JUDGE/'judge.py').read_bytes()).hexdigest()=='90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3'
sys.path.insert(0,str(JUDGE))
from judge import Instance

K=10**30
BUDGET=10**15
DATA_SHA='7ba9574e69722c62df50542a62a04da05f0dff3a52e012e34f9235368300e7f9'


def table():
    raw=gzip.decompress((BASE/'triangle.csv.gz').read_bytes())
    assert sha256(raw).hexdigest()==DATA_SHA
    rows={}
    for k,d,g,c,Q,A,B,a,b in (map(int,rec.values()) for rec in csv.DictReader(StringIO(raw.decode()))):
        assert (k,d) not in rows and (g,c,Q)==(400,4,50000000+200*d-500-400*(k-3))
        assert 1<=A<=100000 and 1<=B<=200000 and 1<=a<=1000 and 1<=b<=2000 and A!=B and a!=b
        rows[k,d]=(Q,A,B,a,b)
    assert set(rows)=={(k,d) for k in range(4,251) for d in range(3,(k+2)//2+1)}
    return rows


@lru_cache(maxsize=None)
def exponential(r):
    a,b=nexp(F(500,BUDGET)+F(r,500000))
    return a*K//1,-(-b*K//1)


def cards(k,d,tri,rows):
    if tri:
        Q,A,B,a,b=rows[k,d]
        return Q,(3*A,A+B,B,0),(3*a,a+b,b,0)
    J=k-d+2
    Q=50000000-400*J-200*(d-1)-40
    assert 1<=J<=250
    return Q,(400*J,400*J+400,800),(4*J,4*J+4,8)


def limits(k,d,tri,rows):
    # Values inside are checked at both ends, excluded integers at the nearest point.
    Q,G,R=cards(k,d,tri,rows)
    assert 0<=Q<=50000000
    p=len(G)-1
    m=k-p
    den=K*(Q+49900000)
    assert k>=2*d-p and m>=1 and p<=d
    def score(x,s):
        assert 0<=x<=m and 0<=s<=p
        v=100*(Q+400*x+G[s])
        return tuple(v*z for z in exponential(4*x+R[s]))
    low=score(0,0)
    high=score(m,p)
    if tri:
        assert high[1]<low[0]
        base=high
    elif d==2:
        assert low==high
        base=low
    else:
        assert low[1]<high[0]
        base=low
    other=10**60
    excluded=10**60
    for s in range(p+1):
        l,r=(0,min(m,d-1-s)) if s<p else (k-d,m)
        for x in {l,r}:
            pair=score(x,s)
            if pair==base:
                assert (x,s)==((m,p) if tri else (0,0)) or (not tri and (x,s)==(k-d,p))
            else:
                assert pair[0]>base[1],(k,d,s,x,'inside')
                other=min(other,pair[0]-base[1])
        for x in (l-1,r+1):
            if 0<=x<=m:
                pair=score(x,s)
                assert pair[1]<base[0],(k,d,s,x,'outside')
                excluded=min(excluded,base[0]-pair[1])
    return F(other,den),F(excluded,den),show(F(base[0],den),F(base[1],den))


def parameter_report(tri,rows):
    low=[]
    high=[]
    p=2+int(tri)
    for k in range(p+1,251):
        for d in range(p,(k+p-1)//2+1):
            a,b,_=limits(k,d,tri,rows)
            low.append((a,k,d))
            high.append((b,k,d))
    def result(entry):
        x,k,d=entry
        return {'k':k,'d':d,'strictly_larger_than':show(x,x,22)[0]}
    assert min(high)[0]>F(1,10**10)
    return {'table_count':len(high),'outside':result(min(high)),'inside_edges':result(min(low))}


def variable_pairs(k,tri):
    return ([(1,6),(2,3),(4,5)] if tri else [(1,2),(3,4)])+[
        (2*i+1,2*i+2) for i in range(2+int(tri),k)]


def word(k,tri,bits,x):
    out=list(range(1,501))
    for j,(i,v) in enumerate(variable_pairs(k,tri)):
        on=bits[j] if j<len(bits) else j<len(bits)+x
        if on:
            out[i-1],out[v-1]=v,i
    return out


def fixture(k,d,tri,rows):
    def real(t):
        return f'{t//1000}.{t%1000:03d}' if t else '0'
    stamps={}
    windows={i:(i,i) for i in range(1,501)}
    for j,(u,v) in enumerate(variable_pairs(k,tri)):
        windows[u]=windows[v]=u,v
        if j>=3 or not tri:
            stamps[v,u]=400,4
    if tri:
        Q,A,B,a,b=rows[k,d]
        custom={(0,0):(A,a),(1,1):(0,0),(0,1):(B//2,b//2),(1,0):(B-B//2,b-b//2)}
        for bits in itertools.product((0,1),repeat=3):
            w=word(k,True,bits,0)
            for j in range(3):
                uv=w[2*j],w[2*j+1]
                amount=custom[bits[j],bits[(j+1)%3]]
                assert stamps.setdefault(uv,amount)==amount
    else:
        Q=cards(k,d,False,rows)[0]
        J=k-d+2
        for bits in itertools.product((0,1),repeat=2):
            w=word(k,False,bits,0)
            stamps[w[1],w[2]]=(0,0) if all(bits) else (400*J,4*J)
    assert all(x!=y and 0<=s<=100000 and 0<=r<=1000 for (x,y),(s,r) in stamps.items())
    lines=[f'500 1 {BUDGET}']
    lines.extend(real(Q//500+(i<Q%500))+' 0 1 1' for i in range(500))
    for index in (0,1):
        for u in range(1,501):
            lines.append(' '.join(real(stamps.get((u,v),(0,0))[index]) for v in range(1,501)))
    lines.append('0')
    lines.extend(f'{l} {r}' for l,r in windows.values())
    return ('\n'.join(lines)+'\n').encode('ascii')


def physical(k,d,tri,rows):
    raw=fixture(k,d,tri,rows)
    path=BASE/('triangle.in.gz' if tri else 'edge.in.gz')
    if (k,d)==(250,64):
        if not path.exists():
            path.write_bytes(gzip.compress(raw,mtime=0))
        assert gzip.decompress(path.read_bytes())==raw
    with TemporaryDirectory() as tmp:
        z=Path(tmp)/'test.in'
        z.write_bytes(raw)
        g=Instance(z)
    Q,G,R=cards(k,d,tri,rows)
    assert g.n==500 and g.B==BUDGET and g.L==1 and g.Q==Q and not g.edges
    assert all(0<=h<=100000 and (u,v,q)==(0,1,1) for h,u,v,q in g.items)
    assert all(0<=h<=100000 and 0<=e<=1000 for h,e in zip(g.S,g.R))
    assert all(g.R[t*501]==g.S[t*501]==0 for t in range(500))
    for u,v in variable_pairs(k,tri):
        assert g.windows[u-1]==g.windows[v-1]==(u,v)
    p=len(G)-1
    groups=0
    for bits in itertools.product((0,1),repeat=p):
        s=sum(bits)
        for x in range(k-p+1):
            w=word(k,tri,bits,x)
            data=g.judge(' '.join(map(str,w)).encode())
            assert data['valid'] and data['cost']==500
            assert data['quality_milli']==Q+G[s]+400*x and data['risk_milli']==R[s]+4*x
            groups+=1
    a,b,z=limits(k,d,tri,rows)
    return {'k':k,'d':d,'special':p,'radius':k-2*d+p+1,'sha256':sha256(raw).hexdigest(),
            'groups':groups,'Q':Q,'premium_milli':G,'risk_milli':R,'cut':z,
            'reject_gap':show(b,b),'accepted_edge_gap':show(a,a)}


def replay():
    rows=table()
    return {'edge':parameter_report(False,rows),'triangle':parameter_report(True,rows),
            'physical':[physical(k,d,t,rows) for t in (False,True)
                        for k,d in [(250,64),(250,3),(4,3) if t else (3,2)]]}


if __name__=='__main__':
    print(json.dumps(replay(),indent=2))
