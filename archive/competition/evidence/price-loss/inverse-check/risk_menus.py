"""Static certificates in risks.tsv. Each menu consists only of L, E and M."""
from hashlib import sha256
from pathlib import Path
import csv
import gzip
import sys

from enclosure import F,score,difference,interval

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/'given-routes'))
from given_routes import Graph
from native_input import native_bytes
LABELS=range(1,501)


def plans():
    with (HERE/'risks.tsv').open(encoding='ascii') as f:
        values=[tuple(map(int,r.values())) for r in csv.DictReader(f,delimiter='\t')]
    assert [r[0] for r in values]==list(range(171419,171516))
    return values


def placements(row):
    _,_,_,N,delta,p,y,py,J,x=row
    # Each receiver is assigned one (number of previous senders, price discount)
    # pair. The first 486-x receivers precede all senders.
    assert 0<py<=p<=30 and 1<=J<=13 and 175<=x<=485 and 5<=delta<=180
    pairs=[(0,p-py)]+[(0,0)]*(485-x)
    k,r=divmod(y-J,py)
    after=[(k,py-r)]
    if r:
        after.append((k+1,r))
    rest=x-len(after)
    q,v=divmod(N-J-sum(i for i,t in after),rest)
    after.extend([(q,0)]*(rest-v)+[(q+1,0)]*v)
    assert len(after)==x and all(1<=i<=14 for i,t in after)
    pairs.extend(sorted(after))
    assert len(pairs)==486 and sum(i for i,t in pairs)==N-J
    assert sum(i*t for i,t in pairs)==y-J and sum(t for i,t in pairs if i)==py
    assert sum(t for i,t in pairs)==p
    normal=tuple(range(487,499))
    price={i:1 for i in normal+(499,)}
    price[500]=10000
    low=tuple(range(1,487))+(500,499)+normal
    send=(499,)+normal[:J-1]+(500,)+normal[J-1:]
    m=[]
    left=0
    for j,(gap,d) in enumerate(pairs):
        z=1+(5*j)%486
        m.extend(send[left:gap])
        m.append(z)
        price[z]=10000-d
        left=gap
    m.extend(send[left:])
    words=(low,low[::-1],tuple(m))
    assert all(sorted(w)==list(LABELS) for w in words)
    return price,words


def fmt(v):
    return str(v//1000) if v%1000==0 else f'{v//1000}.{v%1000:03d}'


def material(row,fixed_mid_gain=None):
    a,U,A,N,delta,p,y,py,J,x=row
    Q=U-49900000
    price,W=placements(row)
    cheap=10120013-13*delta-p
    B=3408509470013-4870001*delta-700001*p+delta*p
    C=cheap+500000000*N-50000*y-10000*delta*(x+1)+delta*py
    L=49900000-A
    M=L+(a*A)//499000 if fixed_mid_gain is None else fixed_mid_gain
    target=((L,0,cheap),(49900000,499000,B),(M,a,C))
    arc=[list(zip(w,w[1:])) for w in W]
    assert not set(arc[0])&set(arc[1])
    matrix=[]
    for j,cap in enumerate([100000,1000]):
        vals={e:cap for e in arc[1]}
        for idx in (0,2):
            remaining=target[idx][j]-sum(vals.get(e,0) for e in arc[idx])
            assert remaining>=0
            for e in arc[idx]:
                if max(e)>486:
                    continue
                assert e not in vals
                vals[e]=min(cap,remaining)
                remaining-=vals[e]
                if not remaining:
                    break
            assert remaining==0
        # Explicitly emit all matrix entries including the zero diagonal.
        work=[['0']*500 for _ in LABELS]
        for (i,k),v in vals.items():
            assert i!=k and 0<=v<=cap
            work[i-1][k-1]=fmt(v)
        matrix+=[' '.join(s) for s in work]
    jobs=[]
    for i in LABELS:
        out=0 if i<=486 else 50000-delta if i==499 else 50000
        jobs.append(f'{fmt(Q//500+(i<=Q%500))} {out} {price[i]} 1')
    lines=[f'500 1 {B}']+jobs+matrix+['0']+['1 500']*500
    raw=('\n'.join(lines)+'\n').encode('ascii')
    return raw,W,target


def verify(row):
    a,U,A,*_=row
    raw,W,target=material(row)
    assert native_bytes(raw,W[1])==(raw,(0,0))
    graph=Graph.parse(raw)
    assert graph.Q+49900000==U and graph.L==1 and not graph.edges
    points=[]
    for w,expected in zip(W,target):
        reading=graph.judge(w)
        assert reading.legal and (reading.G,reading.R,reading.C)==expected
        g,c,r=graph.Q,0,0
        total=1
        last=0
        for i in w:
            c+=total*graph.p[i]+graph.O[i]
            total+=graph.O[i]
            g+=graph.G[last][i]
            r+=graph.R[last][i]
            last=i
        assert (g-graph.Q,r,c)==expected
        points.append(score(g,U,c,graph.B,r))
    (g0,_,c0),(g1,_,c1),(g,r,c)=target
    slack_g=(g1-g0)*r-499000*(g-g0)
    slack_c=499000*(c-c0)-r*(c1-c0)
    assert r==a and slack_g>=0 and slack_c>0
    loss=difference(points[2],(max(points[0][0],points[1][0]),max(points[0][1],points[1][1])))
    assert loss[0]>F('8.213927')
    tag=sha256(raw).hexdigest()
    combined=sha256(''.join(' '.join(map(str,w))+'\n' for w in W).encode('ascii')).hexdigest()
    return [a,tag,combined,g,c,slack_g,slack_c,*interval(loss)]


if __name__=='__main__':
    data=plans()
    rows=[verify(row) for row in data]
    header='risk_milli input_sha256 words_sha256 gain_milli fee gap_gain_numerator gap_fee_numerator loss_low loss_high'.split()
    content='\t'.join(header)+'\n'+''.join('\t'.join(map(str,row))+'\n' for row in rows)
    print(len(rows),min(r[-2] for r in rows),min(r[6] for r in rows))
    print('extremes',rows[0],rows[-1])
    assert (HERE/'risk-results.tsv').read_bytes()==content.encode('ascii')
    for spec in [data[0],data[-1]]:
        raw,words,_=material(spec)
        assert gzip.decompress((HERE/f'risk-{spec[0]}.in.gz').read_bytes())==raw
        tab=''.join(' '.join(map(str,w))+'\n' for w in words)
        assert (HERE/f'risk-{spec[0]}.txt').read_bytes()==tab.encode('ascii')
