from pathlib import Path
import hashlib,json,random
base=Path(__file__).resolve().parent
dest=base/'frozen';dest.mkdir(exist_ok=True)
index=[]
def dec(x):return f'{x//1000}.{x%1000:03d}'
for f, family in enumerate(('diffuse','chainbraid','blockseams','windowtrade','riskprice','exactbudget')):
  for j,n in enumerate((160,389,500,479)):
    seed=73194237+f*9001+j*703
    z=random.Random(seed)
    perm=list(range(n));z.shuffle(perm)
    pos={x:i for i,x in enumerate(perm)}
    nodes=[(z.randrange(100001),z.randrange(50001),z.randrange(1,10001),z.randrange(1,10001)) for _ in perm]
    if f==5:nodes=[(a,p*z.randrange(1,50),p,q) for a,o,p,q in nodes]
    if f==5:
      perm.sort(key=lambda x:nodes[x][1]//nodes[x][2]);pos={x:i for i,x in enumerate(perm)}
    L=10561+j*123
    cost=sum(o*q+L*p for _,o,p,q in nodes)+sum(nodes[x][1]*nodes[y][2] for i,x in enumerate(perm) for y in perm[i+1:])
    rings=[z.randrange(8) for _ in perm]
    edges=set()
    for i,x in enumerate(perm):
      for _ in range([2,5,3,2,1,2][f]):
        if i+1<n:
          y=z.randrange(i+1,min(n,i+1+(59 if f==1 else n)));edges.add((x,perm[y]))
    E=[];R=[]
    for x in range(n):
      e=[];r=[]
      for y in range(n):
        s=z.randrange(100001)
        if f==2 and rings[x]!=rings[y]:s//=6
        if f==1 and (pos[y]-pos[x])%27==1:s=95000+s//20
        e.append(dec(s))
        r.append(dec(z.randrange(1001) if f!=4 else min(1000,s//112+z.randrange(101))))
      E.append(' '.join(e));R.append(' '.join(r))
    b=cost if f==5 else min(10**15,cost+int(cost*[.07,.03,.01,.02,.09][f]))
    w=[]
    for t in range(n):
      i=pos[t]+1
      left,right=(n,n) if f in (0,3,4) else (max(3,n//7),max(3,n//9))
      if f==3:left=z.randint(2,28);right=z.randint(2,28)
      w.append(f'{max(1,i-left)} {min(n,i+right)}')
    p=dest/f'{family}-{j}.in'
    data='\n'.join([f'{n} {L} {b}',*[f'{dec(a)} {o} {price} {q}' for a,o,price,q in nodes],*E,*R,str(len(edges)),*[f'{x+1} {y+1}' for x,y in sorted(edges)],*w])+'\n'
    p.write_text(data)
    index.append(dict(file=p.name,sha256=hashlib.sha256(p.read_bytes()).hexdigest(),seed=seed,group='pressure' if f==5 else 'holdout',family=family,n=n))
(base/'freeze.json').write_text(json.dumps(index,indent=2)+'\n')
