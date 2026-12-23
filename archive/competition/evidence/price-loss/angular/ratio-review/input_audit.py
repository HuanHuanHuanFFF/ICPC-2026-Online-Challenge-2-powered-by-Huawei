"""Read only the named 500-task input. No imports from the author."""
from fractions import Fraction as F
from hashlib import sha256
from itertools import pairwise
import gzip
from pathlib import Path


HERE=Path(__file__).resolve().parent
NATIVE=HERE.parents[1]/'inverse-check/universal/native'
SHA='165bce8606334fcc4fb65154ecc6a6ff0bebf69a2af6b8080dd8b8beaf1bc63c'
B=3408073460273
LOW=10118764
D=B-LOW
G0=1498912
W=49900000-G0
Q=6094284
S=(185,186,187,*range(189,198))
ALL=(75,*S)
U=(None,*range(1,15),*range(16,487,2),*range(487,501))
X=(494,492,495,491,496,490,497,489,498,493,488,500,499,487)
Y=(472,474,470,476,468,478,466,480,464,482,462,484,460,486)
L=list(range(1,501))
FROZEN=frozenset(range(15,486,2))


def milli(token):
    u,sep,v=token.partition(b'.')
    assert u.isdigit() and (not sep or (v.isdigit() and len(v)<=3))
    return int(u)*1000+int(v.ljust(3,b'0'))


def chord(bill):
    c,g,r=bill
    return G0-g+F(W*r,499000),G0-g+F(W*(c-LOW),D)


def position(t):
    return F(D*t,B)/(F(D*t,B)+F(499,500))


def mix(bill,t):
    r,c=chord(bill)
    return (1-t)*r+t*c


def move487(word,seat):
    assert word.count(487)==1
    u=word.copy()
    u.remove(487)
    u.insert(seat-1,487)
    return u


class Audit:
    def __init__(self):
        content=gzip.decompress((NATIVE/'final.in.gz').read_bytes())
        assert sha256(content).hexdigest()==SHA
        it=iter(content.split())
        assert tuple(int(next(it)) for _ in range(3))==(500,1,B)
        p=[0]
        o=[0]
        qualities=[]
        for i in L:
            qualities.append(milli(next(it)))
            o.append(int(next(it)))
            p.append(int(next(it)))
            assert int(next(it))==1
        assert sum(qualities)==Q and qualities==[12189]*284+[12188]*216
        assert p[1:]==[10000-int(i in (1,2,3,141,487)) for i in range(1,488)]+[1]*13
        assert o[1:]==[0]*486+[49913,49998]+[50000]*12
        self.o,self.p=o,p
        g,r=({(i,j):v for i in L for j in L if (v:=milli(next(it)))} for _ in range(2))
        self.arcs={(i,j):(g.get((i,j),0),r.get((i,j),0)) for i,j in set(g)|set(r)}
        assert all(i!=j and 0<=a<=100000 and 0<=b<=1000 for (i,j),(a,b) in self.arcs.items())
        dag=[(int(next(it)),int(next(it))) for _ in range(int(next(it)))]
        self.win=[None]+[(int(next(it)),int(next(it))) for i in L]
        assert next(it,None) is None
        assert [i for i in L if self.win[i][0]==self.win[i][1]]==sorted(FROZEN)
        links={i:j for (i,j),row in self.arcs.items() if row==(100000,1000)}
        H=list(set(L)-set(links.values()))
        assert len(H)==1 and len(links)==499
        for _ in range(499):
            H.append(links[H[-1]])
        assert sorted(H)==L
        assert [i for i in H if i not in FROZEN]==[*X,*U[1:237],*Y]
        self.H=H
        for seat,i in enumerate(H,1):
            assert self.win[i]==(8 if i==487 else min(i,seat),max(i,seat))
        expected=set(pairwise(U[1:237]))|{(458,v) for v in Y}
        for block in (X,Y):
            expected.update((v,w) for i,v in enumerate(block) for w in block[i+1:] if v<w)
        assert len(expected)==len(dag)==344 and set(dag)==expected
        self.dag=dag
        self.arc_check()
        # The middle word uses all 14 double contacts.
        active=dict(zip((8,*ALL),[487,488]+[v for v in X if v>488],strict=True))
        rest=iter([*U[1:237],*Y])
        M=L.copy()
        for j,p0 in enumerate(U[1:],1):
            M[p0-1]=active[j] if j in active else next(rest)
        assert next(rest,None) is None
        self.M=M
        words=[list(map(int,line.split())) for line in (NATIVE/'final.txt').read_bytes().splitlines()]
        assert len(words)==4 and words[:3]==[L,H,M]
        self.words=dict(L=L,H=H,M=M,P=move487(H,8),N=move487(M,14),fourth=words[3])
        self.bills={name:self.bill(word) for name,word in self.words.items()}
        assert self.bills['L']==(LOW,G0,0) and self.bills['H']==(B,G0+W,499000)
        assert self.bills['M']==(1171086248853,18130457,171466)
        assert self.bills['P']==(3405074079749,49600000,496000)
        assert self.bills['N']==(1168091468853,18060457,171166)
        assert self.bills['fourth']==(7009228766,1398912,1000)

    def arc_check(self):
        want={}
        def put(i,j,g,r):
            assert (i,j) not in want
            want[i,j]=(g,r)
        for i,j in pairwise(self.H):
            put(i,j,100000,1000)
        for i in (485,486):
            put(i,i+1,100000,0)
        for i in U[237:250]:
            put(i-1,i,99916+int(i<=466),0)
        for i,j in [(7,487),(487,8)]:
            put(i,j,85000,650)
        def pair(slot,v,g,r):
            p=U[slot]
            assert p-1 in FROZEN and p+1 in FROZEN
            put(p-1,v,g//2,r//2)
            put(v,p+1,(g+1)//2,(r+1)//2)
        for j in range(15,75):
            pair(j,U[j-1],23500,235)
        for j in range(76,185):
            pair(j,U[j-2],23500,235)
        self.special={75:(170000,1300)}
        pair(75,488,*self.special[75])
        for j,v in zip(S,[v for v in X if v>488],strict=True):
            self.special[j]=(159913+(j==185),846-(j==197))
            pair(j,v,*self.special[j])
        assert want==self.arcs and len(want)==880

    def bill(self,word):
        assert sorted(word)==L
        at={v:i for i,v in enumerate(word,1)}
        assert all(self.win[i][0]<=at[i]<=self.win[i][1] for i in L)
        assert all(at[i]<at[j] for i,j in self.dag)
        # Reverse accumulation counts the initial tokens and all output fees once.
        c=suffix=0
        for i in reversed(word):
            c+=self.p[i]+self.o[i]*(1+suffix)
            suffix+=self.p[i]
        assert c<=B
        hits=[self.arcs.get(pair,(0,0)) for pair in pairwise(word)]
        return c,sum(a for a,b in hits),sum(b for a,b in hits)
