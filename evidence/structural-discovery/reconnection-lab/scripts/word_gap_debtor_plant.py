"""Independent exact true-C minima by seven active original tasks per module."""
from pathlib import Path
import json,itertools,sys
from paths import BUILD
from bench import sha
from judge import Instance
length=7
O=(0,30,23,27,5,20,12,11);P=(0,15,1,9,18,4,9,17)
lo=(0,1,1,2,1,1,2,1);hi=(0,7,5,7,7,7,7,7)
cash_axis='-calendar' if len(sys.argv)>1 and sys.argv[1]=='calendar' else ''
if cash_axis:hi=(0,7,5,7,7,7,4,7)
seams={(4,1):100,(6,4):98,(7,4):96,(1,2):91,(1,3):89,(1,5):88}
def C(w,L=1):
 z=L;c=0
 for x in w:c+=z*P[x]+O[x];z+=O[x]
 return c
real=[]
for w in itertools.permutations(range(1,8)):
 if any(not lo[x]<=i<=hi[x]for i,x in enumerate(w,1)):continue
 if w.index(1)!=w.index(4)+1:continue
 real.append((C(w),w))
Cmin=min(c for c,w in real)
best=next(w for c,w in real if c==Cmin);assert Cmin==2272
assert all(w.index(2)<w.index(3)for c,w in real if c==Cmin)
for n in (7,500):
 m=1 if n==7 else 62
 labels=list(range(1,n+1))
 jobs=[];D=set();pos={};W=[];g={};kind={};A=[]
 prev=0
 for j in range(m):
  begin=j*(7 if n==7 else 8);u=labels[begin:begin+7]
  for a,x in enumerate(u,1):
   jobs.append((1,O[a],P[a],1));pos[x]=(begin+lo[a],begin+hi[a]);kind[x]=a
   if prev:D.add((prev,x))
  for (a,b),v in seams.items():g[u[a-1],u[b-1]]=v
  W.append((u[3],u[0]));A.extend([u[a-1]for a in best])
  if n==500:
   x=labels[begin+7];jobs.append((1,0,1,1));pos[x]=(begin+8,begin+8);kind[x]=0
   D.update((y,x)for y in u);prev=x;A.append(x)
 for j in range(len(jobs),n):
  x=labels[j];jobs.append((1,0,1,1));pos[x]=(j+1,j+1);kind[x]=0
  if prev:D.add((prev,x))
  prev=x;A.append(x)
 def cost(w):
  L=1;c=0
  for x in w:
   q,o,p,h=jobs[x-1];c+=L*p+o*h;L+=o
  return c
 B=cost(A)
 f=BUILD/'inputs'/f'word-gap-repayment-{n}{cash_axis}.in'
 def line(s):return ' '.join(map(str,s))+'\n'
 with f.open('w')as out:
  out.write(line((n,1,B)))
  for r in jobs:out.write(line(r))
  for x in labels:out.write(line(g.get((x,y),0)for y in labels))
  for x in labels:out.write(line([0]*n))
  out.write(line([len(D)]))
  for a,b in sorted(D):out.write(line((a,b)))
  for x in labels:out.write(line(pos[x]))
 v=Instance(f).judge(line(A).encode());assert v['valid'] and v['cost']==B
 f.with_suffix('.json').write_text(json.dumps(dict(n=n,word_pairs=m,true_B=B,active=len(kind)-sum(x==0 for x in kind.values()),
   calendar_disambiguates_fee_seed=bool(cash_axis),independent_literal_orders_per_block=len(real),per_block_exact_cost=Cmin,known_score_one_min=v,
   all_minimum_budget_words_keep_2before3=True,selected_internal_edge='4 -> 1',inputSHA=sha(f)),indent=2)+'\n')
 print(n,B,v)
