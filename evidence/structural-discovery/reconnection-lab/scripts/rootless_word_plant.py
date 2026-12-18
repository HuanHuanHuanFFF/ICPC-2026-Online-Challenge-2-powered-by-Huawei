"""Native original input only, prove one high arc's legal launch lies far away."""
import json
from paths import BUILD
from bench import sha
from judge import Instance
n=500;x=n-4;y=n-3
A=[a for a in range(1,n+1)if a not in (x,y)]+[x,y]
goal=set(zip(A,A[1:]));B=n+3;q=BUILD/'inputs'/'rootless-word-500'
def row(a):return ' '.join(map(str,a))+'\n'
with q.with_suffix('.in').open('w')as f:
 f.write(row((n,1,B)))
 for i in range(1,n+1):f.write(row((1,int(i in (x,y)),1,1)))
 for i in range(1,n+1):f.write(row([100 if (i,j)==(x,y) else 70 if(i,j)in goal else 0 for j in range(1,n+1)]))
 for _ in range(n):f.write(row([0]*n))
 f.write(row([n-3]))
 for i,j in zip(A,A[1:]):
  if i not in (x,y)and j not in(x,y):f.write(row((i,j)))
 for i in range(n):f.write(row((1,n)))
J=Instance(q.with_suffix('.in'));v=J.judge(row(A).encode());assert v['valid']and v['cost']==B
data=dict(n=n,B=B,unconditioned_fee_min=B,required_original_arc=[x,y],
 only_feasible_start=n-1,truth=v,inputSHA=sha(q.with_suffix('.in')))
q.with_suffix('.json').write_text(json.dumps(data,indent=2)+'\n');print(data)
