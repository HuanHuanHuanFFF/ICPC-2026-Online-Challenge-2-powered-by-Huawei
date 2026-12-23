"""Designed micro family to exercise positive matching sizes, not representative frequency."""
import subprocess,sys,random,itertools,collections,tempfile,json
from pathlib import Path
rng=random.Random(633902);X=Path(sys.argv[1]).resolve();d=Path(tempfile.mkdtemp());bins=collections.Counter();words=matches=0
for g in range(160):
 n=rng.randrange(5,9);U=list(range(n));inside=[0,n-1]
 if g%4==1:inside.insert(1,n-2)
 ext=[x for x in U if x not in inside];rng.shuffle(ext);na=len(ext)//2
 A=set(ext[:na]);B=set(ext[na:na+(1 if g%7==0 else len(ext)-na)]);M=[x for x in U if x not in (0,n-1)]
 p=[0]+rng.sample(M,len(M))+[n-1];q=[0]+rng.sample(M,len(M))+[n-1]
 D={(0,a)for a in A}|{(b,n-1)for b in B};P={(x,y)for x,y in itertools.permutations(U,2) if p.index(x)<p.index(y) and q.index(x)<q.index(y)}
 for x,y in sorted(P):
  if x in ext and y in ext and (x in A)==(y in A) and rng.random()<.22:D.add((x,y))
 def mk(tt):return ' '.join(str(x+1)for x in tt)
 (d/'p').write_text(mk(p));(d/'q').write_text(mk(q)); (d/'in').write_text(f'{n} 1 {n}\n'+'1 0 1 1\n'*n+(' '.join(['0']*n)+'\n')*(2*n)+f'{len(D)}\n'+''.join(f'{x+1} {y+1}\n'for x,y in D)+f'1 {n}\n'*n)
 mat=subprocess.run([X,d/'in',d/'p',d/'q'],input=f'{len(B)} {len(inside)} '+mk(inside)+'\n',text=True,capture_output=True,check=True).stdout.split()
 invalid,edges,mu,near,ct,*cov=map(int,mat);assert not invalid
 patterns=set();lenext=len(ext)
 for order in itertools.permutations(ext):
  for s in range(lenext+1):
   zs=list(order[:s])+inside+list(order[s:]);rr={x:i for i,x in enumerate(zs)}
   if any(rr[x]>=rr[y] for x,y in D):continue
   inv=tuple((1<<x)|(1<<y)for x,y in sorted(P) if x in ext and y in ext and rr[x]>rr[y]);patterns.add(inv);words+=1
 win=min(fmask.bit_count() for fmask in range(1<<n) if any(all(fmask&bits for bits in pattern)for pattern in patterns))
 ff=sum(1<<(x-1)for x in cov);assert win==mu and any(all(ff&bits for bits in pattern)for pattern in patterns);bins[mu]+=1;matches+=edges
print(json.dumps({'graphs':sum(bins.values()),'clock_free_witnesses':words,'K_edges':matches,'minimum_external_recruits_distribution':dict(bins)},sort_keys=True))
