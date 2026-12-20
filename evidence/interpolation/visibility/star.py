"""A high-state family determined completely by one signed sum. No solver."""
from pathlib import Path
from decimal import Decimal as D, localcontext
from hashlib import sha256
import gzip
import json
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/'given-routes'))
from given_routes import Graph
from native_input import native_bytes

GAIN=50000*10000


def budget(k):
    # 0.002496 = 39 / 15625.
    d=39*(2*k-3)
    return (GAIN*31250+d//2)//d


def build(k):
    n=2*k
    lines=[f'{n} 1 {budget(k)}']
    q=200000-250*(2*k-3)
    for i in range(n):
        x=max(0,min(100000,q-i*100000))
        lines.append(f'{x//1000}.{x%1000:03d} {50000 if i==0 else 0} {10000 if i==1 else 1} 1')
    S=[['0']*n for _ in range(n)]
    R=[['0']*n for _ in range(n)]
    loss=250*(2*k-3)
    S[0][1]=f'{min(loss,100000)//1000}.{min(loss,100000)%1000:03d}'
    if loss>100000:
        # The outgoing edge from the negative block depends only on its own bit.
        for j in (2,3):
            S[1][j]=f'{(loss-100000)//1000}.{(loss-100000)%1000:03d}'
    for i in range(2,n,2):
        S[i+1][i]='0.5'
        R[i+1][i]='1'
        for j in (i-2,i-1): R[j][i+1]='0.248'
    for row in S+R: lines.append(' '.join(row))
    lines.append('0')
    for i in range(n): lines.append(f'{i//2*2+1} {i//2*2+2}')
    return ('\n'.join(lines)+'\n').encode('ascii')


def word(k,m):
    return tuple(1+(i^((m>>(i//2))&1)) for i in range(2*k))


def run():
    rows=[]
    minimum_difference=D(100)
    for k in range(3,251):
        n=2*k
        B=budget(k)
        P=D(GAIN)/B
        old_fee=n+9999+50000*(n+9999)
        assert old_fee<=B<=10**15 and P>0
        assert abs(P-D('.002496')*(k-D('1.5')))<D('0.0000000005')
        Q=200000-250*(2*k-3)
        base=D(100)*200000/(Q+100000*(n-1))*(-D(old_fee)/B).exp()
        readings={}
        for leader in (0,1):
            for t in range(k):
                h=200000+500*t-leader*(2*k-3)*250
                C=old_fee-leader*GAIN
                E=t*1248
                p=D(100)*h/(Q+100000*(n-1))*(-D(C)/B-D(E)/500000).exp()
                readings[leader,t]=(p,h,C,E)
        whole=readings[1,k-1][0]
        single=readings[0,1][0]
        rest=max(p for (l,t),(p,*_) in readings.items() if (l,t) not in [(1,k-1),(0,0),(0,1)])
        diff=min(whole-single,single-base,base-rest)
        minimum_difference=min(minimum_difference,diff)
        assert diff>D('0.00000001')
        r=dict(k=k,base=str(base),full=str(whole),next=str(single),rest=str(rest))
        if k in (3,4,5,8,16,125,200,201,202,249,250):
            data=build(k)
            assert native_bytes(data,word(k,0))[0]==data
            g=Graph.parse(data)
            masks=range(1<<k) if k<=8 else [((1<<t)-1)*2+l for t in range(k) for l in (0,1)]
            for m in masks:
                p,h,c,e=readings[m&1,(m>>1).bit_count()]
                f=g.judge(word(k,m))
                assert f.legal and (g.Q+f.G,f.C,f.R)==(h,c,e)
                assert abs(f.score-p)<D('1e-51')
            r.update(sha256=sha256(data).hexdigest(),replays=len(masks))
            if k==250:
                (HERE/'star.in.gz').write_bytes(gzip.compress(data,mtime=0))
        rows.append(r)
    print('Minimum separation',minimum_difference)
    print(rows[-1])
    (HERE/'star.json').write_bytes((json.dumps(rows,indent=2)+'\n').encode())


if __name__=='__main__':
    with localcontext() as ctx:
        ctx.prec=60
        run()
