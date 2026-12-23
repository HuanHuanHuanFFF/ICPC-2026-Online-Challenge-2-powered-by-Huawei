"""Preregistered independent synthetic holdouts, never used for per-instance implementation tuning."""
from pathlib import Path
import hashlib,json,random,math
P=Path('inputs/h10-independent')
P.mkdir(exist_ok=False)
variants=[('wide-dag',358),('pinned-cross',441),('fee-twist',413),('risk-balance',477),('mixed-tilt',486),('narrow-zip',396)]
seeds=[3134462063,7312331037,9873710363,4082730471,5980183007,7730313819,2500609607,4598971867,1396710289,9710231009,8012041081,6029151139]
def C(a,V,L):
    total=0
    for x in a:
       _,o,p,q=V[x-1];total+=L*p+o*q;L+=o
    return total
def word(a):return ' '.join(map(str,a))
meta=[]
for t,(family,size0) in enumerate(variants):
 for arm in range(2):
    seed=seeds[t*2+arm];R=random.Random(seed)
    n=size0+arm*5
    ids=list(range(1,n+1));base=ids.copy();R.shuffle(base)
    rank={x:i for i,x in enumerate(base,1)}
    groups=R.randrange(7,24)
    mark={x:R.randrange(groups)for x in ids}
    taste=[[R.randrange(-23,41) for j in range(groups)]for i in range(groups)]
    V=[]
    L=R.randrange(3,3199)
    for x in ids:
       p=R.randrange(400,10000)
       if family=='narrow-zip':
          p=4;o=97*rank[x]+R.randrange(0,25)
       elif family in ('fee-twist','mixed-tilt'):
          o=min(50000,max(0,p*(20+(rank[x]*19)%24)//8+R.randrange(-4300,5800)))
       else:o=R.randrange(0,50001)
       V.append((R.randrange(15,85),o,p,R.randrange(1,10000)))
    arcs=set()
    for u in range(1600 if family in ('wide-dag','mixed-tilt')else 700):
       i,j=sorted(R.sample(range(n),2))
       if family=='narrow-zip' and (j-i<=2 or u%3==0):continue
       if family=='pinned-cross' and u%3 and abs(j-i)>n//6:continue
       arcs.add((base[i],base[j]))
    W=[]
    for x in ids:
       i=rank[x]
       if family=='narrow-zip':
          l=max(1,i-R.choice((0,1,2,3)));r=min(n,i+R.choice((0,1,2,3)))
       elif family=='pinned-cross' and i%17 in (2,11):
          l=r=i
       elif family=='risk-balance':
          l=R.randrange(1,i+1);r=R.randrange(i,n+1)
       else:
          l=max(1,i-R.randrange(n//13,n//2+1))
          r=min(n,i+R.randrange(n//13,n//2+1))
       W.append((l,r))
    G=[];risk=[]
    for x in ids:
       g=[];r=[]
       for y in ids:
          if family=='risk-balance':
             gg=R.randrange(25,101);rr=R.randrange(1001)
             if (mark[x]-mark[y])%groups<3:rr=max(0,rr-380)
          elif family=='narrow-zip':
             gg=R.randrange(101);rr=R.randrange(1001)
          else:
             gg=max(0,min(100,R.randrange(11,89)+taste[mark[x]][mark[y]]));rr=R.randrange(1001)
          g.append(gg);r.append(f'{rr/1000:.3f}')
       G.append(g);risk.append(r)
    cost=C(base,V,L)
    B=cost if arm==0 else min(10**15,cost+max(1,cost//500))
    if family=='narrow-zip':
       B=cost+(12 if arm==0 else 184)
    assert B<=10**15 and cost<=B and len(arcs)<=5000 and max(x[1]for x in V)<=50000
    f=P/f'{family}-{arm}.in'
    f.write_text('\n'.join(map(word,[(n,L,B),*V,*G,*risk,(len(arcs),),*sorted(arcs),*W]))+'\n')
    meta.append(dict(family=family,seed=seed,n=n,path=str(f),sha256=hashlib.sha256(f.read_bytes()).hexdigest(),
                     # Archive only a fingerprint of the known feasible word, never pass it to solvers.
                     reference_hash=hashlib.sha256(word(base).encode()).hexdigest(),budget=B,known_feasible_cost=cost))
j=dict(title='H10 independent prespecified synthetic cases',seeds=seeds,cases=meta,heldout='Do not use these inputs to select per-case algorithm behavior or to tune test constants.')
(P/'manifest.json').write_text(json.dumps(j,indent=2)+'\n');print(len(meta))
