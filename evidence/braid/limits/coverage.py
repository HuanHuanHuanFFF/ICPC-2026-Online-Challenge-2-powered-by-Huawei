"""Audit the interval ledger. Convert charged-area thresholds to actual
integer slacks by a monotone walk, independently compare the closed formula.
Gate values themselves are checked independently by the forward verifier.
"""
from collections import Counter, defaultdict
from csv import DictReader
from hashlib import sha256
from math import isqrt
from pathlib import Path

base = Path(__file__).resolve().parent


def T(d):
    return d*(d+1)//2


def F(t,d):
    return T(t)+min(T(d), (t+1)//2+T((d+1)//2), t+1)


def audit_ledger():
    records = defaultdict(list)
    with (base/"cuts.tsv").open(encoding="utf-8-sig") as f:
        for row in DictReader(f,delimiter="\t"):
            r = {k:int(v) for k,v in row.items()}
            records[r["t"],r["delta"]].append(r)

    keys = defaultdict(list)
    for m in range(4,126):
        for t in range(1,m):
            if m*(m-t)>=T(t):
                assert t <= m-2
                for d in range(1,m):
                    if F(t,d)>F(t,d-1):
                        keys[t,d].append(m)
    assert records.keys() <= keys.keys()
    checked = 0
    for (t,d),sizes in sorted(keys.items()):
        K = F(t,d)-1
        ledger = {}
        for m in sizes:
            side = max((A for A in range(K//2+1)
                        if m*m*K-A*(K-A) >= T(m*t+d)),default=-1)
            ledger[m] = [side]*(t+1)
        for r in records[t,d]:
            assert r["K"]==K and r["slope"]>0
            assert min(sizes)<=r["n"]<=r["N"]<=max(sizes)
            assert 0<=r["lo"]<=r["hi"]<=t
            assert -1<=r["after"]<r["before"]<=K//2
            for m in range(r["n"],r["N"]+1):
                for first in range(r["lo"],r["hi"]+1):
                    assert ledger[m][first] <= r["before"]
                    ledger[m][first] = min(ledger[m][first],r["after"])
        for m in sizes:
            for first,cap in enumerate(ledger[m]):
                assert cap<first, (m,t,d,first,cap)
                checked += 1
    print("turns",len(keys),"sized_turns",sum(map(len,keys.values())),
          "first_value_cases",checked,"reductions",sum(map(len,records.values())))


def Y(a,remainder):
    if remainder<=0:
        return 0
    j=(isqrt((2*a+1)**2+8*remainder)-(2*a+1))//2
    return min(remainder-a*j,T(j+1))


def invert(m,sigma):
    M=m*m
    t=(isqrt((2*m+1)**2+8*(M-sigma))-(2*m+1))//2
    g=M-sigma-m*t-T(t)
    c=(t+1)//2
    first=min(t+1,Y(1,g))
    both=min(first,c+Y(2,g-c))
    return T(t)+both,2*(first-both)


def budgets():
    # Direct raw four-color BFS distances, independently printed in fees.txt.
    small={1:[6,4],2:[20,18,18,18,16],
           3:[42,42,42,40,40,38,38,38,38,36]}
    gaps=Counter()
    digest=sha256()
    for m in range(1,126):
        H=0
        for sigma in range(m*m+1):
            exact,gap=invert(m,sigma)
            if m<=3:
                assert 4*m*m+2*exact == small[m][sigma]
            else:
                # For this sigma find the first H with H - C_m(H) >= sigma.
                # Each H is visited only once when it fails, even across
                # different sigma. C_m(H) is already certified by the ledger.
                while True:
                    assert H<=m*m
                    t,d=divmod(m*m-H,m)
                    if m*(m-t)>=T(t) and H-F(t,d)>=sigma:
                        break
                    H+=1
                assert exact==H-sigma,(m,sigma,H,exact)
            gaps[gap]+=1
            digest.update(f"{m} {sigma} {4*m*m+2*exact}\n".encode("ascii"))
    print("budgets",sum(gaps.values()),"old_word_minus_exact",
          dict(sorted(gaps.items())))
    print("distance_table_sha256",digest.hexdigest())
    assert sum(gaps.values())==659000 and max(gaps)==8


if __name__=="__main__":
    audit_ledger()
    budgets()
