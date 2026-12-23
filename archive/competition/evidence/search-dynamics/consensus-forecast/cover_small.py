from pathlib import Path
import itertools,random,subprocess,tempfile,sys,json
r=random.Random(20261219);B=Path(sys.argv[1]).resolve();d=Path(tempfile.mkdtemp());checks=orig=full=pos=has_k=clocks=0
for n in range(3,8):
 for rep in range(22):
  U=tuple(range(n));a=tuple(r.sample(U,n));b=tuple(r.sample(U,n))
  P={(x,y) for x,y in itertools.permutations(U,2) if a.index(x)<a.index(y) and b.index(x)<b.index(y)}
  D={e for e in sorted(P) if r.random()<.30}; interval=[(r.randrange(min(a.index(x),b.index(x))+1),r.randrange(max(a.index(x),b.index(x)),n)) for x in U]
  schedules=[]
  for z in itertools.permutations(U):
   p={x:i for i,x in enumerate(z)}
   if not all(p[x]<p[y] for x,y in D):continue
   inv={(x,y) for x,y in P if p[x]>p[y]};in_window=all(interval[x][0]<=p[x]<=interval[x][1]for x in U)
   schedules.append((z,inv,in_window))
  f=d/'a.in';fa=d/'p';fb=d/'q';fa.write_text(' '.join(str(x+1) for x in a));fb.write_text(' '.join(str(x+1) for x in b))
  f.write_text(f'{n} 1 {n}\n'+n*'1 0 1 1\n'+2*n*(' '.join(['0']*n)+'\n')+f'{len(D)}\n'+''.join(f'{x+1} {y+1}\n'for x,y in D)+''.join(f'{x+1} {y+1}\n'for x,y in interval))
  queries=[];targets=[]
  for i in range(12):
   k=r.randint(1,min(5,n));s=r.randint(0,n-k);w=tuple(r.sample(U,k)) if i%2 else r.choice(schedules)[0][s:s+k]
   oo=sorted(set(U)-set(w));best=n+1;real=[];coverchoices=[]
   for z,inv,win in schedules:
    start=z.index(w[0])
    if z[start:start+k]!=w:continue
    remain={(x,y) for x,y in inv if x not in w and y not in w}
    if not remain and win:real.append(start)
    coverchoices.append(remain)
   for h in range(len(oo)+1):
    if any(all(x in frees or y in frees for x,y in pair)for frees in itertools.combinations(oo,h) for pair in coverchoices):best=h;break
   targets.append((best,real,coverchoices,s));queries.append(f'{s} {k} '+' '.join(str(x+1)for x in w))
  q=subprocess.run([str(B),f,fa,fb],input='\n'.join(queries),text=True,capture_output=True,check=True)
  for (best,real,choices,s),line in zip(targets,q.stdout.splitlines(),strict=True):
   bad,links,nu,near,ct,*cover=map(int,line.split());cover={x-1 for x in cover};assert bool(bad)==(best>n)
   if not bad:
    assert nu==best,(a,b,D,best,nu);assert any(all(x in cover or y in cover for x,y in pairs)for pairs in choices);pos+=1;has_k+=int(nu>0)
    clocks+=len(set(real));assert near==(min(real,key=lambda t:(abs(s-t),t))if real else -1)
   checks+=1
  orig+=len(schedules);full+=len(list(itertools.permutations(U)))
print(json.dumps(dict(fixed_templates=checks,tested_native_perms=orig,perms_before_D_filter=full,viable_without_windows=pos,positive_cover=has_k,feasible_raw_clock_positions=clocks),sort_keys=True))
