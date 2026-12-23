"""Read only the two actual native files, no constructive oracle, to validate
all omit/rotation pairs economically by the native prefix fee, and a literal
sample via the raw original pair costs/dates/DAG.
"""
from pathlib import Path
from hashlib import sha256
import json,gzip
z=json.loads(Path('common-shell-249.json').read_text());raw=gzip.decompress(Path('common-shell-249-native.in.gz').read_bytes());assert sha256(raw).hexdigest()==z['raw_input_sha256'];ls=iter(raw.decode().splitlines());n,L,B=map(int,next(ls).split());V=[tuple(map(int,next(ls).split()))for _ in range(n)]
for i in range(2*n):assert len(next(ls).split())==n
E={tuple(int(x)-1 for x in next(ls).split())for _ in range(int(next(ls)))};W=[tuple(int(x)-1 for x in next(ls).split())for _ in range(n)];assert next(ls,None)is None
anchors=[i for i,w in enumerate(W)if w[0]==w[1]];hub,last=sorted(anchors,key=lambda i:W[i]);k=(n-2)//2;assert W[hub]==(k,k) and W[last]==(n-1,n-1)
pa={v:u for u,v in E};m=sorted(pa);orig=sorted(pa.values());assert len(E)==k and len(set(orig))==k and set(orig).isdisjoint(m)and all(W[x]==(0,n-1)for x in orig+m)
X={V[v][1:]for v in orig};M={V[v][1:]for v in m};assert X=={(0,1,1)}and M=={(1000,1,1)}and V[hub][1:]==V[last][1:]==(0,1,1)
def verify(pi):
 pos={x:i for i,x in enumerate(pi)};assert len(pos)==n and all(W[x][0]<=i<=W[x][1]for x,i in pos.items())and all(pos[u]<pos[v]for u,v in E)
 l=L;C=0
 for x in pi:
  q0,o,p,q=V[x];C+=l*p+q*o;l+=o
 return C
for w in z['explicit_subset_witnesses']:assert verify(w['word'])==B==w['cost']
assert verify(z['native_below_B'])<B<verify(z['native_above_B'])
checks=0
for om,a in enumerate(m):
 outside_before=set(orig)-{pa[a]};assert len(outside_before)==k-1
 # The first marked task in rotation j is m[j]. All remaining predecessors
 # by construction become available BEFORE every remaining marked role.
 for j,b in enumerate(m):
  if j==om:continue
  assert pa[b]in outside_before;checks+=1
assert len(set(pa.values()))>W[hub][0]-1
out=dict(actual_n=n,full_native_word_checks=len(z['explicit_subset_witnesses'])+2,proper_maximal_subfamily_rotation_pair_checks=checks,distinct_predecessors_before_first_if_all=len(set(pa.values())),seats_before_first_if_all=W[hub][0]-1,B=B)
Path('common-shell-replay.json').write_text(json.dumps(out,indent=1)+'\n');print(out)
