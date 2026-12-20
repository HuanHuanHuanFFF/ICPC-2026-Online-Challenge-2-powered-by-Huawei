"""Read the specified n=500 text. Do not import the source generator or its checks."""
from collections import Counter
from hashlib import sha256
from itertools import permutations
from math import factorial
from pathlib import Path
import gzip

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT/'panel-identification/transfer/general/markers.in.gz'


def milli(t):
    a,_,b = t.partition(b'.')
    assert a.isdigit() and len(a)<=3 and len(b)<=3
    return int(a)*1000+int(b.ljust(3,b'0'))


class Physical:
    def __init__(self):
        data = gzip.decompress(SOURCE.read_bytes())
        self.digest = sha256(data).hexdigest()
        assert self.digest=='22942daa0f27150d1a2c7b077b9652bb76ada0ff7b874be78a07b165d6a7fd0f'
        it = iter(data.split())
        n,initial,self.budget = (int(next(it)) for _ in range(3))
        assert (n,initial,self.budget)==(500,1,153845353846153)
        self.jobs = [(milli(next(it)),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
        assert all(q==58082 and 0<=o<=50000 and 1<=p<=10000 and out==1 for q,o,p,out in self.jobs)
        gain,self.r = [[[milli(next(it)) for _ in range(n)] for _ in range(n)] for _ in range(2)]
        assert all(0<=g<=100000 and g%100==0 for row in gain for g in row)
        assert all(0<=v<=1000 for row in self.r for v in row)
        self.t = [[v//100 for v in row] for row in gain]
        assert all(not self.t[i][i] and not self.r[i][i] for i in range(n))
        assert {r-v for x,y in zip(self.r,self.t) for r,v in zip(x,y)}=={0,1000}
        assert int(next(it))==0
        self.windows = [(int(next(it))-1,int(next(it))) for _ in range(n)]
        assert next(it,None) is None
        groups = {}
        for j,w in enumerate(self.windows):
            groups.setdefault(w,[]).append(j)
        self.pairs = []
        occupied = set()
        for (l,r),names in sorted(groups.items()):
            if r-l==2:
                assert names==[l,l+1] and not occupied.intersection(names)
                self.pairs.append((l,l+1))
                occupied.update(names)
        self.markers = []
        for (l,r),names in sorted(groups.items()):
            if r-l!=2:
                assert names==[i for i in range(l,r) if i not in occupied] and len(names)==4
                self.markers.append(names)
                occupied.update(names)
        assert len(self.pairs)==230 and len(self.markers)==10 and len(occupied)==500
        assert [i for i,j in self.pairs]==list(range(0,120,3))+list(range(120,500,2))
        assert self.markers==[list(range(2+12*g,12+12*g,3)) for g in range(10)]
        assert all(self.jobs[x][2]==1 for line in self.markers for x in line)
        assert all(self.jobs[i][2]+self.jobs[j][2]==99 for i,j in self.pairs)
        self.base,r,t = self.bill(list(range(n)))
        assert (self.base,r,t)==(97737742918,0,0)
        self.swaps = []
        for i,j in self.pairs:
            _,o1,p1,_ = self.jobs[i]
            _,o2,p2,_ = self.jobs[j]
            self.swaps.append(o2*p1-o1*p2)
            assert self.t[i][j]==0 and self.t[j][i]==1000
            assert self.r[i][j]==0 and self.r[j][i]==1000
        assert all(x>0 for x in self.swaps)

    def bill(self,word):
        assert sorted(word)==list(range(500))
        tokens,fee,r,t = 1,0,0,0
        for k,x in enumerate(word):
            l,h = self.windows[x]
            assert l<=k<h
            _,o,p,q = self.jobs[x]
            fee += p*tokens+o*q
            tokens += o
            if k:
                r += self.r[word[k-1]][x]
                t += self.t[word[k-1]][x]
        assert fee<=self.budget
        return fee,r,t

    def edge(self,i,j):
        t = self.t[i][j]
        return t,int(self.r[i][j]!=t)

    def local(self,group,order,incoming):
        left = 4*group
        marks = self.markers[group]
        fee = sum(100*(j-i)*self.jobs[marks[j]][1] for i,j in enumerate(order))
        def unary(offset,bit):
            q = left+offset
            start = self.pairs[q][bit]
            end = self.pairs[q][1-bit]
            parts = []
            if offset:
                parts.append(self.edge(marks[order[offset-1]],start))
            if offset<4:
                parts.extend([self.edge(start,end),self.edge(end,marks[order[offset]])])
            t = sum(x for x,d in parts)
            bad = sum(d for x,d in parts)
            return (self.swaps[q]*bit*(offset<4)-1600*t-incoming*bit*(offset==0),t,bad)
        choices = [[unary(i,x) for x in range(2)] for i in range(5)]
        return fee,choices

    def transfer(self):
        rho = 0
        normal = []
        matrix = []
        marker_max = 0
        for g in range(10):
            full = (2,3,0,1)
            fee,choices = self.local(g,full,rho)
            out = -fee-sum(line[1][0] for line in choices)
            tight = 0
            tied = []
            eligible = []
            lows = []
            fees = []
            for order in permutations(range(4)):
                fee,choices = self.local(g,order,rho)
                fees.append(fee)
                val,t,bad = choices[-1][1]
                choices[-1][1] = (val+out,t,bad)
                floor = fee+sum(min(v[0] for v in line) for line in choices)
                assert floor>=0, (g,order,floor)
                if not floor:
                    assert order in [(0,1,2,3),full]
                    for offset,line in enumerate(choices):
                        assert line[int(order==full)][0]<=line[int(order!=full)][0]
                        if line[0][0]==line[1][0]:
                            assert order==full and line[0][2]>0
                            tied.append(offset)
                lows.append(floor)
                tight += int(floor==0)
                options = [tuple(i for i,(_,t,bad) in enumerate(line) if not bad) for line in choices]
                if not all(options):
                    continue
                assert all(len(x)==1 for x in options)
                bits = [x[0] for x in options]
                assert len(set(bits))==1
                shift = order[0]
                assert all((j-i)%4==shift for i,j in enumerate(order))
                values = [line[i] for line,i in zip(choices,bits)]
                excess = fee+sum(v[0] for v in values)
                tick = sum(v[1] for v in values)
                c = bits[0]
                z = shift if not c else 3-shift
                assert z in (0,1) and (excess==0)==(z==c)
                eligible.append(((c,z),(tick,excess)))
            assert len(eligible)==len(dict(eligible))==4
            assert tight==2 and tied==([0,2] if g==0 else [])
            marker_max += max(fees)
            matrix.append(dict(group=g, incoming=rho,outgoing=out,zero_floors=tight,tied_high_bits=tied,
                               next_positive=min(x for x in lows if x>0),
                               clean=sorted(eligible)))
            normal.append(dict(eligible))
            rho = out
        tail = []
        for i in range(40,229):
            def step(x,y):
                s,t = self.pairs[i][x],self.pairs[i][1-x]
                u = self.pairs[i+1][y]
                left,bad0 = self.edge(s,t)
                right,bad1 = self.edge(t,u)
                value = left+right
                return self.swaps[i]*x-1600*value-rho*x,value,bad0+bad1
            out = -step(1,1)[0]
            local = {}
            for x,y in [(0,0),(0,1),(1,0),(1,1)]:
                v,t,bad = step(x,y)
                v += out*y
                assert v>=0 and (v==0)==(x==y)
                assert not bad if x==y else bad==int((x==1)==(i==40))
                local[x,y] = (t,v,bad)
            tail.append(local)
            rho = out
        assert self.swaps[-1]-1600*1000==rho
        cmax = self.base+sum(self.swaps)+marker_max
        assert cmax<=self.budget
        return matrix,normal,tail,cmax

    def chart(self,c,m,z):
        bits = [c]*41+[1]*m+[0]*(189-m)
        word = list(range(500))
        for i,(a,b) in enumerate(self.pairs):
            if bits[i]:
                word[a],word[b] = b,a
        for i,marks in enumerate(self.markers):
            d = (z>>i)&1
            step = 3-d if c else d
            for j,s in enumerate(marks):
                word[s] = marks[(j+step)%4]
        return word


def rows(g):
    matrix,groups,tail,cmax = g.transfer()
    entries = {}
    direct = 0
    total = 0
    ex = Counter()
    for c in [0,1]:
        markers = []
        for z in range(1024):
            a = [group[c,(z>>i)&1] for i,group in enumerate(groups)]
            markers.append((sum(v[0] for v in a),sum(v[1] for v in a)))
        for m in range(c,190):
            bits = [c]+[1]*m+[0]*(189-m)
            fees = [term[x,y] for term,x,y in zip(tail,bits,bits[1:])]
            assert not sum(v[2] for v in fees)
            r0 = sum(v[0] for v in fees)+1000*bits[-1]
            e0 = sum(v[1] for v in fees)
            for z,(r1,e1) in enumerate(markers):
                r,e = r0+r1,e0+e1
                entries.setdefault(r,[]).append((e,c,m,z))
                ex[e]+=1
                total+=1
                if z in (0,1023,m):
                    assert g.bill(g.chart(c,m,z))==(g.base+1600*r+e,r,r)
                    direct+=1
    for key in entries:
        entries[key].sort()
    assert total==388096 and ex[0]==2 and min(ex)==0
    assert entries[0]==[(0,0,0,0)] and entries[499000]==[(0,1,189,1023)]
    extra=[]
    for mask in [1,2,3]:
        word=g.chart(1,189,1023)
        for i in [0,1]:
            if mask>>i&1:
                j,k=g.pairs[2*i]
                word[j],word[k]=word[k],word[j]
        cost,r,t=g.bill(word)
        assert cost==g.base+1600*t and r>t
        extra.append(dict(low_pair_mask=mask,fee=cost,risk=r,gain=t*100))
    return entries,dict(source_sha=g.digest,legal_count=str(2**230*factorial(4)**10),
                        base=g.base,max_cost=cmax,groups=matrix,direct=direct,normal=total,
                        levels=len(entries),max_multiplicity=max(map(len,entries.values())),
                        max_error=max(ex),zero_error=ex[0],additional_cost_equalities=extra)
