"""Sharp asymmetric visibility examples. The only inputs are the displayed constants."""
from fractions import Fraction as F
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import gzip
import json
import sys
from math import comb

BASE=Path(__file__).resolve().parent
E=BASE.parent.parent
sys.path.insert(0,str(E/'price-loss'))
from bounds import nexp,scale,show,diff
JUDGE=E/'structural-discovery'/'scripts'
assert sha256((JUDGE/'judge.py').read_bytes()).hexdigest()=='90d7a1f7b57c88c4ea7b7c8137cc6abfa48af41fc3c382b3a81d90dafaff98d3'
sys.path.insert(0,str(JUDGE))
from judge import Instance

N=500
EXAMPLES=((250,63,63,125),(250,109,4,139),(250,4,109,139),(250,2,1,2),
          (250,249,1,2),(250,1,249,2),(250,1,1,250),(5,3,2,2),(2,1,1,2))


def parameters(k,d0,d1,r):
    assert min(d0,d1)>=1 and 2<=r<=k-d0-d1+2 and k<=250
    m=r+d0+d1-3
    a=m+1-d0
    c=d1-1
    p=max(a,m-c)
    b=max(d0,d1)-1
    h=5*b+(1 if d1>=d0 else -1)
    q=50000000-400*a-40*h
    assert 0<a<=m and 0<=c<m and 0<p<=249 and m+1<=k
    assert a+b>=m and p>=a and a+b-p==c
    assert a-c+1==r and (m-a+1,c+1)==(d0,d1)
    assert 49800000<=q<=50000000 and q%2==0
    return m,a,c,p,b,h,q


def shape(h,z):
    s=F(10*z-h,1250000)
    if s>=0:
        return scale(1+s,nexp(s))
    u,v=nexp(-s)
    return (1+s)/v,(1+s)/u


def all_sizes():
    margins={}
    total=0
    for d0 in range(1,250):
        for d1 in range(1,251-d0):
            # Additional inactive bits cannot change d0,d1 or the radius.
            for k in range(d0+d1,251):
                r=k-d0-d1+2
                m,a,c,p,b,h,q=parameters(k,d0,d1,r)
                total+=251-k
                if h in margins:
                    continue
                side=0 if d1>=d0 else b
                end=shape(h,side)
                if b:
                    assert end[1]<shape(h,b-side)[0]
                outside=max(shape(h,-1)[1],shape(h,b+1)[1])
                assert end[0]>outside
                margins[h]=(end[0]-outside)
    # 1+0.000008(a+h/10) < 1.003. The normalization factor exceeds 50.
    assert 50*nexp(F('1.003'))[0]>18
    gap=18*min(margins.values())
    assert gap>F(460,10**12)
    assert total==comb(252,4)
    return {'all_parameter_tuples':total,'distinct_center_shifts':len(margins),
            'gap_to_every_bad_word_more_than':show(gap,gap,19)[0]}


def render(k,d0,d1,r):
    m,a,c,p,b,h,q=parameters(k,d0,d1,r)
    def milli(u):
        return f'{u//1000}.{u%1000:03d}' if u else '0'
    lines=['500 1 500']
    for i in range(1,501):
        val=100000 if i<=498 else (q-49800000)//2
        lines.append(milli(val)+' 0 1 1')
    for scale in (400,4):
        for v in range(1,501):
            row=['0']*500
            if v%2==0 and v<=2*(m+1):
                row[v-2]=milli(scale*(p if v==2*(m+1) else 1))
            lines.append(' '.join(row))
    lines.append('0')
    for i in range(1,501):
        j=(i+1)//2
        lines.append(f'{2*j-1} {2*j}' if j<=k else f'{i} {i}')
    return ('\n'.join(lines)+'\n').encode()


def audit(values):
    raw=render(*values)
    k,d0,d1,r=values
    m,a,c,p,b,h,q=parameters(*values)
    with TemporaryDirectory() as folder:
        path=Path(folder)/'given.in'
        path.write_bytes(raw)
        g=Instance(path)
    assert g.n==500 and g.B==500 and g.L==1 and g.Q==q and not g.edges
    assert all(0<=v<=100000 and o==0 and x==y==1 for v,o,x,y in g.items)
    assert all(0<=e<=1000 and v==100*e for e,v in zip(g.R,g.S,strict=True))
    assert sum(e>0 for e in g.R)==m+1
    valid=[]
    for y in range(2):
        accepted=[]
        for x in range(m+1):
            z=x+p*y-a
            perm=list(range(1,501))
            active=list(range(x))+([m] if y else [])+list(range(m+1,k))*int(y==0)
            for j in active:
                perm[2*j],perm[2*j+1]=perm[2*j+1],perm[2*j]
            report=g.judge(' '.join(map(str,perm)).encode())
            assert report['valid'] and report['cost']==500
            assert report['quality_milli']==q+400*(x+p*y)
            assert report['risk_milli']==4*(x+p*y)
            assert (0<=z<=b)==(x<=c if y else x>=a)
            if 0<=z<=b:
                accepted.append(x)
        valid.append([min(accepted),max(accepted)])
    assert valid==[[a,m],[0,c]]
    return {'parameters':values,'words':2**k,'uncompressed_sha256':sha256(raw).hexdigest(),
            'slices':valid,'distance':1+valid[0][0]-valid[1][1]}


if __name__=='__main__':
    print(json.dumps({'domain':all_sizes(),'examples':[audit(v) for v in EXAMPLES]},indent=2))
