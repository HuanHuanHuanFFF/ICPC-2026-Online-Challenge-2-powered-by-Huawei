"""Independent integer checks of the five-term comparison."""
from itertools import product
from random import Random

rng=Random(119)
cases=0
minimum=[10**18]*4
for d in (4,5,9,16,119):
    for nr,ns,hit in product(range(3),range(9),range(4)):
        for _ in range(50):
            I=set(range(d))
            B=set(range(d,d+3))
            R=set(range(d+3,d+3+nr))
            S=set(range(d+5,d+5+ns))
            J={j for j in range(2,d) if rng.getrandbits(1)}
            J|={j for j in range(2) if (hit>>j)&1}
            V=I|B
            H=(I-J)|R|S
            Y=(I-J)|{-1}
            U=(I-{0,1})|{-1,d}
            weights={j:600 if j<2 else rng.randrange(1,601) for j in I}
            weights.update({j:rng.randrange(101) for j in S})
            weights.update({j:rng.randrange(601,1101) for j in R})
            eta=max([0]+[weights[j] for j in S])
            mu=max([601]+[weights[j] for j in R])
            delta=rng.randrange(1,301)
            weights.update({j:max(mu+eta,601+delta)+rng.randrange(30) for j in B})
            weights[-1]=sum(weights[j] for j in B)-delta

            def w(a):
                return sum(weights[j] for j in a)

            so=sorted(S,key=weights.get,reverse=True)
            groups=[set(so[0:6:2]),set(so[1:6:2]),set(so[6:7]),set(so[7:8])]
            extra=[set(sorted(R)[:1]),set(sorted(R)[1:])]
            small=[V-{j}|groups[j] for j in range(2)]
            small.extend(V-{d+j+1}|groups[j+2]|extra[j] for j in range(2))
            assert all(1<=len(item^V)<=4 for item in small)
            low=small+[Y]
            high=[V,V,V,U,H]
            assert all(sum(z in item for item in low)==sum(z in item for item in high)
                       for z in weights)
            a=sorted(map(w,high),reverse=True)
            b=sorted(map(w,low),reverse=True)
            assert sum(a)==sum(b)
            for n in range(1,5):
                diff=sum(a[:n])-sum(b[:n])
                assert diff>=0
                minimum[n-1]=min(minimum[n-1],diff)
            cases+=1
print("cases",cases,"minimum prefix gaps",minimum)
