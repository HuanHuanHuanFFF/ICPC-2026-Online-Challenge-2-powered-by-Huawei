"""Prespecified public-domain miniature: a one-pin flow mismatch, two compensators with equal feasibility but unequal edges."""
from pathlib import Path
import struct,itertools,json
D=Path(__file__).resolve().parents[1];out=D/'tests';n=5
p=[1,2,3,4,5];low=[1,4,3,2,5];opt=[2,5,3,1,4];S=[[10]*(n+1)for _ in range(n+1)]
for a,b in zip(p,p[1:]):S[a][b]=70
for a,b in zip(low,low[1:]):S[a][b]=1
for a,b in zip(opt,opt[1:]):S[a][b]=100
items=['0 1 1 1']*n;g=[' '.join(map(str,S[x][1:]))for x in range(1,n+1)];R=[' '.join(['0']*n)]*n
(out/'gate.in').write_text('\n'.join([f'{n} 1 1000',*items,*g,*R,'0','1 5','1 5','3 3','1 5','1 5'])+'\n');(out/'gate.pre').write_bytes(struct.pack('<d10i',1.0,*p,*low))
def arcs(w):q=[0,*w,0];return set(zip(q,q[1:]))
def score(w):return sum(S[x][y] for x,y in zip(w,w[1:]))
V=[list(w)for w in itertools.permutations(p)if w[2]==3];seed=(2,5)
single=[w for w in V if seed in arcs(w) and [x for x in w if x not in seed]==[1,3,4]]
closed=[w for w in V if arcs(w)<=arcs(p)|arcs(low)]
pay=[w for w in V if seed in arcs(w) and [x for x in w if x not in {1,2,5}]==[3,4]]
best=max(score(q)for q in pay);d=dict(old_score_units=score(p),low_score_units=score(low),oracle_best_units=max(map(score,V)),two_parent_words=closed,two_parent_max=max(map(score,closed)),anchor_only_words=single,responsibility1_words=pay,responsibility1_best=best,novel=sorted(arcs(opt)-(arcs(p)|arcs(low))))
assert not single and best==400 and score(p)==280 and score(low)==202 and max(map(score,closed))==280 and opt in pay
(out/'gate-proof.json').write_text(json.dumps(d,indent=2)+'\n');print(d)
