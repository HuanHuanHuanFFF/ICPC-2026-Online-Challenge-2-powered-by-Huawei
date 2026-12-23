"""Read only the two pinned native graphs and the physical placements in the audit."""
from collections import Counter
from pathlib import Path
from hashlib import sha256
from fractions import Fraction as Rat
import gzip
import json
import sys

HERE=Path(__file__).resolve().parent
SOURCE=HERE.parents[1]/'chords'/'rigidity'
sys.path.insert(0,str(HERE.parent))
from read_native import milli,scaled,subtract,text
PIN={
 'initial':'45d675b3f65c601f597c0adbfe1f6cfb557767389f7e4b3b38f912e1318fef76',
 'attain':'a0b71b869b77e5ad712f6698cb825a0ba71688458189ffcabde095c43f7465e2',
}
C0=10118764
C1=3408073460267
CM=1171086248851
D=C1-C0
A=1498912
W=48401088
G1=A+W
GU=A+47200*217
WU=G1-GU
V=5*W-118*499000
N=55994284
Q=N-G1
K=500000000
DIGITS=35
HOT=(8,7,9,6,10,5,11,2,12,3,13,4,14,1)
END=(8,7,9,6,10,5,11,4,12,3,13,2,14,1,15)
CENTER=(184,185,186,187,188,190,191,192,193,194,195,196)
POS=tuple(range(1,16))+tuple(range(17,486,2))+tuple(range(486,501))
FIX=tuple(range(16,485,2))
Y=POS[:251]
X=tuple(range(487,501))
Z=Y[:236]+tuple(Y[235+i] for i in END)
H0=tuple(486+i for i in HOT)
X0=dict(zip(CENTER,(v for v in H0 if v>488),strict=True))


def en(interval):
    assert interval[0]<=interval[1]
    return text(interval[0],False,DIGITS),text(interval[1],True,DIGITS)


def planes(cost,g,r):
    return (W*r-499000*(g-A),
            V*(cost-C0)+D*(5*A+118*r-5*g),
            WU*(cost-C0)+D*(GU-g))


def place(free):
    out=list(range(1,501))
    for k,task in zip(POS,free,strict=True):out[k-1]=task
    return tuple(out)


def shift(j1,j2,s):
    # Hold the twelve named X sites. Change X1, X2, and Y16 only.
    fixed={**X0,j1:487,j2:488,s:Y[15]}
    assert len(fixed)==15
    it=iter(Z[:15]+Z[16:])
    return place(tuple(fixed[i] if i in fixed else next(it) for i in range(1,266)))


def cheap(m):
    assert 0<=m<=217
    return place(Y[:15]+Y[16:16+m]+(Y[15],)+Y[16+m:]+X)


def expected(j1,j2,initial):
    if j1==17:return 21200-1200*initial,154-12*initial
    if j1==31:return 22800-1200*initial,234-12*initial
    assert j1==184
    return 144821+16500*initial+int(j2<5),748+165*initial


class Native:
    def __init__(self,name):
        self.name=name
        self.old=int(name=='initial')
        original=gzip.decompress((SOURCE/(name+'.in.gz')).read_bytes())
        self.raw=sha256(original).hexdigest()
        assert self.raw==PIN[name]
        it=iter(original.split())
        def num():
            s=next(it)
            assert s.isdigit()
            return int(s)
        assert (num(),num(),num())==(500,1,C1)
        self.vertices=tuple(range(1,501))
        self.jobs={v:(milli(next(it)),num(),num(),num()) for v in self.vertices}
        for i,(q,o,p,e) in self.jobs.items():
            assert q==12188+int(i<=284) and e==1
            assert o==50000*int(i>=487)-87*int(i==487)-2*int(i==488)
            assert p==(1 if i>487 else 10000)-int(i in (1,2,3,16,487))
        assert sum(r[0] for r in self.jobs.values())==Q
        entries={}
        for idx,m in enumerate([100000,1000]):
            for i in self.vertices:
                for j in self.vertices:
                    q=milli(next(it))
                    if q:
                        assert i!=j and 0<q<=m
                        entries.setdefault((i,j),[0,0])[idx]=q
        self.table={a:tuple(k) for a,k in entries.items()}
        cnt=num()
        self.edges={(num(),num()) for _ in range(cnt)}
        assert len(self.edges)==cnt and cnt<=5000
        self.windows={v:(num(),num()) for v in self.vertices}
        assert next(it,None) is None
        assert all(1<=a<=b<=500 for a,b in self.windows.values())
        assert all(1<=a<b<=500 for a,b in self.edges)
        self.low=cheap(0)
        self.high=place(H0+Z)
        self.side=cheap(217)
        self.main=shift(7,96,17)
        self.counter=shift(197,189,183)
        self.structure()
        self.classify()

    def structure(self):
        assert self.low==self.vertices
        hp={v:j for j,v in enumerate(self.high,1)}
        for j,v in enumerate(self.vertices,1):
            a,b=sorted([v,hp[v]])
            if v==487:a=7
            elif v==Y[15]:b=POS[232]
            elif v in Y[16:233]:a=POS[Y.index(v)-1]
            assert self.windows[v]==(a,b)
        assert tuple(v for v,(a,b) in self.windows.items() if a==b)==FIX
        chain=Y[:15]+Y[16:236]
        require=set(zip(chain,chain[1:]))
        require.add((Y[14],Y[15]))
        require.add((Y[15],Y[235]))
        require.update((Y[235],y) for y in Y[236:])
        for family in [X,Y[236:]]:
            require.update((i,j) for i in family for j in family if i<j and hp[i]<hp[j])
        assert self.edges==require
        assert all((i,i+1) in require for i in range(494,500))
        assert all((v,486) in require for v in Y[236:250])
        assert all((v,485) in require for v in Y[237:249])
        assert all((488,v) in require for v in (489,490,498,499,500))
        assert self.windows[487]==(7,487)

    def classify(self):
        # Start with the two genuine chains; locate both halves of
        # each remaining anchored marker from its unique physical place.
        high=set(zip(self.high,self.high[1:]))
        end={(k,k+1) for k in range(484,487)}
        end.update((v-1,v) for v in Y[236:249])
        self.typ={}
        pairs={}
        for arc,(g,r) in sorted(self.table.items()):
            i,j=arc
            if arc in high:
                family='high'
                assert (g,r)==(100000,1000)
            elif arc in end:
                family='low_tail'
                if i>=484: assert (g,r)==(100000,0)
                else: assert (g,r)==(76839+int(Y.index(j)<241),0)
            elif arc in {(6,487),(487,7)}:
                family='front'
                assert (g,r)==(87500,675)
            else:
                assert (i in FIX)^(j in FIX)
                slot,task=(i+1,j) if i in FIX else (j-1,i)
                assert slot in POS
                k=POS.index(slot)+1
                assert 16<=k<250
                assert self.table.get((slot-1,task)) and self.table.get((task,slot+1))
                gain,risk=map(sum,zip(self.table[slot-1,task],self.table[task,slot+1]))
                pairs[k,task]=(gain,risk)
                if (k,task) in {(16,Y[15]),(30,Y[29]),(233,Y[15])}:
                    assert risk==0 and gain=={16:90000,30:110000,233:200000}[k]
                    family='base'
                elif 16<=k<=232 and task==Y[k]:
                    assert (gain,risk)==(47200,2000)
                    family='minus_one'
                elif (k,task)==(16,15):
                    assert (gain,risk)==(50000,350)
                    family='m15'
                elif (k,task)==(17,Y[15]):
                    assert (gain,risk)==(98000,400)
                    family='m16'
                elif 18<=k<=95 and task==Y[k-2]:
                    assert (gain,risk)==expected(17 if k<=31 else 31,None,self.old)
                    family='plus_one'
                elif 97<=k<=183 and task==Y[k-3]:
                    assert (gain,risk)==expected(31,None,self.old)
                    family='plus_two'
                elif (k,task)==(96,488):
                    assert (gain,risk)==(130000,900)
                    family='x2'
                else:
                    assert X0[k]==task
                    assert (gain,risk)==expected(184,CENTER.index(k),self.old)
                    family='center'
            self.typ[arc]=family
        assert len(self.typ)==1317 and len(pairs)==400
        assert Counter(self.typ.values())==dict(high=499,low_tail=16,front=2,base=6,
                      minus_one=434,m15=2,m16=2,plus_one=156,plus_two=174,x2=2,center=24)
        positions={v:({v} if v in FIX else {j for j in POS if a<=j<=b})
                   for v,(a,b) in self.windows.items()}
        rows=['u\tv\tclass\tgain\trisk\tfirst_physical_positions']
        for (i,j),family in sorted(self.typ.items()):
            sites=sorted(k for k in positions[i] if k+1 in positions[j])
            assert sites
            if i in FIX or j in FIX:assert len(sites)==1
            elif family=='front':assert max(sites)<=14
            elif (i,j)==(485,486):assert sites==list(range(485,499))
            elif (i,j)==(486,487):assert sites==[486]
            elif i in X and j in X:assert all(k<=14 or k>=485 for k in sites)
            elif (i,j)==(487,1):assert sites==list(range(7,15))
            else:assert i in Y and j in Y and min(sites)>=485
            rows.append('\t'.join(map(str,(i,j,family,*self.table[i,j],','.join(map(str,sites))))))
        self.arcs=('\n'.join(rows)+'\n').encode()
        self.pairs=pairs

    def status(self,w):
        assert tuple(sorted(w))==self.vertices
        pos={v:i for i,v in enumerate(w,1)}
        if any(not a<=pos[v]<=b for v,(a,b) in self.windows.items()):return 'window'
        if any(pos[u]>=pos[v] for u,v in self.edges):return 'dag'
        return 'ok'

    def evaluate(self,w,points=True):
        assert self.status(w)=='ok'
        C=g=r=0
        length=1
        for v in w:
            _,o,p,q=self.jobs[v]
            C+=length*p+o*q
            length+=o
        assert C0<=C<=C1
        count=Counter()
        for arc in zip(w,w[1:]):
            count[self.typ.get(arc,'zero')]+=1
            gain,risk=self.table.get(arc,(0,0))
            g+=gain
            r+=risk
        # Recompute by physical crossing counts and reduced outputs.
        cold=[v for v in w if v<=486]
        hot=[v for v in w if v>486]
        ix={v:i for i,v in enumerate(w,1)}
        k=hot.index(487)
        b=hot.index(488)
        ell=b-int(k<b)
        crossed={v:486+i-ix[v] for i,v in enumerate(hot,1)}
        F=sum(crossed.values())
        n1,n2=crossed[487],crossed[488]
        rebates=sum(self.jobs[v][1] for v in hot for u in (1,2,3,16) if ix[v]<ix[u])
        delta=K*F+499900087*k+2*(ell-9999*(b<k))-870000*n1-20000*n2-rebates
        assert delta+C0==C
        assert delta>=K*F-440000000
        assert sum(ix[v]-j for j,v in enumerate(cold,1))==F
        # Order and all possible marker counters.
        free=[w[j-1] for j in POS]
        pos={v:i for i,v in enumerate(free,1)}
        ys=[v for v in free if v<=486]
        m=ys.index(Y[15])-15
        assert 0<=m<=217
        assert ys[:236]==list(Y[:15]+Y[16:16+m]+(Y[15],)+Y[16+m:236])
        before=tuple(pos[v] for v in hot)
        d=[pos[Y[j-1]]-j for j in range(17,237)]
        assert d==sorted(d)
        n=d[:217].count(-1)
        assert n==min(m,max(0,before[0]-16))
        e=d[:14].count(1)
        p=d[14:78].count(1)
        q=d[78:165].count(2)
        v=int(pos[488]==96)
        t=sum(pos[h]==j for j,h in X0.items())
        assert 2*n==count['minus_one'] and 2*(e+p)==count['plus_one']
        assert 2*q==count['plus_two'] and 2*v==count['x2'] and 2*t==count['center']
        assert count['m15']==2*int(pos[15]==16)
        assert count['m16']==2*int(pos[Y[15]]==17)
        assert count['base']==2*(int(pos[Y[15]] in (16,233))+int(pos[Y[29]]==30))
        if count['front']:
            assert pos[487]==7+k and ix[487]<=15
        if 265-before[-1]>=15:
            assert ys[236:]==list(Z[236:])
        slacks=planes(C,g,r)
        record=dict(sha=sha256((' '.join(map(str,w))+'\n').encode()).hexdigest(),
                  C=C,g=g,r=r,k=k,ell=ell,F=F,n1=n1,n2=n2,discount=rebates,
                  b=before,s=pos[Y[15]],m=m,n=n,e=e,p=p,q=q,v=v,t=t,counts=dict(count),
                  J_R=slacks[0],J_gamma=slacks[1],J_3=slacks[2])
        if not points:return record
        interval=scaled(Rat(100*(Q+g),N),Rat(C,C1)+Rat(r,500000))
        record['points']=en(interval)
        return record,interval


def confirm(data):
    for name,record in data.items():
        p=HERE/name
        if sys.argv[1:]==['--record'] and not p.exists():p.write_bytes(record)
        assert p.read_bytes()==record
        print(name,sha256(record).hexdigest())


def report():
    results={}
    write={}
    for name in PIN:
        graph=Native(name)
        write[name+'-arcs.tsv']=graph.arcs
        terms={}
        intervals={}
        for k,w in [('L',graph.low),('U',graph.side),('H',graph.high),('M',graph.main),
                    ('P',graph.counter)]:
            terms[k],intervals[k]=graph.evaluate(w)
            t=terms[k]
            print(name,k,t['C'],t['g'],t['r'],t['J_R'],t['J_gamma'],t['J_3'],t['points'])
        for k,values in [('L',(C0,A,0)),('U',(C0,GU,434000)),('H',(C1,G1,499000)),
                         ('M',(CM,18130457,171466))]:
            t=terms[k]
            assert (t['C'],t['g'],t['r'])==values
        assert terms['M']['J_R']==8 and terms['M']['J_gamma']==1479569
        assert terms['P']['J_3']<0 if graph.old else terms['P']['J_3']>0
        assert intervals['U'][1]<intervals['L'][0]<intervals['L'][1]<intervals['H'][0]
        gap=subtract(intervals['M'],intervals['H'])
        results[name]=dict(sha=graph.raw,edges=len(graph.edges),arcs=len(graph.table),
                            records=terms,candidate_loss=en(gap))
    write['native.json']=(json.dumps(results,indent=2)+'\n').encode()
    return write


if __name__=='__main__':
    assert __debug__
    confirm(report())
