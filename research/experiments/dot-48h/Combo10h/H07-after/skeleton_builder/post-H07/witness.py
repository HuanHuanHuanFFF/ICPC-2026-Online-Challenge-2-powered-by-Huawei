from itertools import permutations
from pathlib import Path
n=10
mov=(2,5,8)
best=(8,2,5)
W={}
for t in range(1,n):W[t,t+1]=70
for t,x in zip(mov,best):W[t-1,x]=100;W[x,t+1]=100
def get(order):
 a=list(range(n+1))
 for t,x in zip(mov,order):a[t]=x
 return sum(W.get((a[t],a[t+1]),0) for t in range(1,n)),a[1:]
sc={v:get(v)[0] for v in permutations(mov)}
assert sc[mov]==630
assert len([v for v in sc if sum(x!=y for x,y in zip(v,mov))==2])==3
assert max(sc[v] for v in sc if sum(x!=y for x,y in zip(v,mov))==2)<sc[mov]
assert max(sc,key=sc.get)==best and sc[best]==810
p=[f'{n} 1 1000']+['1 1 1 1']*n
p+=[' '.join(str(W.get((x,y),0)) for y in range(1,n+1)) for x in range(1,n+1)]
p+=[' '.join(['0']*n)]*n
p+=['0']+[('1 10' if x in mov else f'{x} {x}') for x in range(1,n+1)]
Path('antichain-fixture.in').write_text('\n'.join(p)+'\n')
print(sc)
