"""Directly reconstruct words from the windows. Never imports the generator."""
from collections import Counter
from decimal import Decimal as D, getcontext
from hashlib import sha256
from itertools import product
from pathlib import Path
import gzip
import json
import re

getcontext().prec = 80
HERE = Path(__file__).resolve().parent
COUNTS = Counter()


class Input:
    def __init__(self,row):
        name = row["name"]
        text = gzip.decompress((HERE/"native"/(name+".in.gz")).read_bytes())
        assert sha256(text).hexdigest()==row["input_sha256"]
        tokens = iter(text.split())
        def integer(l,r):
            v = next(tokens)
            assert v.isdigit() and l<=int(v)<=r
            return int(v)
        def real(r):
            v = next(tokens)
            assert re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?",v)
            x = D(v.decode())
            assert 0<=x<=r
            return int(1000*x)
        self.n = n = integer(1,500)
        self.L,self.b = integer(1,200000),integer(1,10**15)
        self.tasks = [(real(100),integer(0,50000),integer(1,10000),integer(1,10000))
                      for _ in range(n)]
        self.S,self.R = ([[real(l) for j in range(n)] for i in range(n)] for l in (100,1))
        assert all(self.S[i][i]==self.R[i][i]==0 for i in range(n))
        assert integer(0,5000)==0
        self.windows = [(integer(1,n)-1,integer(1,n)-1) for _ in range(n)]
        assert next(tokens,None) is None
        assert n%2==0 and len(row["labels"])==n
        for i,(l,r) in enumerate(self.windows):
            assert l<r and row["labels"][l]==row["labels"][r]==i//2
        # Recover the labels solely from the endpoint windows.
        labels = [-1]*n
        for i in range(0,n,2):
            l,r = self.windows[i]
            assert (l,r)==self.windows[i+1] and labels[l]==labels[r]==-1
            labels[l]=labels[r]=i//2
        assert labels==row["labels"]
        self.labels = labels
        stack = []
        for pos,i in enumerate(labels):
            if self.windows[2*i][0]==pos:
                stack.append(i)
            else:
                assert stack.pop()==i
        assert not stack
        self.base = sum(q for q,*_ in self.tasks)
        COUNTS["native_inputs"] += 1

    def read(self,flags):
        n = self.n
        word = [-1]*n
        for i,v in enumerate(flags):
            assert v in (0,1)
            l,r = self.windows[2*i]
            word[l] = 2*i+v
            word[r] = 2*i+1-v
        assert sorted(word)==list(range(n))
        assert all(self.windows[j][0]<=i<=self.windows[j][1] for i,j in enumerate(word))
        cost = suffix = 0
        for i in reversed(word):
            _,o,p,q = self.tasks[i]
            cost += o*(q+suffix)
            suffix += p
        cost += suffix*self.L
        x = self.base+sum(self.S[u][v] for u,v in zip(word,word[1:]))
        r = sum(self.R[u][v] for u,v in zip(word,word[1:]))
        u = self.base + 100000*(n-1)
        points = 100*D(x)/u*(-D(cost)/self.b-D(r)/500000).exp()
        return x,r,cost,points


def forward(row):
    g = Input(row)
    k = g.n//2
    A,B = [g.read([bit]*k) for bit in (row["flip"],1-row["flip"])]
    assert 0<A[0]<=B[0] and max(A[2],B[2])==g.b
    gains = []
    for bit in (row["flip"],1-row["flip"]):
        pos = [2*j+(int(g.windows[2*j][1]==p)^bit) for p,j in enumerate(g.labels)]
        groups = [0]*k
        for i in range(len(pos)-1):
            groups[pos[i]//2] += g.S[pos[i]][pos[i+1]]
        gains.append(groups)
    diff = [(D(x)+D(g.base)/k)/A[0]-(D(y)+D(g.base)/k)/B[0]
            for x,y in zip(*gains)]
    reference = 1-sum((max(0,v) for v in diff),D(0))/2
    assert f"{reference:.12f}"==row["a"]
    W,D0 = row["base_W"],row["base_D"]
    m = max(Counter(g.labels[:-1]).values())
    J = 2*(D0+W)
    LX,LR = (2*m+4*W)/reference + m*J,4*W+2*m*J
    lower = reference*max(0,1-LX*100000/A[0])*(-D(LR)/500).exp()
    assert f"{lower:.12f}"==row["bound"]
    COUNTS["positive_bounds"] += int(lower>0)
    COUNTS["positive_excess"] += int(D(row["excess"])>0)
    COUNTS["negative_excess"] += int(D(row["excess"])<0)
    COUNTS["swaps"] += int(row["swap"])
    COUNTS["fee_rotations"] += int(row["main"]["rotation"]>0)
    for side in ("main","control"):
        flags = [row["flip"]]*k
        assert sorted(row[side]["order"])==list(range(k))
        minimum = D(1)
        peak = 0
        progress = 0
        for idx in [-1]+row[side]["order"]:
            if idx>=0:
                flags[idx]^=1
                progress += gains[1][idx]*k+g.base
            x,r,c,score = g.read(flags)
            assert c<=g.b
            assert (c-A[2])*k*B[0]<=(B[2]-A[2])*progress
            cuts = sum(flags[u]!=flags[v] for u,v in zip(g.labels,g.labels[1:]+g.labels[:1]))
            peak = max(peak,cuts)
            minimum = min(minimum,score/min(A[3],B[3]))
            COUNTS[side+"_states"]+=1
            if side=="main":
                assert minimum+D("1e-45")>=lower and cuts<=4*W
        assert f"{minimum:.12f}"==row[side]["ratio"] and peak==row[side]["peak"]
    a,b = D(row["main"]["ratio"]),D(row["control"]["ratio"])
    COUNTS["higher" if a>b else "lower" if a<b else "same"]+=1


def backward(row):
    g = Input(row)
    w = row["w"]
    k = len(w)
    assert sum(w)==0 and set(w)<={0,1,-1}
    assert g.n==4*k
    zero = g.read([0]*(2*k))
    assert zero[2]==g.b and g.read([1]*(2*k))==zero
    states = row["states"] or product((0,1),repeat=2*k)
    actual = [0,0]
    orig = [i for i in g.labels if i<k]
    for f in states:
        x,r,c,score = g.read(f)
        balance = sum(a*b for a,b in zip(f[k:],w))
        crossing = sum(f[i]!=f[j] for i,j in zip(g.labels,g.labels[1:]))
        assert (x,r,c)==(zero[0],zero[1]+500*balance+1000*crossing,g.b-balance)
        actual[int(c<=g.b)] += 1
        if c<=g.b:
            loss = (zero[3]/score).ln()
            assert loss+D("1e-65")>=D(crossing)/500+D(balance)/2000
        projection = sum(f[k+i]!=f[k+j] for i,j in zip(orig,orig[1:]))
        assert projection<=3*crossing
    assert actual==[row["over"],row["valid"]]
    COUNTS["private_over"]+=actual[0]
    COUNTS["private_legal"]+=actual[1]


if __name__=="__main__":
    assert __debug__
    raw = gzip.decompress((HERE/"pressure.json.gz").read_bytes())
    data = json.loads(raw)
    for group,method in ((data["front"],forward),(data["back"],backward)):
        for case in group:
            method(case)
    report = dict(sha256=sha256(raw).hexdigest(),counts=COUNTS)
    print(report)
    (HERE/"audit.json").write_bytes((json.dumps(report,indent=2)+"\n").encode())
