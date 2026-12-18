"""Independent exact displacement bounds from optional inversions of each task."""
from pathlib import Path
import itertools,random,json
from fractions import Fraction
R=random.Random(60913805779)
D=Path('evidence/smith-rank-proof');D.mkdir(exist_ok=True,parents=True)
def calc(a,v):
 z=1;cost=0
 for x in a:
    O,p=v[x];cost+=z*p+O;z+=O
 return cost
def bounds(a,v,U,B):
 base={x:i+1 for i,x in enumerate(a)}
 D=lambda x,y:v[y][0]*v[x][1]-v[x][0]*v[y][1]
 slack=B-calc(a,v)-sum(D(x,y)for x,y in U)
 left={x:[]for x in a};right={x:[]for x in a}
 for x,y in itertools.combinations(a,2):
    d=D(x,y);assert d>=0
    if (x,y)in U:base[x]+=1;base[y]-=1
    elif d<=slack:right[x].append(d);left[y].append(d)
 def maxnum(z):
    c=0
    for i,w in enumerate(sorted(z)):
       c+=w
       if c>slack:return i
    return len(z)
 return {x:(base[x]-maxnum(left[x]),base[x]+maxnum(right[x]))for x in a},        {x:(base[x]-len(left[x]),base[x]+len(right[x]))for x in a}
cases=0;total=0;changed=0;strict=0;positions=0
for _ in range(440):
 n=R.randrange(3,8);v=[(R.randrange(100),R.randrange(1,21))for x in range(n)]
 a=sorted(range(n),key=lambda x:(Fraction(*v[x]),x))
 sol=a[:];R.shuffle(sol);pos={x:i+1 for i,x in enumerate(sol)}
 U={(x,y)for x,y in itertools.combinations(a,2)if pos[y]<pos[x]and R.random()<.2}
 B=calc(sol,v)
 rank,pair=bounds(a,v,U,B)
 changed+=rank!=pair
 for p in itertools.permutations(a):
    position={x:i+1 for i,x in enumerate(p)}
    if not all(position[y]<position[x]for x,y in U):continue
    if calc(p,v)<=B:
       assert all(lo<=position[x]<=hi for x,(lo,hi)in rank.items())
       positions+=n;total+=1
 cases+=1
v=[(1,1),(2,1),(2,1),(2,1)];a=list(range(4));B=calc(a,v)+1
rank,pair=bounds(a,v,set(),B)
assert rank[0]==(1,2)and pair[0]==(1,4)
result=dict(domains=cases,legal_orders=total,task_windows_verified=positions,strictly_tighter_than_pair_only=changed,
    simple_witness=dict(n=4,min_cost=calc(a,v),budget=B,first_ratio_task_rank_interval=rank[0],pair_only_interval=pair[0]),
    scope='safe individual necessary interval, not a sufficient joint condition')
(D/'summary.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result),flush=True)
