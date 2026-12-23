"""Parse the two raw graphs. Verify all explicit classes by analytic bounds."""
from fractions import Fraction as F
from hashlib import sha256
from math import comb
from pathlib import Path
import gzip
import json

from bounds import neg,show,fee_limit


def millis(t):
    a,_,b=t.partition(b'.')
    assert 1<=len(a)<=3 and a.isdigit() and len(b)<=3
    return int(a)*1000+int(b.ljust(3,b'0'))


class Fixture:
    def __init__(self,name):
        path=Path(__file__).with_name(name+'.in.gz')
        data=gzip.decompress(path.read_bytes())
        self.sha=sha256(data).hexdigest()
        tok=iter(data.split())
        n,initial,self.B=(int(next(tok)) for _ in range(3))
        assert (n,initial)==(500,1)
        self.jobs=[(millis(next(tok)),int(next(tok)),int(next(tok)),int(next(tok))) for i in range(n)]
        assert all(0<=v<=100000 and 0<=o<=50000 and 1<=p<=10000 and q==1 for v,o,p,q in self.jobs)
        self.P=[p for _,_,p,_ in self.jobs]
        self.Q=sum(v for v,_,_,_ in self.jobs)
        self.g,self.r=[[[millis(next(tok)) for j in range(n)] for i in range(n)] for field in range(2)]
        assert all(0<=s<=100000 for row in self.g for s in row)
        assert all(0<=r<=1000 for row in self.r for r in row)
        assert all(self.g[i][i]==self.r[i][i]==0 for i in range(n))
        self.edges=[(int(next(tok))-1,int(next(tok))-1) for i in range(int(next(tok)))]
        self.win=[(int(next(tok)),int(next(tok))) for i in range(n)]
        assert all(1<=l<=h<=n for l,h in self.win) and next(tok,None) is None

    def read(self,word):
        assert sorted(word)==list(range(500))
        pos={i:k for k,i in enumerate(word,1)}
        assert all(self.win[i][0]<=k<=self.win[i][1] for i,k in pos.items())
        assert all(pos[i]<pos[j] for i,j in self.edges)
        c=g=r=0
        tokens=1
        for j,i in enumerate(word):
            _,o,p,q=self.jobs[i]
            c+=p*tokens+q*o
            tokens+=o
            if j:
                g+=self.g[word[j-1]][i]
                r+=self.r[word[j-1]][i]
        assert c<=self.B
        return c,g,r

    def points(self,c,g,r):
        multiplier=F(100*(self.Q+g),self.Q+49900000)
        return tuple(multiplier*x for x in neg(F(c,self.B)+F(r,500000)))


def summary(f,words,groups,legal_count):
    bills=[f.read(w) for w in words]
    intervals=[f.points(*a) for a in bills]
    low,high,middle=intervals
    lo,hi=middle[0]-max(low[1],high[1]),middle[1]-max(low[0],high[0])
    assert hi-lo<F(1,10**29) and lo>8
    # Within each class risk = t+tax and gain = 100t, t in milli-risk units.
    optimum=F(500000)-F(f.Q,100)
    other=None
    for j,(cost,cap,tax,strict) in enumerate(groups):
        if j in (0,len(groups)-1):
            continue
        t=min(optimum,cap)
        assert cost<=f.B and 0<=t<=499000 and strict>0
        upper=f.points(cost,100*t,t+tax)[1]
        if cost==bills[2][0] and 100*cap==bills[2][1]:
            assert cap<optimum
            continue
        other=upper if other is None else max(other,upper)
    assert middle[0]>other and high[1]<middle[0] and low[1]<middle[0]
    # Fully high-cost class may have words with lower risk and fewer high edges.
    assert f.points(f.B,100*optimum,optimum)[1]<middle[0]
    tax_at_middle=bills[2][2]-bills[2][1]//100
    assert f.points(bills[2][0],bills[2][1]-100,bills[2][2]-1)[1]<middle[0]
    return dict(sha256=f.sha,Q_milli=f.Q,B=f.B,legal_words=str(legal_count),bills=bills,
                scores=[show(a) for a,b in intervals],advantage=[show(lo),show(hi)],
                D_floor_12=lo*10**12//1,D_ceil_12=-(-hi*10**12//1),
                other_interior_class_upper=show(other),interior_classes=len(groups)-2,
                min_strict_cross_product=min(x[3] for x in groups[1:-1]),tax_at_middle=tax_at_middle)


def full_edges(f):
    return {(i,j) for i in range(500) for j in range(500) if f.g[i][j]==100000}


def one_trigger():
    f=Fixture('trigger')
    assert not f.edges and f.win==[(1,500)]+[(i,500) for i in range(1,500)]
    assert [o for _,o,_,_ in f.jobs]==[50000]+[0]*499
    assert f.P==[1]+[8686]+[10000]*326+[1207]+[10000]*171
    assert all(g==100*r for x,y in zip(f.g,f.r) for g,r in zip(x,y))
    assert [(i,j,v) for i,row in enumerate(f.r) for j,v in enumerate(row) if 0<v<1000]==[(0,329,468)]
    low=list(range(1,500))+[0]
    high=[0]+[i if i==327 else i+(1 if i%2==1 else -1)*(1 if i<327 else -1) for i in range(1,500)]
    assert full_edges(f)==set(zip(high,high[1:]))
    assert all(f.g[i][j]==0 for i,j in zip(low,low[1:]))
    middle=low[:327]+[0]+high[328:]
    assert f.read(middle)[1:]==(17146800,171468)
    baseline=sum(f.P)+50000
    span=sum(f.P[1:])
    assert baseline==5029894 and baseline+50000*span==f.B
    groups=[]
    for k in range(500):
        late=499-k
        p=sum(f.P[k+1:])
        cap=max(0,late-1)*1000
        # Verify every possible leading letter. A full suffix of ordinary
        # positive edges must follow the directed high path to its end.
        for first in range(k+1,min(k+2,499)+1):
            bonus=f.r[0][first]
            if not bonus:
                continue
            available={i for i in range(k+1,500)}
            high_tail=high[high.index(first):]
            if set(high_tail[:late])==available:
                cap=max(cap,1000*(late-1)+bonus)
            else:
                assert late>=2
                cap=max(cap,1000*(late-2)+bonus)
        assert cap==({0:499000,327:171468}.get(k,max(0,late-1)*1000))
        groups.append((baseline+50000*p,cap,0,499000*p-cap*span))
    answer=summary(f,[low,high,middle],groups,2**499)
    assert F(answer['advantage'][0])>F('8.21375812844')
    return answer


def two_chains():
    f=Fixture('chain')
    assert f.win==[(1,500)]*500
    assert f.edges==[(i,i+1) for i in range(499) if i!=249]
    assert [o for _,o,_,_ in f.jobs]==[50000]+[0]*499
    assert f.P==[1]*250+[10000]*249+[5000]
    low=list(range(250,500))+list(range(250))
    high=[i//2 if i%2==0 else 250+i//2 for i in range(500)]
    assert full_edges(f)==set(zip(high,high[1:]))
    assert [(i,j) for i in range(500) for j in range(500) if f.g[i][j]!=100*f.r[i][j]]==[(i,0) for i in range(250,499)]
    assert all(f.g[i][0]==0 and f.r[i][0]==1 for i in range(250,499))
    assert all(g in (0,100000) for row in f.g for g in row)
    k=164
    middle=low[:k]+list(range(k))+high[2*k:]
    assert f.read(middle)[1:]==(17100000,171001)
    base=f.read(low)[0]
    assert base+50000*5000*499==f.B
    groups=[]
    for k in range(251):
        late=250-k
        units=max(0,2*late-1)
        tax=int(0<k<250)
        groups.append((base+50000*5000*units,1000*units,tax,tax))
    answer=summary(f,[low,high,middle],groups,comb(500,250))
    assert F(answer['advantage'][0])>F('8.21269')
    return answer


if __name__=='__main__':
    assert __debug__
    print(json.dumps(dict(bound=fee_limit(),primary=one_trigger(),first=two_chains()),indent=2))
