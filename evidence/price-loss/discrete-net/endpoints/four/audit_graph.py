"""Independent field reader and cost/risk projections for four.in.gz."""
from fractions import Fraction as F
import gzip
from hashlib import sha256
from itertools import pairwise
from pathlib import Path


FILE=Path(__file__).with_name('four.in.gz')
Q=6081615
B=3408079660317
LC=10118781
HC=3408079660177
MC=1171095209081
D=HC-LC
G0=1509863
W=48390137
JOBS=list(range(1,501))
HOT=[494,492,495,491,496,490,497,489,498,488,493,500,499,487]
COLD=[472,474,470,476,468,478,466,480,464,482,462,484,460,486]
SLOTS=[145,*range(180,192)]


def read(x):
    a,_,b=x.partition(b'.')
    assert a.isdigit() and len(b)<=3
    return int(a)*1000+int(b.ljust(3,b'0'))


class Graph:
    def __init__(self):
        raw=gzip.decompress(FILE.read_bytes())
        self.sha=sha256(raw).hexdigest()
        assert self.sha=='56c337fc93aa8cd42caa150b46a1211091f125c8152b8ee5db77eff7ee4335a3'
        it=iter(raw.split())
        assert [int(next(it)) for _ in range(3)]==[500,1,B]
        jobs=[(read(next(it)),int(next(it)),int(next(it)),int(next(it))) for i in JOBS]
        assert all(0<=q<=100000 and price==1 for q,o,p,price in jobs)
        assert sum(q for q,o,p,price in jobs)==Q
        self.p=[None]+[p for q,o,p,price in jobs]
        self.o=[None]+[o for q,o,p,price in jobs]
        assert self.o[1:]==[0]*486+[49915,49997]+[50000]*12
        assert self.p[1:]==[10000-(i in {401,403,405}) for i in range(1,488)]+[1]*13
        g,r=({(i,j):v for i in JOBS for j in JOBS if (v:=read(next(it)))} for _ in range(2))
        self.arcs={z:(g.get(z,0),r.get(z,0)) for z in set(g)|set(r)}
        assert len(self.arcs)==871
        assert all(i!=j and 0<=a<=100000 and 0<=b<=1000 for (i,j),(a,b) in self.arcs.items())
        self.dag=[(int(next(it)),int(next(it))) for _ in range(int(next(it)))]
        self.win=[None]+[(int(next(it)),int(next(it))) for _ in JOBS]
        assert next(it,None) is None and len(self.dag)==342
        frozen=[i for i in JOBS if self.win[i][0]==self.win[i][1]]
        assert frozen==list(range(15,486,2))
        self.u=[None]+[x for x in JOBS if x not in frozen]
        links={i:j for (i,j),v in self.arcs.items() if v==(100000,1000)}
        H=list(set(JOBS)-set(links.values()))
        assert len(H)==1 and len(links)==499
        for k in range(499):
            H.append(links[H[-1]])
        assert sorted(H)==JOBS
        assert [H[p-1] for p in self.u[1:]]==HOT+self.u[1:237]+COLD
        M=JOBS.copy()
        hot=[487,494,492,495,491,496,490,497,489,498,493,500,499,488]
        rest=iter(self.u[1:237]+COLD)
        placed=dict(zip([6,*SLOTS],hot,strict=True))
        for j,p in enumerate(self.u[1:],1):
            M[p-1]=placed[j] if j in placed else next(rest)
        for i in JOBS:
            assert self.win[i]==(6 if i==487 else min(i,H.index(i)+1),max(i,H.index(i)+1))
        dag=set(pairwise(self.u[1:237]))|{(458,v) for v in COLD}
        for group in (HOT,COLD):
            dag.update((i,j) for i in group for j in group if i<j and group.index(i)<group.index(j) and i!=488)
        assert len(dag)==len(self.dag) and dag==set(self.dag)
        self.verify_edges(links,M)
        self.words=[JOBS,H,M]
        self.bills=[self.bill(w) for w in self.words]
        assert self.bills==[(LC,G0,0),(HC,49900000,499000),(MC,18137742,171467)]

    def verify_edges(self,links,M):
        got={e:v for e,v in self.arcs.items() if e not in links.items()}
        for j in [*range(460,487,2),487]:
            assert got.pop((j-1,j))==(100000,0)
        assert got.pop((460,461))==(9863,0)
        for e in [(5,487),(487,6)]:
            assert got.pop(e)==(85000,650)
        self.rewards={}
        for k in range(15,192):
            p=self.u[k]
            u=M[p-1]
            a,b=got.pop((p-1,u)),got.pop((u,p+1))
            total=(a[0]+b[0],a[1]+b[1])
            if k==145:
                assert u==494 and total==(170000,1300)
            elif k>=180:
                assert u>=488 and total==(159145+(k<182),832+(k<183))
            else:
                assert u==self.u[k-(1 if k<145 else 2)] and total==(17000,170)
            if u>486:
                self.rewards[k]=total
        assert not got

    def bill(self,word):
        assert sorted(word)==JOBS
        pos={v:i for i,v in enumerate(word,1)}
        assert all(pos[a]<pos[b] for a,b in self.dag)
        assert all(self.win[i][0]<=pos[i]<=self.win[i][1] for i in JOBS)
        C=G=R=prefix=0
        for k,x in enumerate(word):
            C+=(prefix+1)*self.p[x]+self.o[x]
            prefix+=self.o[x]
            if k:
                g,r=self.arcs.get((word[k-1],x),(0,0))
                G+=g
                R+=r
        assert C<=B
        assert C==sum(self.p[1:])+sum(self.o[1:])+sum(self.o[i]*sum(self.p[j] for j in word[pos[i]:]) for i in HOT)
        return C,G,R


def front(a,cost):
    d=D if cost else 499000
    scale=W if cost else 0
    risk=0 if cost else W
    step=500000000*scale
    deduction=(88*486*10000+14*3*50000)*scale
    base=G0*d+step*sum(486+i for i in range(1,15))-deduction
    high=100000*d-1000*risk
    mark=17000*d-170*risk
    special=170000*d-1300*risk
    rewards={p:g*d-risk*r for p,(g,r) in a.rewards.items()}
    v={p:step*a.u[p]+rewards.get(p,0) for p in range(15,250)}
    assert min(high,mark,special,*rewards.values())>0
    first=lambda p:max(0,min(130,p-14))
    second=lambda p:max(0,min(34,p-145))
    rows={}
    entries=0
    all_hot=G0*d+6804*step-deduction-498*high
    assert all_hot>1000*d
    def check(x,z,k,hole,head,body):
        nonlocal entries
        value=base-(513-2*z)*high-v[z]-head-body
        assert value>1000*d,(x,z,k,hole,F(value,d))
        entries+=1
        row=[value,z,k,hole]
        if x not in rows or row<rows[x]:
            rows[x]=row
    for z in range(15,250):
        for x in range(2,14):
            if 13-x>z-15:
                continue
            head=x*high+special*(x<=9)+step*sum(range(15-x,15))
            body=sum(sorted((v[p] for p in range(15,z)),reverse=True)[:13-x])
            if x==2:
                body+=mark*second(z-12)
            check(x,z,0,0,head,body)
        for k in range(15,z-11):
            lead=mark*(first(k-1)+second(z-12)-second(k))+v[k]
            top=sum(sorted((v[p] for p in range(k+1,z)),reverse=True)[:11])
            if k>15:
                head=max(v[p]-mark*first(p) for p in range(15,k))
                check(0,z,k,0,head,lead+top)
            head=max(high+step*14,special+step*6)
            if (k,z)!=(145,191):
                check(1,z,k,0,head,lead+top)
            else:
                # Absent front pair, or an absent anchor mark. Otherwise M.
                check(1,z,k,6,high+step*14,lead+top)
                for hole in SLOTS:
                    if hole==k or hole==z:
                        reduced=top-rewards[hole]
                    else:
                        reduced=sum(sorted((v[p]-rewards[hole]*(p==hole)
                                            for p in range(k+1,z)),reverse=True)[:11])
                    check(1,z,k,hole,head,lead+reduced)
    assert set(rows)==set(range(14))
    return dict(denominator=d,entries=entries,all_hot=all_hot,minima=rows)


def tail(a):
    # Preserve the exact earlier adjacency-block lemma, changing only the
    # order, the partial order and the read deadline data.
    import sys
    sys.path.insert(0,str(FILE.parents[3]/'angular/ratio-review'))
    from terminal import blocks,later_cold_pairs
    rate=49915*9999*W
    for p in range(1,250):
        one=max(0,min(130,144-p))
        two=max(0,min(34,179-p))
        paid=rate*max(0,460-a.u[p])
        gifts=270000*(p<=14)+170000*(p in SLOTS)
        assert D*(one*17000+two*8500+gifts)<=paid
    assert 0<100000-F(1000*W,499000)<3026
    assert 0<17000-F(170*W,499000)<515
    assert all(0<g-F(W*r,499000)<79000 for g,r in a.rewards.values())
    jr=G0-13*100000-9863-164*515-13*3026
    assert jr>1000 and 79000+3026<100000
    candidates,summary=blocks(a,HOT)
    worst={}
    for la,used,need in candidates:
        if not la:
            continue
        q=14-len(la)
        inv=later_cold_pairs(len(la),need)
        s=used.bit_count()+q
        low=(13-q)*100000+9863
        for full in ([True] if q==0 else [False,True]):
            fixed=sum(486-p+i for i,p in enumerate(sorted(COLD[-q-1:-1]),1))
            before=fixed if full else 3*q*(q+1)//2
            value=(G0-low-100000*(s-int(not full)))*D+rate*(before+inv)
            assert value>62000*D
            if q not in worst or value<worst[q]:
                worst[q]=value
    assert set(worst)==set(range(14))
    return dict(summary=summary,JR_floor=jr,JC_denominator=D,minima=worst)
