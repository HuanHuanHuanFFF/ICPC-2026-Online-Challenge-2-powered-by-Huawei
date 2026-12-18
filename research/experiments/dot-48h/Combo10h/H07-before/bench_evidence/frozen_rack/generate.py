import hashlib,json,random,sys
from pathlib import Path
sys.path.insert(0,'..')
from judge import Instance
p=Path('inputs');p.mkdir(exist_ok=False)
def dec(v):return f'{v//1000}.{v%1000:03d}'
out=[]
for f,typ in enumerate(('signedprice','riskdisagreement','alternatingfork','tightcomb')):
 for j,n in enumerate((261,447)):
  if f==1:continue
  seed=24008228877+977321*f+264737*j
  rng=random.Random(seed)
  P=[rng.randrange(80,10001) for _ in range(n)]
  cons=[rng.randrange(1,10001) for _ in range(n)]
  bands=[rng.randrange(8)for _ in range(n)]
  P0=min(P)
  O=[rng.randrange(0,50001) for _ in range(n)] if f!=3 else [P[x]*(1+bands[x]//2) for x in range(n)]
  risk=[rng.randrange(2) for _ in range(n)]
  Q=[rng.randrange(200,94001) if f!=1 else rng.randrange(51)*100 for _ in range(n)]
  ids=list(range(n));rng.shuffle(ids)
  if f==3: ids.sort(key=lambda x:bands[x]//2)
  pos={v:i for i,v in enumerate(ids)}
  ed=set()
  lv=[None]*n
  for i,x in enumerate(ids):
   reach= (n//6 if f<2 else 20+7*(i%6))
   if f==2:
    # alternating fan-in around locks spaced further than one chain.
    step=i%9
    offsets=([1,5,19] if step==2 else [4,10] if step>5 else [9,15])
    for k in offsets:
     if i+k<n:ed.add((x,ids[i+k]))
    if step==3 and i%27==3:lv[x]=(i+1,i+1)
   else:
    for _ in range(2 if f==1 else 4):
     k=i+rng.randrange(1,reach+1)
     if k<n:ed.add((x,ids[k]))
   if lv[x] is None:
    ww=[(n//3,n//3),(n//2,n//2),(reach,reach),(25,4)][f]
    if f==3 and i%41==11:ww=(0,0)
    lv[x]=(max(1,i+1-rng.randrange(ww[0]+1)),min(n,i+1+rng.randrange(ww[1]+1)))
  L=42407+707*j
  C=sum(L*P[x]+cons[x]*O[x] for x in range(n))+sum(O[x]*P[y] for i,x in enumerate(ids)for y in ids[i+1:])
  # tightcomb's planted order globally minimizes pair costs by Smith ratio, not merely over this panel.
  B=C if f==3 else C+int(C*[.004,.032,.011][f])
  gain=[];haz=[]
  for x in range(n):
   g=[];r=[]
   for y in range(n):
    if x==y:g.append('0');r.append('0');continue
    det=O[x]*P[y]-O[y]*P[x]
    d=pos[y]-pos[x]
    if f==0:
     a=48000+(28000 if det>125000000 else -25000 if det< -125000000 else 0)
     a+=(12000 if bands[x]^bands[y] in (2,5) else 0)
     b=150+480*(risk[x]!=risk[y])+rng.randrange(240)
    elif f==1:
     a=34000+(48000 if bands[x]==bands[y] else 0)+(12000 if risk[x]!=risk[y] else 0)
     b=10 if bands[x]!=bands[y] and risk[x]==risk[y] else 845+rng.randrange(156)
    elif f==2:
     a=40000+(40000 if 3<=abs(d)<=22 and (d+pos[x]%9)%5<2 else 0)
     b=100+720*(d<0 and (pos[x]%9 in (2,3)))+rng.randrange(140)
    else:
     a=56000+(33000 if (bands[x]+bands[y])%6 in (1,2) else -16000)
     b=30+580*(pos[x]%5==pos[y]%5)+rng.randrange(360)
    g.append(dec(max(0,min(100000,a+rng.randrange(-8000,8001)))))
    r.append(dec(b))
   gain.append(' '.join(g));haz.append(' '.join(r))
  file=p/f'{typ}-{j}.in'
  file.write_text('\n'.join([f'{n} {L} {B}',*[f'{dec(Q[x])} {O[x]} {P[x]} {cons[x]}'for x in range(n)],*gain,*haz,str(len(ed)),*[f'{x+1} {y+1}'for x,y in sorted(ed)],*[f'{l} {r}'for l,r in lv]])+'\n')
  check=Instance(file).judge(' '.join(str(x+1) for x in ids).encode())
  assert check['valid'] and check['cost']==C
  out.append(dict(file=file.name,sha256=hashlib.sha256(file.read_bytes()).hexdigest(),seed=seed,group='holdout' if f!=3 else 'exact-fee',family=typ,n=n,known_feasible_cost=C,budget=B))
Path('manifest.json').write_text(json.dumps(out,indent=2)+'\n')
