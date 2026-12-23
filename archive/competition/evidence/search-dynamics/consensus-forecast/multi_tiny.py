import sys,subprocess,random,tempfile,itertools,json,collections
from pathlib import Path
rng=random.Random(2356061219);B=Path(sys.argv[1]).resolve();D=Path(tempfile.mkdtemp());counts=collections.Counter();tested=valid=invalid=raw=total=chains=0
for stage in ['uniform','crossed']:
 for g in range(80):
  n=rng.randint(5,8);U=list(range(n));A=rng.sample(U,n);B2=rng.sample(U,n)
  if stage=='uniform':
   P={(u,v) for u,v in itertools.permutations(U,2) if A.index(u)<A.index(v) and B2.index(u)<B2.index(v)}
   E={i for i in sorted(P) if rng.random()<.21}
  else:
   # Force two disjoint pivot markers around chronologically reversed opportunity groups.
   z,w=0,1;aux=U[2:];A=[w]+rng.sample(aux,len(aux))+[z];B2=[w]+rng.sample(aux,len(aux))+[z]
   P={(u,v) for u,v in itertools.permutations(U,2) if A.index(u)<A.index(v) and B2.index(u)<B2.index(v)}
   E={(w,v)for v in aux[:len(aux)//2]}|{(u,z) for u in aux[len(aux)//2:]}
  T=[]
  for pi in itertools.permutations(U):
   rank={x:i for i,x in enumerate(pi)}
   if all(rank[u]<rank[v] for u,v in E):T.append((pi,rank))
  raw+=len(T);(D/'a').write_text(' '.join(str(v+1)for v in A));(D/'b').write_text(' '.join(str(v+1)for v in B2))
  (D/'raw').write_text(f'{n} 1 {n}\n'+n*'1 0 1 1\n'+2*n*(' '.join(['0']*n)+'\n')+str(len(E))+'\n'+''.join(f'{u+1} {v+1}\n'for u,v in E)+f'1 {n}\n'*n)
  qs=[];answers=[]
  for q in range(5):
   pi=rng.choice(T)[0] if q%2 else rng.sample(U,n);k=rng.randrange(2,min(4,n)+1)
   if stage=='crossed' and q==0:W=[(0,),(1,)]
   else:
    starts=sorted(rng.sample(range(n),k));W=[]
    for j,s in enumerate(starts):
     h=(n if j==k-1 else starts[j+1])-s;W.append(tuple(pi[s:s+min(h,rng.randrange(1,3))]))
   mk=set().union(*W);ext=sorted(set(U)-mk);costs=[]
   for word,rr in T:
    if not all(all(rr[w[t]]==rr[w[0]]+t for t in range(len(w))) for w in W):continue
    if not all(rr[x[-1]]<rr[y[0]] for x,y in zip(W,W[1:])):continue
    inv=tuple((1<<u)|(1<<v) for u,v in sorted(P) if u in ext and v in ext and rr[u]>rr[v]);costs.append(inv)
   legalmasks=set()
   patterns=set(costs)
   for sm in range(1<<len(ext)):
    F=sum(1<<ext[j] for j in range(len(ext)) if sm>>j&1)
    if any(all(bits&F for bits in inv)for inv in patterns):legalmasks.add(F)
   opt=min((x.bit_count()for x in legalmasks),default=-1)
   qs.append(str(len(W))+' '+' '.join(str(len(w))+' '+' '.join(str(x+1)for x in w) for w in W));answers.append((W,ext,opt,legalmasks))
  cmd=subprocess.run([B,D/'raw',D/'a',D/'b','--witness'],input='\n'.join(qs),text=True,capture_output=True,check=True);tested+=len(qs)
  for (W,ext,opt,fs),row in zip(answers,cmd.stdout.splitlines(),strict=True):
   parts=row.split();assert int(parts[0])==opt,(row,opt,W,A,B2,E)
   if opt<0:invalid+=1;continue
   valid+=1;counts[opt]+=1
   p=parts.index('T');i=parts.index('W');j=parts.index('H');keep={int(v)-1 for v in parts[p+1:i]};word=tuple(int(v)-1 for v in parts[i+1:j]);r={x:t for t,x in enumerate(word)}
   assert sum(1<<x for x in ext if x not in keep) in fs and len(keep)==len(ext)-opt
   assert set(word)==set(U) and all(r[u]<r[v]for u,v in E) and all(r[u]<r[v]for u,v in P if u in keep and v in keep)
   assert all(all(r[w[t]]==r[w[0]]+t for t in range(len(w)))for w in W)and all(r[u[-1]]<r[v[0]]for u,v in zip(W,W[1:]));total+=1
   chains+=int(int(parts[2])>=3)
print(json.dumps(dict(graphs=160,original_D_permutations=raw,queried_templates=tested,valid=valid,impossible=invalid,minimum_release=dict(counts),independently_checked_serialized_witnesses=total,length3plus_chains=chains),sort_keys=True))
