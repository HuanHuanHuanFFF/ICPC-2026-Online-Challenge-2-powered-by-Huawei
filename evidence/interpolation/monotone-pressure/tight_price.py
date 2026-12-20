"""A native full-amplitude price witness using the milligrid."""
from collections import Counter
from fractions import Fraction
import json
from test_pressure import HERE, bits_route, native


def build():
    # Each row uses the same ten magnitudes. Rotations of whole blocks are
    # unnecessary: these listed arrangements keep the running residual legal.
    blocks = [
        (3,"LHHHNNNLNJ"),
        (4,"LHHNHNNLNJ"),
        (1,"LHHNHNNNLJ"),
        (5,"LHNHHNNNLJ"),
        (2,"LNHHHNNNLJ"),
        (3,"LNHHNHNNLJ"),
        (2,"HHHNNLNNLJ"),
        (5,"HHHNNLNJLN"),
    ]
    letter = "".join(k*word for k,word in blocks)
    assert Counter(letter)==dict(H=75,N=100,L=50,J=25)
    d,c = 2495,246419
    unit = dict(H=1801,L=694,J=3189,N=d)
    sign = dict(H=1,L=-1,J=-1,N=0)
    magnitude = [unit[t] for t in letter]
    gains = [(c*v+sign[t])//d for t,v in zip(letter,magnitude)]
    assert all(g*d==c*v+sign[t] for g,t,v in zip(gains,letter,magnitude))
    types = [i for i,t in enumerate(letter) if t=="N"]
    higher = [i for i,t in enumerate(letter) if t=="H"]
    lower = [i for i,t in enumerate(letter) if t in "LJ"]
    assert sum(gains[i] for i in types)==sum(gains[i] for i in higher+lower)
    total_base = 49383280-sum(gains[i] for i in types)
    tasks = [(total_base//500+int(i<total_base%500),0,1,1) for i in range(500)]
    labels = list(range(250))+list(range(249,-1,-1))
    unit_parts = [[] for _ in letter]
    received = 0
    for i in range(249):
        take = magnitude[i]-received
        assert 0<=take<=2000
        for edge,part in ((i,min(take,1000)),(498-i,max(0,take-1000))):
            unit_parts[i].append((edge,part))
            unit_parts[i+1].append((edge,1000-part))
        received=2000-take
    unit_parts[249].append((249,1000))
    parts = [[] for _ in range(499)]
    for i in range(250):
        used=0
        for e,r in unit_parts[i]:
            a = gains[i]*(used+r)//magnitude[i]-gains[i]*used//magnitude[i]
            parts[e].append((i,r,a))
            used+=r
        assert used==magnitude[i]
    arcs = {}
    old = bits_route(labels,[0]*250)
    for j,(a,b) in enumerate(zip(old,old[1:])):
        assert sum(p[1] for p in parts[j])==1000
        for x in (0,1):
            for y in (0,1):
                if a//2==b//2 and x!=y:
                    continue
                X=R=0
                for i,r,g in parts[j]:
                    assert i in (a//2,b//2)
                    bit = x if i==a//2 else y
                    if bit^int(letter[i]=="N"):
                        X+=g
                        R+=r
                assert 0<=X<=100000 and 0<=R<=1000
                arcs[a^x,b^y]=(X,R)
    data = dict(labels=labels,tasks=tasks,arcs=arcs,length=1,budget=500)
    good = []
    pos = list(reversed(higher+lower))
    neg = list(reversed(types))
    balance = 0
    while pos or neg:
        i = (neg if balance>0 else pos).pop()
        good.append(i)
        balance+=magnitude[i]*(-1 if letter[i]=="N" else 1)
    assert balance==0
    return dict(name="price-tight",labels=labels,input_sha256=native(data,"price-tight"),
                priced=higher+types+lower,witness=good,lambda0=str(Fraction(c,d*100)))


if __name__=="__main__":
    assert __debug__
    z=build()
    (HERE/"tight.json").write_bytes((json.dumps(z)+"\n").encode())
    print(z["input_sha256"])
