from pathlib import Path
import sys,tempfile,random,itertools,subprocess,json,collections
R=random.Random(920111);E=Path(sys.argv[1]).resolve();T=Path(tempfile.mkdtemp());tests=words=wins=feas=0
for g in range(90):
 n=R.randint(4,7);a=R.sample(range(n),n);rt={x:i for i,x in enumerate(a)};D=[(x,y)for x,y in itertools.permutations(range(n),2) if rt[x]<rt[y]and R.random()<.15]
 W=[(R.randint(0,rt[x]),R.randint(rt[x],n-1)) for x in range(n)];O=[R.randint(0,20)for x in range(n)];P=[R.randint(1,20)for x in range(n)];Q=[R.randint(0,20)for x in range(n)]
 G=[[R.randint(0,100)for _ in range(n)]for i in range(n)];Z=[[R.randint(0,1000)for _ in range(n)]for i in range(n)];base=sum(P)+sum(O)
 def z(order):
  C=base+sum(O[x]*P[y]for i,x in enumerate(order)for y in order[i+1:]);gg=sum(G[x][y] for x,y in zip(order,order[1:]));rr=sum(Z[x][y]for x,y in zip(order,order[1:]));return C,gg*1000,rr
 orig=z(a);budget=orig[0]+R.randint(0,200);X=sum(Q)*1000+orig[1]
 data=f'{n} 1 {budget}\n'+''.join(f'{Q[x]} {O[x]} {P[x]} 1\n'for x in range(n))+''.join(' '.join(map(str,t))+'\n'for t in G)+''.join(' '.join(f'{x//1000}.{x%1000:03d}'for x in t)+'\n'for t in Z)+str(len(D))+'\n'+''.join(f'{x+1} {y+1}\n'for x,y in D)+''.join(f'{l+1} {h+1}\n'for l,h in W)
 (T/'in').write_text(data);(T/'a').write_text(' '.join(str(x+1)for x in a))
 feasible=[]
 for pi in itertools.permutations(range(n)):
  p={x:i for i,x in enumerate(pi)}
  if all(W[x][0]<=p[x]<=W[x][1]for x in p)and all(p[x]<p[y]for x,y in D):feasible.append((pi,p,z(pi)))
 qs=[];ans=[]
 hard=[]
 for pi in itertools.permutations(range(n)):
  p={x:i for i,x in enumerate(pi)}
  if all(p[x]<p[y] for x,y in D):hard.append((pi,p))
 queries=[]
 for t in range(16):
  u,v,x,y=R.sample(a,4);ext=[k for k in a if k not in (u,v,x,y)];masks=set()
  for pi,p in hard:
   if p[v]!=p[u]+1 or p[y]!=p[x]+1 or p[x]<=p[v]:continue
   for sm in range(1<<len(ext)):
    ff=[e for j,e in enumerate(ext)if sm>>j&1];rem=[e for e in ext if e not in ff]
    if [e for e in pi if e in rem]==rem:masks.add(tuple(sorted(ff)))
  best=min((len(s)for s in masks),default=99999)
  queries.append(f'{u+1} {v+1} {x+1} {y+1}');ans.append((u,v,x,y,ext,best,masks))
 p=subprocess.run([E,T/'in',T/'a','--query'],input='\n'.join(queries),text=True,capture_output=True,check=True)
 for line,(u,v,x,y,ext,best,masks) in zip(p.stdout.splitlines(),ans,strict=True):
  vv=line.split();kb,nf=map(int,vv[:2]);free=tuple(sorted(int(t)-1 for t in vv[2:2+nf]));assert kb==best and (kb==99999 or free in masks)
  if kb<=2:
   fixed=[k for k in ext if k not in free];vals=[]
   for pi,pp,zz in feasible:
    if pp[v]!=pp[u]+1 or pp[y]!=pp[x]+1 or pp[x]<=pp[v] or [e for e in pi if e in fixed]!=fixed:continue
    C,gg,rr=zz;vals.append(budget*(500000*(gg-orig[1])-X*(rr-orig[2]))-(C-orig[0])*500000*X);words+=1
   tar=max(vals,default=None);got=None if vv[-1]=='NA'else int(vv[-1]);assert tar==got;feas+=tar is not None;wins+=tar is not None and tar>0
  tests+=1
print(json.dumps(dict(graphs=90,queries=tests,geometric_bounded_domains=feas,literal_feasible_placements=words,positive_original_tangents=wins)))
