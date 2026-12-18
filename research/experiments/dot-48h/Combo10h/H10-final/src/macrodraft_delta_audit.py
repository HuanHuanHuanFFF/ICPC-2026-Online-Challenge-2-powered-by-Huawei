"""Separate physical recomputation of exact 2/3-row macro move deltas."""
from pathlib import Path
import math,itertools,random,json,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
dst=Path('evidence/macrodraft-delta-proof');dst.mkdir(exist_ok=True,parents=True)
R=random.Random(39100418971)
word=lambda p:' '.join(map(str,p))
def order(a,slots,L,pos):
   q=list(a)
   for i,j in enumerate(pos):
      l=slots[i]-1;r=slots[j]-1;q[r:r+L]=a[l:l+L]
   return q
C=0;A3=0;nonlin=0;rangeC=[0,0]
for run in range(180):
   k=R.randrange(4,12);L=R.randrange(2,5);n=k*(L+2)+1;Id=list(range(1,n+1));S=[2+(L+2)*i for i in range(k)]
   m={x for s in S for x in range(s,s+L)}
   V=[];win=[(x,x)for x in Id];arcs=[]
   for s in S:
      for j in range(L):
         x=s+j;win[x-1]=(S[0]+j,S[-1]+j)
         if j and R.randrange(2):arcs.append((x-1,x))
   for x in Id:
      p=R.randrange(1,10001);o=3*p+11 if x in m and run%3==0 else R.randrange(50001)
      V.append((R.randrange(101),o,p,R.randrange(1,10001)))
   G=[[R.randrange(101)for x in Id]for y in Id];r=[[f'{R.randrange(1001)/1000:.3f}'for x in Id]for y in Id]
   B=10**14;f=dst/'last.in'
   f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*r,(len(arcs),),*arcs,*win]))+'\n')
   J=Instance(f);v=[];rows=[]
   for test in range(41):
      p=list(range(k));R.shuffle(p);q=p[:]
      zipcnt=2 if test%3 else 3;pos=R.sample(range(k),zipcnt);loop=pos[1:]+pos[:1]
      for i,j in zip(pos,loop):q[i]=p[j]
      a,b=[J.judge(word(order(Id,S,L,w)).encode())for w in (p,q)];assert a['valid']and b['valid']
      delta=[b[s]-a[s]for s in ('cost','quality_milli','risk_milli')];v.append(delta);rows.extend([word(p),word(q)])
      C+=1;A3+=(zipcnt==3);nonlin+=run%3!=0;rangeC[0]=min(rangeC[0],delta[0]);rangeC[1]=max(rangeC[1],delta[0])
   cmd=f'{word(Id)}\n{k} {L} {len(v)}\n{word(S)}\n'+'\n'.join(rows)+'\n'
   z=subprocess.run(['bin/macrodraft-delta-replay'],input=f.read_bytes()+cmd.encode(),check=True,capture_output=True,timeout=5)
   got=[list(map(int,l.split()))for l in z.stdout.decode().splitlines()]
   assert got==v,(run,n,k,L,v,got)
result=dict(graphs=180,delta_checks=C,three_cycle_checks=A3,noncollinear_checks=nonlin,fee_range=rangeC,
     scope='independent full words validate every candidate delta of a fixed 2/3-macro placement move; no search-quality claim')
(dst/'summary.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result),flush=True)
