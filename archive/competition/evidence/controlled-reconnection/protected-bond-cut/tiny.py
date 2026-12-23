import itertools,random,sys,tempfile,subprocess,json
from pathlib import Path
E=Path(sys.argv[1]).resolve();r=random.Random(611017);T=Path(tempfile.mkdtemp());tested=feasible=orders=templates=0
for g in range(100):
 n=r.randrange(3,8);U=list(range(n));a=r.sample(U,n);ra={x:i for i,x in enumerate(a)};dag=[(x,y)for x,y in itertools.permutations(U,2)if ra[x]<ra[y]and r.random()<.28]
 G=[[r.randrange(101)for j in U]for i in U];R=[[r.randrange(1001)for j in U]for i in U];Q=[r.randrange(101)for i in U];X=(sum(Q)+sum(G[x][y]for x,y in zip(a,a[1:])))*1000
 raw=f'{n} 1 {n}\n'+''.join(f'{x} 0 1 1\n'for x in Q)+''.join(' '.join(map(str,row))+'\n'for row in G)+''.join(' '.join(f'{y//1000}.{y%1000:03d}'for y in row)+'\n'for row in R)+f'{len(dag)}\n'+''.join(f'{x+1} {y+1}\n'for x,y in dag)+n*f'1 {n}\n'
 (T/'in').write_text(raw);(T/'p').write_text(' '.join(str(x+1)for x in a))
 valid=[]
 for p in itertools.permutations(U):
  pos={x:i for i,x in enumerate(p)}
  if all(pos[x]<pos[y]for x,y in dag):valid.append((p,pos,{(u,v)for u,v in zip(a,a[1:]) if pos[v]!=pos[u]+1}))
 orders+=len(valid);q=[];res=[]
 for i in range(12):
  k=r.randint(1,min(4,n));w=r.sample(U,k)
  for mode in (0,1):
   q.append(f'{k} {mode} '+' '.join(str(x+1)for x in w))
   totals=[];ext=[]
   for p,pos,miss in valid:
    if any(pos[y]!=pos[x]+1 for x,y in zip(w,w[1:])):continue
    wt=lambda x,y:1 if not mode else 1+500000*1000*G[x][y]+X*(1000-R[x][y]);totals.append(sum(wt(x,y)for x,y in miss));ext.append(sum(wt(x,y)for x,y in miss if x not in w and y not in w));templates+=1
   res.append((min(ext,default=-1),min(totals,default=-1)))
 z=subprocess.run([E,T/'in',T/'p','--query'],input='\n'.join(q),text=True,capture_output=True,check=True)
 for expected,row in zip(res,z.stdout.splitlines(),strict=True):
  ok,exc,all_loss,ct=map(int,row.split());assert (exc,all_loss)==expected and bool(ok)==(exc>=0);tested+=1;feasible+=ok
print(json.dumps(dict(graphs=100,queries=tested,native_permutations=orders,raw_word_placements=templates,feasible=feasible)))
