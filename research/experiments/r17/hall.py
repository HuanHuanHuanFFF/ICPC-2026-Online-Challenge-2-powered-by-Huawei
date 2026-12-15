"""Verify a simultaneous adjacency test against complete interval permutations. No precedence or fee inference."""
from itertools import permutations
from random import Random
from pathlib import Path
import json
def check(w):
    n=len(w)
    ok=lambda i,t:w[i][0]<=t<=w[i][1]
    ps=[p for p in permutations(range(n)) if all(ok(i,t) for t,i in enumerate(p))]
    assert ps
    unary={(i,t) for p in ps for t,i in enumerate(p)}
    pairs={(p[t],p[t+1],t) for p in ps for t in range(n-1)}
    hall={0:[],1:[]}
    for a in range(n):
        for b in range(a,n):
            outside={i for i,(l,h) in enumerate(w) if l<a or h>b}
            slack=b-a+1+len(outside)-n
            if slack in hall:hall[slack].append((a,b,outside))
    allowed={(i,t) for i in range(n) for t in range(n) if ok(i,t) and not any(a<=t<=b and i in out for a,b,out in hall[0])}
    assert allowed==unary
    naive={(i,j,t) for i,t in allowed for j in range(n) if i!=j and (j,t+1) in allowed}
    corrected={(i,j,t) for i,j,t in naive if not any(a<=t<b and i in out and j in out for a,b,out in hall[1])}
    assert corrected==pairs
    wrong_arcs={p[:2] for p in naive}-{p[:2] for p in pairs}
    return len(naive),len(naive-pairs),sorted(wrong_arcs)
rng=Random(1717)
z={'seed':1717,'trials':0,'unary_admitted':0,'joint_impossible':0,'arc_absent':0}
for n in range(2,8):
    for _ in range(100):
        w=[(rng.randint(0,i),rng.randint(i,n-1)) for i in range(n)]
        a,b,c=check(w)
        z['trials']+=1;z['unary_admitted']+=a;z['joint_impossible']+=b;z['arc_absent']+=len(c)
        if c and 'example' not in z:z['example']=[w,c]
print(z)
Path(__file__).with_name('hall.json').write_text(json.dumps(z,indent=2))
