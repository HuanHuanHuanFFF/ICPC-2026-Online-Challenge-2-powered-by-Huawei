import itertools as it,random,subprocess,tempfile,json,sys
from pathlib import Path
rng=random.Random(50022911)
B=Path(sys.argv[1]).resolve();tp=tempfile.TemporaryDirectory();d=Path(tp.name)
checks=raw=words=wit=0; badgraph=0
for g in range(120):
 n=rng.randint(3,7);U=tuple(range(n));sh=lambda:tuple(rng.sample(U,n));a,b=sh(),sh();pa={x:i for i,x in enumerate(a)};pb={x:i for i,x in enumerate(b)}
 P={(u,v) for u in U for v in U if pa[u]<pa[v] and pb[u]<pb[v]}
 D={uv for uv in sorted(P) if rng.random()<.22}
 W=[(rng.randrange(min(pa[x],pb[x])+1),rng.randrange(max(pa[x],pb[x]),n)) for x in U]
 legal=[]
 for order in it.permutations(U):
  pos={x:i for i,x in enumerate(order)}
  if all(W[x][0]<=pos[x]<=W[x][1] for x in U) and all(pos[u]<pos[v] for u,v in D):legal.append((order,{(u,v) for u,v in P if pos[u]>pos[v]}))
 inp=f'{n} 1 100000\n'+('1 0 1 1\n'*n)+(' '.join(['0']*n)+'\n')*(2*n)+str(len(D))+'\n'+''.join(f'{x+1} {y+1}\n' for x,y in D)+''.join(f'{x+1} {y+1}\n' for x,y in W)
 (d/'in').write_text(inp);(d/'a').write_text(' '.join(str(x+1) for x in a));(d/'b').write_text(' '.join(str(x+1) for x in b))
 q=[];targets=[]
 for z in range(12):
  k=rng.randrange(1,min(n,5)+1);s=rng.randrange(n-k+1)
  w=tuple(rng.sample(U,k)) if z%2 else rng.choice(legal)[0][s:s+k]
  target=0
  for p,iv in legal:
   if p[s:s+k]!=w:continue
   for m in range(1<<k):
    F={w[t] for t in range(k) if m>>t&1}
    if all(x in F or y in F for x,y in iv):target|=1<<m
  targets.append((target,w,s));q.append(f"{s} {k} "+' '.join(str(x+1) for x in w))
 p=subprocess.run([str(B),str(d/'in'),str(d/'a'),str(d/'b'),'--witness'],input='\n'.join(q),text=True,capture_output=True,check=True)
 assert len(p.stdout.splitlines())==len(targets)
 for (target,w,s),r in zip(targets,p.stdout.splitlines()):
  bits,best,*extra=map(int,r.split());assert bits==target,(g,s,w,bits,target)
  if target:
   mask,*p=extra;p=tuple(x-1 for x in p);assert p[s:s+len(w)]==w and mask.bit_count()==best and target>>mask&1
   iv=dict(legal)[p];F={w[t] for t in range(len(w)) if mask>>t&1};assert all(x in F or y in F for x,y in iv);wit+=1
  checks+=1<<len(w);words+=1
 raw+=len(legal)
print(json.dumps({'graphs':120,'directly_enumerated_native_legal':raw,'fixed_clock_words':words,'free_name_mask_tests':checks,'independently_valid_witnesses':wit},sort_keys=True))
