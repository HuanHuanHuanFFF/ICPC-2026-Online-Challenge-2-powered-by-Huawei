"""Bounded one-step certificate for the specified n=463 self-generated graph."""
import sys
import subprocess
from pathlib import Path
from hashlib import sha256
import json
from decimal import Decimal as D, localcontext
from math import comb
from fractions import Fraction as F
from tempfile import TemporaryDirectory
from shutil import which

HERE=Path(__file__).resolve().parent
E=HERE.parents[1]
sys.path.insert(0,str(E/'given-routes'))
from given_routes import Graph,panels
from route_sources import verified

fingerprints=[
    '9ec75dd5c1b162c5349561c7139773375a29cfeA67492364262201ffa2925bb0'.lower(),
    'a563962cf62bde1aced264b38ce3b41f711c13e3d7433cb05b68807ab342c3fb',
    'faa453451a6e6d43bd3050aaff2bbf3508917de5f09c5f370ac523ebb4d133a6']
n=463
names=['swap','cycle3','cycle4','two_pairs','segments','four_cuts']
sizes=[comb(n,2),2*comb(n,3),6*comb(n,4),3*comb(n,4),comb(n+1,3),comb(n+1,4)]


def graph():
    p=E.parent/'build'/'given-routes'/'native'/'dev-chain-braid-02.in'
    if not p.exists():
        next(c for c in panels('dev',native=True) if c.name=='dev-chain-braid-02')
    return Graph.parse(verified(p.read_bytes(),fingerprints[2]))


def words():
    d=E/'window-rigidity'/'other-words'/'worked'
    return [tuple(map(int,verified((d/(label+'.txt')).read_bytes(),tag).split()))
            for label,tag in zip('AB',fingerprints)]


def data(g,ends):
    yield (g.n,g.L,g.B)
    for v in range(1,n+1):
        yield g.quality[v],g.O[v],g.p[v],g.q[v]
    for mat in (g.G,g.R):
        for row in mat[1:]: yield row[1:]
    yield (len(g.edges),)
    yield from g.edges
    yield from g.windows[1:]
    yield from ends


def recompute(a,b,kind,code):
    d=list(a)
    if kind=='four_cuts':
        i,j,k,l=code
        d[i:l]=a[k:l]+a[j:k]+a[i:j]
    elif kind=='segments':
        i,j,k=code
        d[i:k]=a[j:k]+a[i:j]
    elif kind=='two_pairs':
        i,j,k,l=code
        d[i],d[j],d[k],d[l]=a[j],a[i],a[l],a[k]
    else:
        for i,j in zip(code,code[1:]+code[:1]): d[j]=a[i]
    return d


def compare(H,C,R,h,c,r,B):
    # Atanh series enclosure for log(H/h). Absolute tail bounded rationally.
    u=F(H-h,H+h)
    v=abs(u)
    assert v<1
    s=2*sum(u**(2*i+1)/(2*i+1) for i in range(7))
    error=2*v**15/(15*(1-v*v))
    gain=s-F(C-c,B)-F(R-r,500000)
    return gain-error,gain+error


def check(raw,g,ends):
    entries={}
    for line in raw.splitlines():
        what,*parts=line.split()
        nums=list(map(int,parts))
        if what=='G':
            ep,k,tight,structure,legal,tang=nums
            label='AB'[ep]+'-'+names[k]+('-restricted' if tight else '')
            entries[label]=dict(ep=ep,kind=names[k],total=sizes[k],structure=structure,legal=legal,
                                nonnegative_tangent=tang,selected=[])
        else:
            assert what=='T'
            entries[label]['selected'].append(nums)
    assert len(entries)==24
    anchor=g.judge(ends[0])
    assert anchor.legal and g.judge(ends[1]).score>anchor.score
    h0,c0,r0=g.Q+anchor.G,anchor.C,anchor.R
    stats={}
    for label,entry in entries.items():
        ep,kind=entry['ep'],entry['kind']
        a,b=ends[ep],ends[1-ep]
        checked=[]
        tangent=[]
        for row in entry.pop('selected'):
            H,C,R,*code=row
            word=recompute(a,b,kind,code)
            gpos={v:i for i,v in enumerate(word,1)}
            check=g.judge(word)
            assert check.legal and (H,C,R)==(g.Q+check.G,check.C,check.R)
            if 'restricted' in label:
                other={v:i for i,v in enumerate(b,1)}
                assert all(min(i,other[v])<=gpos[v]<=max(i,other[v]) for i,v in enumerate(a,1))
                for i,u in enumerate(a[:-1]):
                    assert all(other[u]>other[v] or gpos[u]<gpos[v] for v in a[i+1:])
            # Direct token reading, independent of g.judge's suffix decomposition.
            total=0
            length=g.L
            for u in word:
                total+=g.p[u]*length+g.O[u]*g.q[u]
                length+=g.O[u]
            assert total==C
            tangent.append(F(H-h0,h0)-F(C-c0,g.B)-F(R-r0,500000))
            checked.append((check.score,H,C,R,code))
        assert len(checked)==min(entry['legal'],33)
        assert tangent==sorted(tangent,reverse=True)
        if checked:
            top,H,C,R,code=max(checked)
            lo,hi=compare(H,C,R,h0,c0,r0,g.B)
            if entry['legal']>len(checked): assert tangent[-1]<lo
            for value,h,c,r,_ in checked:
                if (h,c,r)!=(H,C,R):
                    assert compare(H,C,R,h,c,r,g.B)[0]>0
            assert lo>0 or hi<0 or (H,C,R)==(h0,c0,r0)
            entry.update(highest=str(top),difference=str(top-anchor.score),
                         log_lower=str(lo),log_upper=str(hi),last_tangent=str(tangent[-1]),
                         code=code,H=H,C=C,R=R)
        stats[label]=entry
    return stats


def main():
    g=graph()
    ends=words()
    payload=('\n'.join(' '.join(map(str,line)) for line in data(g,ends))+'\n').encode()
    with TemporaryDirectory() as d:
        exe=Path(d)/'physical.exe'
        subprocess.run([which('g++'),'-O3','-std=c++17',str(HERE/'endpoints.cpp'),'-o',str(exe)],check=True)
        raw=subprocess.run([str(exe)],input=payload,capture_output=True,check=True).stdout.decode().replace('\r\n','\n')
    stats=check(raw,g,ends)
    for label,e in stats.items():print(label,e['legal'],e.get('difference','-')[:17],e.get('code'))
    (HERE/'observed.json').write_bytes((json.dumps(dict(entries=stats,raw_sha=sha256(raw.encode()).hexdigest()),
                                                        indent=2)+'\n').encode())


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=60
        main()
