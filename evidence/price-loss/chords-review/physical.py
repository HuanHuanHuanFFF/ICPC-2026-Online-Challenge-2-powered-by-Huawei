"""Read fixed 8+242 words and verify local inequalities on their entire two-chain grid.
No constructor, judge, pricing implementation or search program is imported.
"""
import gzip, re
from hashlib import sha256
from math import comb
from functools import lru_cache
from enclosures import HERE,F,neg,T0,interval,decimal,save,json
from receipts import GOAL

INPUT=HERE.parent/'chords'
HIGH=49900000
LEFT='Y'*242+'X'*8
RIGHT='X'*8+'Y'*242
SHAPES={
    'token':'Y'*156+'X'*8+'Y'*86,
    'tight':'Y'*156+'X'*8+'Y'*86,
    'one':'Y'*155+'XY'+'X'*7+'Y'*86,
    'double':'Y'*155+'XY'+'X'*7+'Y'*86,
    'extreme':'Y'*24+'X'*3+'Y'*217+'X'*2+'Y'+'X'*3,
}


@lru_cache(None)
def milli(s):
    assert re.fullmatch(rb'[0-9]{1,3}(?:\.[0-9]{1,3})?',s)
    a,_,b=s.partition(b'.')
    return 1000*int(a)+int(b.ljust(3,b'0'))


class Fixed:
    def __init__(self,name):
        raw=gzip.decompress((INPUT/(name+'.in.gz')).read_bytes())
        self.sha=sha256(raw).hexdigest()
        words=iter(raw.split())
        def val(a,b):
            v=next(words)
            assert v.isdigit() and a<=int(v)<=b
            return int(v)
        self.n=val(500,500)
        self.l=val(1,200000)
        self.b=val(1,10**15)
        self.jobs=[(0,0,0,0)]
        for _ in range(500):
            self.jobs.append((milli(next(words)),val(0,50000),val(1,10000),val(1,10000)))
        self.Q=sum(row[0] for row in self.jobs)
        assert self.Q==7828362 and all(0<=q<=100000 for q,_,_,_ in self.jobs)
        def mat(cap):
            table=[[0]*501]
            for j in range(1,501):
                v=[0]+[milli(next(words)) for _ in range(500)]
                assert not v[j] and max(v)<=cap
                table.append(v)
            return table
        self.G,self.R=mat(100000),mat(1000)
        self.X=tuple(range(2,17,2))
        self.Y=tuple(range(18,501,2))
        self.H=tuple(range(1,501,2))
        self.edges=[(val(1,500),val(1,500)) for _ in range(val(248,248))]
        assert set(self.edges)=={(u,v) for chain in (self.X,self.Y) for u,v in zip(chain,chain[1:])}
        self.windows=[None]+[(val(1,500),val(1,500)) for _ in range(500)]
        assert all(self.windows[i]==((i,i) if i%2 else (1,500)) for i in range(1,501))
        assert next(words,None) is None

    def direct(self,shape):
        x,y=iter(self.X),iter(self.Y)
        route=[]
        for u,j in zip(self.H,shape,strict=True):
            route.extend((u,next(x if j=='X' else y)))
        pos={u:i for i,u in enumerate(route,1)}
        assert sorted(route)==list(range(1,501))
        assert all(self.windows[u][0]<=i<=self.windows[u][1] for u,i in pos.items())
        assert all(pos[u]<pos[v] for u,v in self.edges)
        tokens=self.l
        cost=gain=risk=prev=0
        for j in route:
            _,o,p,q=self.jobs[j]
            cost+=tokens*p+o*q
            tokens+=o
            gain+=self.G[prev][j]
            risk+=self.R[prev][j]
            prev=j
        assert cost<=self.b
        return (cost,gain,risk),route

    def pending(self,i,j):
        # Remaining price after i X and j Y slots, before the next anchor.
        future=self.X[i:]+self.Y[j:]+self.H[i+j:]
        return sum(self.jobs[t][2] for t in future)

    def transition(self,i,j,a,b):
        # Pay each emitted quantity against all future input prices. This
        # is independent of the comparison through adjacent exchanges.
        t=i+j
        anchor=self.H[t]
        task=self.X[i] if a==i+1 else self.Y[j]
        after=self.pending(a,b)
        _,out,pin,pout=self.jobs[task]
        _,z,p,q=self.jobs[anchor]
        fee=self.l*(pin+p)+z*(q+pin+after)+out*(pout+after)
        nxt=self.H[t+1] if t<249 else 0
        gain=self.G[anchor][task]+self.G[task][nxt]
        risk=self.R[anchor][task]+self.R[task][nxt]
        return fee,gain,risk

    def table(self):
        out={}
        for i in range(9):
            for j in range(243):
                dest=[(u,v) for u,v in ((i+1,j),(i,j+1)) if u<=8 and v<=242]
                out[i,j]={w:self.transition(i,j,*w) for w in dest}
        return out

    def score(self,bill):
        c,g,r=bill
        f=neg(F(c,self.b)+F(r,500000))
        return tuple(100*(self.Q+g)*v/(self.Q+HIGH) for v in f)


def marked(table,word):
    i=j=0
    c=g=r=0
    for letter in word:
        x,y=i+(letter=='X'),j+(letter=='Y')
        z=table[i,j][x,y]
        c+=z[0];g+=z[1];r+=z[2]
        i,j=x,y
    assert (i,j)==(8,242)
    return c,g,r


def labels(table,delta):
    # Fixed-grid integer certificates. A,B are lower labels for price slack
    # and risk slack. C is an upper label for total cost. Counts refer only
    # to edges attaining the respective equalities.
    phi={(8,242):(0,0,0,1,1,1,1)}
    for v in sorted(table,reverse=True):
        if not table[v]: continue
        candidates={}
        for w,(c,g,r) in table[v].items():
            a,b,k,*_=phi[w]
            candidates[w]=(a+HIGH*c-delta*g,b+100*r-g,k+c)
        u=min(t[0] for t in candidates.values())
        y=min(t[1] for t in candidates.values())
        z=max(t[2] for t in candidates.values())
        counts=[sum(phi[w][3+i] for w in candidates if candidates[w][i]==goal)
                for i,goal in enumerate((u,y,z))]
        phi[v]=(u,y,z,*counts,sum(phi[w][6] for w in candidates))
    return phi


def verify_labels(table,delta,phi,base,cap):
    assert phi[8,242]==(0,0,0,1,1,1,1)
    lengths=0
    for source,entries in table.items():
        if not entries: continue
        A,B,C,U,V,W,N=phi[source]
        u=v=w=k=0
        for dest,(cost,gain,risk) in entries.items():
            a,b,c,x,y,z,n=phi[dest]
            dC=HIGH*cost-delta*gain+a-A
            dR=100*risk-gain+b-B
            dU=C-c-cost
            assert min(dC,dR,dU)>=0
            if dC==0: u+=x
            if dR==0: v+=y
            if dU==0: w+=z
            k+=n
            lengths+=1
        assert (u,v,w,k)==(U,V,W,N)
    assert lengths==8*243+9*242
    a,b,c,x,y,z,n=phi[0,0]
    assert a==HIGH*base and b==0 and c==cap
    assert x==2 and z==1 and n==comb(250,8)


def verify_swaps(g,table):
    # All 1936 adjacent diamonds use the actual nonzero anchor output.
    num=0; minimal=None
    for i in range(8):
        for j in range(242):
            _,xo,xp,_=g.jobs[g.X[i]]
            _,yo,yp,_=g.jobs[g.Y[j]]
            _,ho,hp,_=g.jobs[g.H[i+j+1]]
            fee=xo*(yp+hp)+ho*(yp-xp)-yo*(xp+hp)
            left=table[i,j][i+1,j][0]+table[i+1,j][i+1,j+1][0]
            right=table[i,j][i,j+1][0]+table[i,j+1][i+1,j+1][0]
            assert left-right==fee and fee>0
            num+=int(ho!=0)
            minimal=fee if minimal is None else min(fee,minimal)
    return num,minimal


def old_classes(g,name,delta,base):
    # L and U have no optional choices after a split. Every interior (x,y)
    # class is represented by the path using exactly its mandatory cells.
    candidates=[]
    margin=None
    total=0
    for a in range(8):
        for b in range(242):
            word='X'*a+'Y'*(242-b)+'X'*(8-a)+'Y'*b
            bill,_=g.direct(word)
            cost,gain,risk=bill
            assert gain==100*risk
            assert risk==2000*(a+b)-1000*(b>0)+(473 if name=='token' else 467)*(b==86)
            total+=comb(248-a-b,7-a)
            if a+b:
                slack=(cost-base)*499000-risk*delta
                margin=slack if margin is None else min(slack,margin)
            candidates.append((word,g.score(bill)))
    assert total+1==comb(250,8)
    candidates.append((RIGHT,g.score(g.direct(RIGHT)[0])))
    prize=next(interval for word,interval in candidates if word==SHAPES[name])
    other=max(pair[1] for word,pair in candidates if word!=SHAPES[name])
    assert prize[0]>other
    return dict(verified=len(candidates),minimum_slack=margin,other_behind=decimal(prize[0]-other))


def check(name):
    g=Fixed(name)
    ledger=g.table()
    anchor,minimum=verify_swaps(g,ledger)
    records=[]
    pts=[]
    pairs=set()
    for role,shape in [('L',LEFT),('U',RIGHT),('middle',SHAPES[name])]:
        bill,word=g.direct(shape)
        assert marked(ledger,shape)==bill
        points=g.score(bill)
        pts.append(points)
        records.append(dict(role=role,cost=bill[0],reward_milli=bill[1],
                            risk_milli=bill[2],points=interval(*points)))
        pairs.update(zip(word,word[1:]))
    assert pts[2][0]>max(pts[0][1],pts[1][1])
    assert records[0]['reward_milli']==records[0]['risk_milli']==0
    assert (records[1]['reward_milli'],records[1]['risk_milli'])==(HIGH,499000)
    low,cap=(r['cost'] for r in records[:2])
    delta=cap-low
    assert F(low,delta)>=T0
    cuts=labels(ledger,delta)
    verify_labels(ledger,delta,cuts,low,cap)
    gap=interval(pts[2][0]-max(pts[0][1],pts[1][1]),pts[2][1]-max(pts[0][0],pts[1][0]))
    result=dict(sha=g.sha,budget=g.b,records=records,root=cuts[0,0],span=delta,
                nonzero_anchor_swaps=anchor,min_swap=minimum,ratio=str(F(low,delta)),gap=gap)
    if name in ('tight','token'):
        result['class_checks']=old_classes(g,name,delta,low)
        if name=='token': assert F(low,delta)==T0
        if name=='tight':
            assert result['class_checks']['minimum_slack']==179230
            assert F(gap[0])>F('8.2139109419659240')
    if name in ('one','double'):
        # First trial put the first seven X before Y156. The declared
        # minimum of this class puts only X1 there. Verify both words.
        trial='Y'*155+'X'*7+'YX'+'Y'*86
        extra,_=g.direct(trial)
        assert extra[1:]==bill[1:] and extra[0]>bill[0]
        assert bill[0]=={'one':514432909287,'double':514433170442}[name]
        result['alternative_same_markers_cost']=extra[0]
    if name=='extreme':
        assert g.sha=='1116508495179724df9e376bc60c37dcfc1ce02ee9e46087480fbfbbcc261184'
        assert cuts[0,0][4]==3 and F(gap[0])>GOAL
        assert (low,delta,records[-1]['cost']-low,g.b)==(6942732,1497081659675,514429059999,1497088692262)
        assert all(g.R[i][j]==1000 and g.G[i][j]==0 for i in range(1,501)
                   for j in range(1,501) if i!=j and (i,j) not in pairs)
        debt=sum(max(g.G[i][j]-100*g.R[i][j],0) for i,j in pairs)
        assert debt==4961
        result['paid_arc_count']=len(pairs)
        result['debt_milli']=debt
        row=records[2]
        assert HIGH*(row['cost']-low)-delta*row['reward_milli']==777500
    return result,cuts


def run():
    reports={}
    lines=['name\ti\tj\tprice_lower\trisk_lower\tcost_upper\tequal_price\tequal_risk\tequal_cost\tall_paths']
    for name in SHAPES:
        item,labels=check(name)
        reports[name]=item
        print(name,item['gap'],item['root'])
        for (i,j),v in sorted(labels.items()):
            lines.append('\t'.join(map(str,[name,i,j,*v])))
    return reports,('\n'.join(lines)+'\n').encode('ascii')


if __name__=='__main__':
    reports,proof=run()
    save('fixtures.json',(json.dumps(reports,indent=2)+'\n').encode('ascii'))
    # Compress only for storage. Different zlib versions may encode identical
    # label tables differently, so on replay compare uncompressed bytes.
    import sys
    file=HERE/'vertex_labels.tsv.gz'
    if sys.argv[1:]==['--record'] and not file.exists():
        file.write_bytes(gzip.compress(proof,mtime=0))
    else: assert gzip.decompress(file.read_bytes())==proof
    print('unpacked_vertex_sha256',sha256(proof).hexdigest())
