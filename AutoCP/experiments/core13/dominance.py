"""Check a sufficient nonlinear prefix-domination certificate by enumeration.
The suffix must be common; the validity of the prefix is assumed. No solver
outputs or competition data enter these deterministic tiny instances."""
from math import log
from itertools import permutations
from random import Random

def run():
    rng=Random(551329)
    tests=accepted=strict=extra=checked=0
    for _ in range(80):
        n=8
        o=[rng.randrange(50)for _ in range(n)]
        p=[rng.randrange(1,50)for _ in range(n)]
        gain=[[rng.randrange(101)for _ in range(n)]for _ in range(n)]
        risk=[[rng.randrange(1001)for _ in range(n)]for _ in range(n)]
        Q=rng.randrange(1,801)
        k=4
        def terms(seq):
            z=10;c=0
            for x in seq:
                c+=z*p[x];z+=o[x]
            return Q+sum(gain[x][y]for x,y in zip(seq,seq[1:])),c,sum(risk[x][y]for x,y in zip(seq,seq[1:]))
        budget=terms(tuple(range(n)))[1]
        vals=[(seq,terms(seq))for seq in permutations(range(k))]
        rest=tuple(range(k,n))
        tails=list(permutations(rest))
        terminal={}
        for s,_ in vals:
            for t in tails:
                u,c,r=terms(s+t)
                terminal[s,t]=(c,log(u)-c/budget-2e-6*r)
        for a,(qa,ca,ra) in vals:
            for b,(qb,cb,rb) in vals:
                if ca>cb or a==b:continue
                tests+=1
                # The first future successor may see different incoming arcs.
                # After that, every remaining term is shared.
                def safe(y):
                    u=qa+gain[a[-1]][y];v=qb+gain[b[-1]][y]
                    r=ra-rb+risk[a[-1]][y]-risk[b[-1]][y]
                    bound=100*(n-k-1) if u>=v else 0
                    return log((u+bound)/(v+bound))-(ca-cb)/budget-2e-6*r>=1e-12
                if not all(map(safe,rest)):continue
                accepted+=1;extra+=a[-1]!=b[-1]
                strict+=a[-1]==b[-1] and (qa<qb or ra>rb)
                for t in tails:
                    ac,af=terminal[a,t];bc,bf=terminal[b,t]
                    assert ac-bc==ca-cb and af>=bf-1e-12
                    if bc<=budget:assert ac<=budget
                    checked+=1
    print('candidate ordered pairs',tests,'certified',accepted,'different last',extra,
          'same last but not componentwise',strict,'common completions',checked)

if __name__=='__main__':run()
