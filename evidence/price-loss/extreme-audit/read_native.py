"""Only the two indicated native inputs. No imports from the source construction."""
from collections import Counter
from fractions import Fraction as F
from functools import lru_cache
from hashlib import sha256
from math import ceil,floor
from pathlib import Path
import gzip,json,re,sys

HERE=Path(__file__).resolve().parent
SOURCE=HERE.parent/'chords'/'physical'
PIN={'full':'eed1db16488488a239c360bb331b7d6204b10da634955cb12a988fb309709839',
     'adjusted':'5528b63225d18b8b3cacb2d382198c21c81087bcd86635532c748717efd8a807'}
SLOTS=tuple(range(1,15))+tuple(range(16,487,2))+tuple(range(487,501))
ANCHORS=tuple(range(15,486,2))
FEE=50000
BASIS=6369654
L_GAIN=1260884
U_GAIN=49900000
DG=U_GAIN-L_GAIN
W_HIGH=68169987


def text(r,high=False,digits=33):
    n=ceil(r*10**digits) if high else floor(r*10**digits)
    sign='-' if n<0 else ''
    a,b=divmod(abs(n),10**digits)
    return sign+f'{a}.{b:0{digits}d}'


def enclosure(interval):
    lo,hi=interval
    assert lo<=hi
    return text(lo),text(hi,True)


def subtract(left,right):
    return left[0]-right[1],left[1]-right[0]


def negative(x):
    # Positive exponential, degree 46. Every subsequent ratio after the
    # first omitted term is at most x/48. Bound and invert, all rational.
    assert isinstance(x,F) and 0<=x<=3
    a,b=x.numerator,x.denominator
    top=bottom=1
    for j in range(46,0,-1):
        top,bottom=b*j*bottom+a*top,b*j*bottom
    extra=F(a**47,bottom*b*47)/(1-x/48)
    lower=F(top,bottom)
    return 1/(lower+extra),1/lower


def scaled(q,x):
    lo,hi=negative(x)
    return q*lo,q*hi


@lru_cache(None)
def milli(token):
    assert re.fullmatch(rb'[0-9]{1,3}(?:\.[0-9]{1,3})?',token)
    a,_,b=token.partition(b'.')
    return 1000*int(a)+int(b.ljust(3,b'0'))


class Instance:
    def __init__(self,name):
        raw=gzip.decompress((SOURCE/(name+'.in.gz')).read_bytes())
        self.sha=sha256(raw).hexdigest()
        assert self.sha==PIN[name]
        stream=iter(raw.split())
        def num(low,high):
            token=next(stream)
            assert token.isdigit() and low<=int(token)<=high
            return int(token)
        self.n=num(500,500)
        self.L=num(1,1)
        self.cap=num(1,10**15)
        self.vertices=tuple(range(1,501))
        self.jobs={j:(milli(next(stream)),num(0,50000),num(1,10000),num(1,10000)) for j in self.vertices}
        assert all(0<=q<=100000 for q,_,_,_ in self.jobs.values())
        assert sum(job[0] for job in self.jobs.values())==BASIS
        def sparse(maximum):
            entries={}
            for u in self.vertices:
                for v in self.vertices:
                    w=milli(next(stream))
                    assert 0<=w<=maximum
                    if w:
                        assert u!=v
                        entries[u,v]=w
            return entries
        g=sparse(100000)
        r=sparse(1000)
        self.table={arc:(g.get(arc,0),r.get(arc,0)) for arc in g.keys()|r.keys()}
        m=num(0,5000)
        self.DAG={(num(1,500),num(1,500)) for _ in range(m)}
        assert len(self.DAG)==m and all(i<j for i,j in self.DAG)
        self.windows={v:(num(1,500),num(1,500)) for v in self.vertices}
        assert next(stream,None) is None
        self.hot=tuple(v for v in self.vertices if self.jobs[v][1])
        self.cold=tuple(v for v in SLOTS if not self.jobs[v][1])
        assert self.hot==tuple(range(487,501)) and self.cold==SLOTS[:250]
        assert tuple(v for v,(i,j) in self.windows.items() if i==j)==ANCHORS
        assert all(self.windows[v]==(v,v) for v in ANCHORS)
        self.HX=tuple(sorted(self.hot,key=lambda v:self.windows[v][0]))
        self.HY=tuple(sorted(self.cold,key=lambda v:self.windows[v][1]))
        self.discount={v:10000-self.jobs[v][2] for v in ANCHORS if self.jobs[v][2]!=10000}
        assert self.discount==({335:340,337:468} if name=='adjusted' else {})
        for v,(_,o,p,q) in self.jobs.items():
            assert o==FEE*(v>486) and q==1
            assert p==(1 if v>487 else 10000-self.discount.get(v,0))
        self.low=self.vertices
        self.high=self.fill(self.HX+self.HY)
        highpos={v:i for i,v in enumerate(self.high,1)}
        assert all((min(v,highpos[v]),max(v,highpos[v]))==self.windows[v] for v in self.vertices)
        assert tuple(v-486 for v in self.HX)==(8,7,9,6,10,5,11,4,12,3,13,2,14,1)
        assert self.HY[:236]==self.cold[:236]
        rank={v:j for j,v in enumerate(self.cold,1)}
        self.end=tuple(rank[v]-236 for v in self.HY[236:])
        assert self.end==(7,8,6,9,5,10,4,11,3,12,2,13,1,14)
        assert all(a+b<=15 for a,b in zip(self.end,self.end[1:]))
        # Derive and check the exact frozen comparisons, not just the order
        # of the three displayed routes.
        needed=set(zip(self.cold[:235],self.cold[1:236]))
        needed.update((self.cold[235],v) for v in self.cold[236:])
        for group in (self.hot,self.cold[236:]):
            needed.update((x,y) for x in group for y in group if x<y and highpos[x]<highpos[y])
        assert self.DAG==needed
        assert all((v,self.cold[249]) in needed for v in self.cold[236:249])
        assert all((v,500) in needed for v in range(488,500))
        assert all((x,x+1) in needed for x in range(494,500))
        self.initial=sum(x[2] for x in self.jobs.values())+FEE*(14+91)
        self.W=10000*14*486+9999*13-14*sum(self.discount.values())
        assert self.initial+FEE*self.W<=self.cap
        self.types,self.MX=self.describe()
        self.middle=self.fill(self.HY[:163]+self.MX+self.HY[163:])
        self.runner=list(self.middle)
        self.runner[311],self.runner[313]=self.runner[313],self.runner[311]
        self.runner=tuple(self.runner)
        assert self.MX[-2:]==(487,500)
        assert self.MX[:-2]==self.HX[:-2] and self.MX[0]==494

    def fill(self,free):
        w=list(self.vertices)
        for j,f in zip(SLOTS,free,strict=True): w[j-1]=f
        return tuple(w)

    def describe(self):
        # Start with every nonzero matrix entry, classify it, and bound all
        # physical positions where it could possibly be read.
        top=set(zip(self.high,self.high[1:]))
        base=set(zip(self.low,self.low[1:]))
        center={}
        types={}
        for (x,y),(g,r) in sorted(self.table.items()):
            if (x,y) in top:
                assert (g,r)==(100000,1000)
                key='high'
            elif (x,y) in base:
                assert r==0
                key='low'
            else:
                assert (x in ANCHORS)^(y in ANCHORS)
                fixed=x if x in ANCHORS else y
                v=y if fixed==x else x
                slot=fixed+(1 if fixed==x else -1)
                assert v in self.hot and slot in SLOTS[163:177]
                assert center.setdefault(slot,v)==v
                key='middle'
            types[x,y]=key
        assert top=={a for a,t in types.items() if t=='high'}
        assert len(top)==499
        low={a for a,t in types.items() if t=='low'}
        low_in={(v-1,v) for v in self.cold[236:250]}
        assert low==low_in|{(486,487)} and not low&top
        assert self.table[485,486]==self.table[486,487]==(100000,0)
        assert all(self.table[v-1,v][0] in (81606,81607) for v in self.cold[236:249])
        assert sum(self.table[arc][0] for arc in low)==L_GAIN
        assert len(center)==14 and set(center.values())==set(self.hot)
        items=[]
        for j,s in enumerate(SLOTS[163:177]):
            x=center[s]
            a,b=self.table[s-1,x],self.table[x,s+1]
            assert (a[0]+b[0],a[1]+b[1])==(148158+int(j<8),890+int(j<6))
            assert types[s-1,x]==types[x,s+1]=='middle'
            items.append(x)
        assert len(types)==542
        return types,tuple(items)

    def physical_arcs(self):
        def places(v):
            a,b=self.windows[v]
            return {v} if v in ANCHORS else {i for i in SLOTS if a<=i<=b}
        slot={v:places(v) for v in self.vertices}
        group={v:('H' if v in ANCHORS else 'X' if v>486 else 'Y') for v in self.vertices}
        counts=Counter()
        data=[]
        for (x,y),kind in sorted(self.types.items()):
            starts=sorted(j for j in slot[x] if j+1 in slot[y])
            assert starts
            shape=group[x]+group[y]
            if 'H' in shape:
                assert len(starts)==1
            elif shape=='XX':
                assert kind=='high' and all(j<=13 or j>=486 for j in starts)
            elif shape=='YY':
                assert kind=='high' and all(j>=486 for j in starts)
                if x==self.cold[235]: assert starts==[486]
            else:
                assert kind=='low' and (x,y)==(486,487) and starts==[486]
            counts[kind+'_'+shape]+=1
            data.append((x,y,kind,shape,*self.table[x,y],','.join(map(str,starts))))
        return dict(counts),data

    def evaluate(self,word):
        assert sorted(word)==list(self.vertices)
        pos={v:i for i,v in enumerate(word,1)}
        assert all(self.windows[v][0]<=j<=self.windows[v][1] for v,j in pos.items())
        assert all(pos[x]<pos[y] for x,y in self.DAG)
        fee=0
        length=self.L
        for v in word:
            _,out,p,q=self.jobs[v]
            fee+=length*p+out*q
            length+=out
        assert fee<=self.cap
        marks=Counter()
        g=r=0
        for edge in zip(word,word[1:]):
            a,b=self.table.get(edge,(0,0))
            g+=a;r+=b
            marks[self.types.get(edge,'zero')]+=1
        # Cross-check against hot-cold crossings, a separately priced X1,
        # and actual anchor reductions in this word.
        free=[word[j-1] for j in SLOTS]
        X=[x for x in word if x in self.hot]
        ranks=[free.index(x)+1 for x in X]
        cross=sum(250+i-j for i,j in enumerate(ranks,1))
        anchors=sum(max(0,250-max(14,j)) for j in ranks)
        rebates=sum(discount*sum(pos[x]<v for x in X) for v,discount in self.discount.items())
        d=10000*(cross+anchors)+9999*X.index(487)-rebates
        assert self.initial+FEE*d==fee
        assert 0<=d<=self.W
        h=(BASIS+g)*100
        lo,hi=scaled(F(h,BASIS+U_GAIN),F(fee,self.cap)+F(r,500000))
        read=dict(word=sha256((' '.join(map(str,word))+'\n').encode()).hexdigest(),
                  hot_positions=ranks,rank_x1=X.index(487)+1,cold_crossings=cross,
                  anchor_crossings=anchors,discount=rebates,fee_shift=d,cost=fee,
                  budget_left=self.cap-fee,gain=g,risk=r,marks=dict(marks),
                  cost_slack=DG*d-self.W*(g-L_GAIN),risk_slack=DG*r-499000*(g-L_GAIN),
                  score=enclosure((lo,hi)))
        return read,(lo,hi)
