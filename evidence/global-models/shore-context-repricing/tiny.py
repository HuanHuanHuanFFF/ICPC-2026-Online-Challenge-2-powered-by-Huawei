from pathlib import Path
import tempfile,subprocess,random,itertools,math,json,hashlib,sys
E=Path(sys.argv[1]).resolve();r=random.Random(822117);T=Path(tempfile.mkdtemp());ng=150;nums={'queries':0,'all_raw_shores':0,'native_geometry':0,'affordable':0,'native_impossible':0}
for _ in range(ng):
 n=r.randrange(3,10);U=list(range(n));a=r.sample(U,n);ix=lambda x:a.index(x);dag=[(x,y)for x,y in itertools.permutations(a,2)if ix(x)<ix(y)and r.random()<.14];O=[r.randrange(40)for x in a];P=[r.randrange(1,18)for x in a];q=[r.randrange(1,21)for x in a];Q=[r.randrange(40)for x in a];G=[[r.randrange(101)for x in a]for y in a];R=[[r.randrange(1001)for x in a]for y in a];win=[(ix(x)-r.randrange(ix(x)+1),ix(x)+r.randrange(n-ix(x)))for x in U]
 def calc(p):
  c=sum(P[x]*(7+sum(O[y]for y in p[:i]))+O[x]*q[x]for i,x in enumerate(p));g=1000*sum(G[x][y]for x,y in zip(p,p[1:]));risk=sum(R[x][y]for x,y in zip(p,p[1:]));return c,g,risk
 base=calc(a);Budget=base[0]+r.choice([0,0,1,15,999999]);X=sum(Q)*1000+base[1];cost0=lambda p:100*(1000*sum(Q)+p[1])/(1000*sum(Q)+100000*(n-1))*math.exp(-p[0]/Budget-p[2]/500000)
 raw=f'{n} 7 {Budget}\n'+''.join(f'{Q[x]} {O[x]} {P[x]} {q[x]}\n'for x in U)+''.join(' '.join(map(str,z))+'\n'for z in G)+''.join(' '.join(f'{v//1000}.{v%1000:03}'for v in z)+'\n'for z in R)+str(len(dag))+'\n'+''.join(f'{x+1} {y+1}\n'for x,y in dag)+''.join(f'{l+1} {h+1}\n'for l,h in win);(T/'in').write_text(raw);(T/'p').write_text(' '.join(str(x+1)for x in a));queries=[];allans=[]
 for k0 in range(8):
  k=r.randint(1,min(4,n));w=r.sample(U,k);e=[x for x in a if x not in w];buckets=[[]for _ in range(len(e)+1)];adj=[];nglog=0
  for mask in range(1<<len(e)):
   left=[x for t,x in enumerate(e)if mask>>t&1];right=[x for t,x in enumerate(e)if not mask>>t&1];seq=left+w+right;z=calc(seq);nums['all_raw_shores']+=1;adj.append(z[1]*500000-X*z[2])
   if any(seq.index(i)>seq.index(j)for i,j in dag):continue
   nglog+=1
   if not all(win[x][0]<=i<=win[x][1]for i,x in enumerate(seq)):continue
   buckets[len(left)].append(z);nums['native_geometry']+=1;nums['affordable']+=z[0]<=Budget
  for h,choices in enumerate(buckets):
   true=[z for z in choices if z[0]<=Budget];queries.append(f'{k} {h} '+' '.join(str(z+1)for z in w));allans.append((nglog,max(adj),len(choices),len(true),max(map(cost0,true),default=-1)))
 zz=subprocess.run([E,T/'in',T/'p','--query'],input='\n'.join(queries),text=True,capture_output=True,check=True)
 for aa,line in zip(allans,zz.stdout.splitlines(),strict=True):
  nglog,adj,geo,aff,best=aa;v=line.split();nums['queries']+=1
  if not nglog:assert v==['0'];nums['native_impossible']+=1;continue
  assert tuple(map(int,v[:4]))==(1,adj,geo,aff)and abs(float(v[-1])-best)<1e-10,(v,aa)
print(json.dumps(dict(graphs=ng,seed=822117,binary=hashlib.sha256(E.read_bytes()).hexdigest(),**nums)))
