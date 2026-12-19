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
 for h in range(22):
  u,v=R.sample(a,2);c=R.sample([x for x in a if x not in (u,v)],R.randint(0,min(n-2,4)));fee=[1,2,0][h%3];fixed=[x for x in a if x not in (set(c)|{u,v})];sc={}
  for pi,p,vals in feasible:
   if p[v]!=p[u]+1 or fixed!=[x for x in pi if x in fixed]:continue
   C,gg,rr=vals;t=(budget*(500000*(gg-orig[1])-X*(rr-orig[2]))if fee else 0)-(C-orig[0])*(fee*500000*X if fee else 1)
   sc[pi]=t;words+=1
  qs.append(f'{u+1} {v+1} {len(c)} {fee} '+' '.join(str(x+1)for x in c));ans.append(sc)
 p=subprocess.run([E,T/'in',T/'a','--query'],input='\n'.join(qs),text=True,capture_output=True,check=True)
 for r,sc in zip(p.stdout.splitlines(),ans,strict=True):
  on,val,*ids=r.split();assert bool(int(on))==bool(sc)
  if sc:feas+=1;word=tuple(int(x)-1 for x in ids);assert sc[word]==max(sc.values())==int(val);wins+=int(int(val)>0)
  tests+=1
print(json.dumps(dict(graphs=90,query_tests=tests,feasible=feas,literal_feasible_candidates=words,positive_integer_optima=wins)))
