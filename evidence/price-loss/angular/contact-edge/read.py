"""Independent complete checks for frame.in.gz. No import of frame.py."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import permutations
from pathlib import Path
import gzip


def ticks(s):
    a,_,b=s.partition(b'.')
    assert a.isdigit() and 1<=len(a)<=3 and len(b)<=3
    return int(a)*1000+int(b.ljust(3,b'0'))


class Layout:
    def __init__(self):
        data=gzip.decompress(Path(__file__).with_name('frame.in.gz').read_bytes())
        self.fingerprint=sha256(data).hexdigest()
        tokens=iter(data.split())
        n,l,self.budget=(int(next(tokens)) for _ in range(3))
        assert (n,l,self.budget)==(500,1,1221457089659)
        self.jobs=[(ticks(next(tokens)),int(next(tokens)),int(next(tokens)),int(next(tokens))) for _ in range(n)]
        assert all(u==18010 and 0<=o<=50000 and 1<=p<=10000 and q==1 for u,o,p,q in self.jobs)
        self.g,self.r=[[[ticks(next(tokens)) for j in range(n)] for i in range(n)] for _ in range(2)]
        assert all(0<=v<=100000 and not v%100 for row in self.g for v in row)
        assert all(0<=t<=1000 for row in self.r for t in row)
        assert all(self.g[i][i]==self.r[i][i]==0 for i in range(n))
        self.edges=[(int(next(tokens))-1,int(next(tokens))-1) for _ in range(int(next(tokens)))]
        self.win=[(int(next(tokens)),int(next(tokens))) for i in range(n)]
        assert next(tokens,None) is None and all(1<=a<=b<=n for a,b in self.win)
        assert sorted(self.edges)==[(i,i+1) for i in [*range(23),47,48,*range(50,273)]]
        fixed={a:i for i,(a,b) in enumerate(self.win,1) if a==b}
        self.free=[s for s in range(1,501) if s not in fixed]
        assert list(fixed)==list(range(48,496,2))+[497,499]
        assert list(fixed.values())==list(range(275,501))
        assert self.win[:24]==[(1,self.free[247+i]) for i in range(24)]
        assert self.win[24:50]==[(1,500)]*26
        assert self.win[50:274]==[(self.free[23+j],self.free[47+j]) for j in range(224)]
        self.p=[p for u,o,p,q in self.jobs]
        self.o=[o for u,o,p,q in self.jobs]
        self.total=sum(self.o)
        assert self.total>0 and all(self.o[:24]) and not any(self.o[24:])
        assert self.p[:24]==[1]*24 and self.p[50:274]==[9999]*224
        assert self.p[-2:]==[1,1]
        assert all(v==1 for v in self.p[274+68:])
        self.cost_bound=sum(self.p)*(1+self.total)+self.total
        assert self.cost_bound<=self.budget
        # Read every nonzero contact, independently of any order formula.
        self.reward,self.surcharge={},set()
        for i in range(500):
            for j in range(500):
                g,t=self.g[i][j],self.r[i][j]
                if g:
                    assert g==100*t
                    self.reward[i,j]=t
                elif t:
                    assert t==1
                    self.surcharge.add((i,j))
        front=[x for i in range(23) for x in [i,24+i]]+[23,274]
        links=set(zip(front,front[1:]))
        for i in range(224):
            links.add((274+i,50+i))
            if i+1<224:
                links.add((50+i,275+i))
        links.update((273,i) for i in range(24,50))
        assert len(links)==47+447+26
        assert all(self.reward[e]==1000 for e in links)
        tail={(i,j) for i in range(24,50) for j in (498,499)}|{(j,i) for i in range(24,50) for j in (498,499)}
        assert set(self.reward)-links<=tail
        expected={(i,j) for i in range(24,50) for j in range(24,i)}|{(i,50) for i in range(24,49)}
        assert self.surcharge-tail==expected

    def word(self,sequence):
        assert len(sequence)==274
        a=list(sequence[:47])
        for k,i in enumerate(sequence[47:271]):
            a.extend((274+k,i))
        a.extend([sequence[-3],498,sequence[-2],499,sequence[-1]])
        return a

    def high(self):
        return self.word([u for i in range(23) for u in (i,24+i)]+[23]+list(range(50,274))+[47,48,49])

    def bill(self,w):
        assert sorted(w)==list(range(500))
        seat={i:j for j,i in enumerate(w,1)}
        assert all(self.win[i][0]<=p<=self.win[i][1] for i,p in seat.items())
        assert all(seat[i]<seat[j] for i,j in self.edges)
        tokens,c,g,r=1,0,0,0
        for j,i in enumerate(w):
            o,p=self.o[i],self.p[i]
            c+=tokens*p+o
            tokens+=o
            if j:
                g+=self.g[w[j-1]][i]
                r+=self.r[w[j-1]][i]
        assert c<=self.budget
        return c,g,r


def tail_check(g):
    eligible=clean=0
    unpaid={}
    min_slack=None
    for a,b,c in permutations(range(24,50),3):
        end=[a,b,c]
        guards=[i for i in end if i>=47]
        if guards!=list(range(50-len(guards),50)):
            continue
        eligible+=1
        pairs=[(a,498),(498,b),(b,499),(499,c)]
        ticks=sum(g.reward.get(e,0) for e in pairs)
        net=g.p[a]+g.p[b]+g.p[c]-3-5*ticks
        assert net>=0
        if net:
            min_slack=net if min_slack is None else min(net,min_slack)
        if not guards and not any(e in g.surcharge for e in pairs):
            clean+=1
            assert ticks not in unpaid and net==0
            unpaid[ticks]=end
    assert clean==400
    assert set(unpaid)=={5*i-i%2 for i in range(400)}
    return unpaid,dict(guard_permitted=eligible,clean=clean,least_positive_price=min_slack)


def contact_check(g):
    # D_i is a lower bound on the part contributed by X_i that is independent
    # of marker rewards. All values are original integer costs.
    anchors=g.p[274:498]
    initial=[201+i for i in range(24)]
    best=None
    states=0
    digest=sha256()
    for x in range(25):
        for y in range(225):
            if x<24 and y>=initial[x]:
                continue
            for h in range(1 if x==0 else 47 if x==24 else 2*x):
                if x<24 and h==2*x-1:
                    t=x
                else:
                    t=(h+4)//4 if h and x<24 else 0
                z=min(224-y,24,47-x-(h+1)//2) if x<24 else 224-y
                assert z>=0 and t<=x
                amount=0
                for i,L in enumerate(initial):
                    if i<x:
                        charge=9999*(224-(z if i>=t else 0))+sum(anchors[:L])
                    else:
                        assert L>y
                        charge=9999*y+sum(anchors[L-y:L])
                    amount+=g.o[i]*charge
                gap=amount-5000*g.total*(2*y+h)
                if x:
                    assert gap>0,(x,y,h,t,z,gap)
                    if best is None or gap<best[0]:
                        best=(gap,x,y,h,t,z)
                else:
                    assert gap>=0 and (y>133 or gap==0)
                states+=1
                digest.update(f'{x},{y},{h},{t},{z},{gap}\n'.encode())
    return dict(states=states,least_prefix=best,sha256=digest.hexdigest())


def phase_word(g,options,m):
    count,index=divmod(m,400)
    tail=options[5*index-index%2]
    head=[i for i in range(24,50) if i not in tail]
    return g.word(head+list(range(50,274-count))+list(range(24))+list(range(274-count,274))+tail)


def core(g):
    options,tail=tail_check(g)
    crossing=contact_check(g)
    low=g.bill(phase_word(g,options,0))
    high=g.bill(g.high())
    assert low==(9613997,0,0)
    assert high==(low[0]+25*99800*g.total-722,49900000,499000)
    assert crossing['least_prefix'][0]>10**8
    return options,dict(sha=g.fingerprint,output=g.total,cost_bound=g.cost_bound,
                        low=low,high=high,tail=tail,prefix=crossing)


if __name__=='__main__':
    print(core(Layout())[1])
