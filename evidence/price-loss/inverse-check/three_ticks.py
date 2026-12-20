"""One static instance with three five-word menus. Does not handle other inputs."""
from hashlib import sha256
from pathlib import Path
from itertools import combinations
import gzip
import json
import sys

from enclosure import F,interval,score,difference

HERE=Path(__file__).resolve().parent
EVIDENCE=HERE.parents[1]
sys.path.insert(0,str(EVIDENCE/'given-routes'))
from given_routes import Graph
from native_input import native_bytes

PRICE=3407564689819
Q=7787129
RX=171467
BACKGROUND=('L','E','V','W')
MIDDLE=('M0','M1','M2')
RECEIVERS=486
TARGET={
    'L':(35628,0),'E':(49900000,499000),
    'V':(13434842,499000),'W':(13477266,0),
    'M0':(17170084,RX),'M1':(17170085,RX),'M2':(17170086,RX)
}


def words():
    # 487..498 are the identical ordinary senders, 499 has a slightly smaller
    # output, and 500 pays the high input price. A pair (k,m) inserts m
    # receivers immediately after the first k senders of that particular row.
    A=tuple(range(487,499))
    Y,K=499,500
    fixed={
        'L':((K,Y)+A,1,0,[(0,486)]),
        'E':(A[::-1]+(Y,K),5,1,[(14,486)]),
        'V':((K,A[-1],Y)+A[:-1][::-1],7,2,[(0,486)]),
        'W':(A[:-1]+(Y,A[-1],K),11,3,[(14,486)]),
        'M0':((Y,)+A[:5]+(K,)+A[5:],13,4,[(0,182),(7,95),(8,209)]),
        'M1':(A[:4]+(K,A[4],Y)+A[5:],17,5,[(0,181),(7,101),(8,204)]),
        'M2':(A[:11]+(K,A[11],Y),19,6,[(3,83),(4,356),(14,47)])
    }
    out={}
    for key,(senders,step,start,groups) in fixed.items():
        receivers=iter(1+((start+j*step)%486) for j in range(486))
        row=[]
        sizes=dict(groups)
        for i in range(15):
            if i:
                row.append(senders[i-1])
            for _ in range(sizes.get(i,0)):
                row.append(next(receivers))
        assert sorted(row)==list(range(1,501))
        out[key]=tuple(row)
    return out


def literal(milli):
    return str(milli//1000) if milli%1000==0 else f'{milli//1000}.{milli%1000:03d}'


def build(W):
    s,r={},{}
    edges={k:tuple(zip(w,w[1:])) for k,w in W.items()}
    private={k:[(x,y) for x,y in pairs if max(x,y)<=RECEIVERS] for k,pairs in edges.items()}
    assert all(not set(private[i]).intersection(private[j]) for i,j in combinations(W,2))
    for e in edges['E']:
        s[e],r[e]=100000,1000
    for e in edges['V']:
        r[e]=1000
    for k in W:
        for M,cap,goal in ((s,100000,TARGET[k][0]),(r,1000,TARGET[k][1])):
            left=goal-sum(M.get(e,0) for e in edges[k])
            assert left>=0
            for e in private[k]:
                if not left:
                    break
                assert e not in M
                M[e]=min(cap,left)
                left-=M[e]
            assert left==0
    lines=[f'500 1 {PRICE}']
    labels=range(1,501)
    for x in labels:
        o=0 if x<=486 else 49806 if x==499 else 50000
        p=1 if 487<=x<=499 else 10000
        lines.append(f'{literal(Q//500+(x<=Q%500))} {o} {p} 1')
    for M in [s,r]:
        for x in labels:
            lines.append(' '.join(literal(M.get((x,y),0)) for y in labels))
    lines+=['0']+['1 500']*500
    return ('\n'.join(lines)+'\n').encode('ascii')


def verify(raw,W):
    assert native_bytes(raw,W['E'])==(raw,(0,0))
    graph=Graph.parse(raw)
    assert graph.Q==Q and graph.B==PRICE and not graph.edges
    rows={}
    data={}
    for k,w in W.items():
        report=graph.judge(w)
        assert report.legal and (report.G,report.R)==TARGET[k]
        cost=quality=error=0
        length=1
        prev=0
        for x in w:
            cost+=graph.p[x]*length+graph.O[x]
            length+=graph.O[x]
            quality+=graph.G[prev][x]
            error+=graph.R[prev][x]
            prev=x
        assert (cost,quality,error)==(report.C,report.G,report.R)
        value=score(Q+quality,Q+49900000,cost,PRICE,error)
        observed=F(report.score)
        assert value[0]<=observed<=value[1]
        rows[k]=dict(G_milli=quality,R_milli=error,cost=cost,points=interval(value),
                     sha256=sha256((' '.join(map(str,w))+'\n').encode('ascii')).hexdigest())
        data[k]=(quality,cost,error,value)
    assert data['E'][1]==PRICE
    assert all(data[k][3][1]<data['E'][3][0] for k in ('L','V','W'))
    cert={}
    x=F(RX,499000)
    for k in MIDDLE:
        gain,cost,risk,value=data[k]
        d=gain-((1-x)*data['L'][0]+x*data['E'][0])
        if d<0:
            y=-d/(data['E'][0]-data['V'][0])
            shares={'L':1-x,'E':x-y,'V':y}
        else:
            y=d/(data['W'][0]-data['L'][0])
            shares={'L':1-x-y,'E':x,'W':y}
        assert min(shares.values())>0 and sum(shares.values())==1
        mix=[sum(weight*data[j][index] for j,weight in shares.items()) for index in range(3)]
        assert mix[0]==gain and mix[2]==risk and mix[1]<cost
        loss=difference(value,data['E'][3])
        assert loss[0]>F('8.213927')
        cert[k]=dict(weights={j:str(wt) for j,wt in shares.items()},
                     cost_slack=str(cost-mix[1]),loss=interval(loss))
    return dict(input_sha=sha256(raw).hexdigest(),Q_milli=Q,rows=rows,certificates=cert)


if __name__=='__main__':
    W=words()
    raw=build(W)
    table=verify(raw,W)
    print(json.dumps(table,indent=2))
    assert gzip.decompress((HERE/'menu.in.gz').read_bytes())==raw
    assert (HERE/'menu.json').read_bytes()==(json.dumps(table,indent=2)+'\n').encode('ascii')
    assert (HERE/'menu-words.tsv').read_bytes()==''.join(k+'\t'+' '.join(map(str,w))+'\n' for k,w in W.items()).encode('ascii')
