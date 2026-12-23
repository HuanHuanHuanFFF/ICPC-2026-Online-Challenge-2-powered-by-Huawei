"""Oracle scope only. No paths here are used to determine a blind candidate."""
from pathlib import Path
import collections,csv,json,math,random
p=Path(__file__).resolve().parents[1]
def decomposition(a,b):
 n=len(a);P=dict(zip([0]+a,a+[0]));Q=dict(zip([0]+b,b+[0]));inv={y:x for x,y in P.items()}
 s=[inv[Q[x]] for x in range(n+1)];seen=set();A=list(range(n+1));B=A.copy();lengths=[]
 for v in range(n+1):
  if v in seen:continue
  c=[];u=v
  while u not in seen:c.append(u);seen.add(u);u=s[u]
  k=len(c);lengths.append(k)
  for i,x in enumerate(c):A[x]=c[(-i)%k];B[x]=c[(1-i)%k]
 assert all(A[A[i]]==B[B[i]]==i and B[A[i]]==s[i] for i in range(n+1))
 M={i:P[B[i]] for i in range(n+1)};D={i:M[A[i]] for i in range(n+1)};assert D==Q
 z=[];x=0
 while D[x]:x=D[x];z.append(x)
 assert z==b
 loops=0;marked=set()
 for i in range(n+1):
  if i in marked:continue
  loops+=1;x=i
  while x not in marked:marked.add(x);x=M[x]
 steals=sum((k-1)//2 for k in lengths) # exact # arbitrary individual transpositions to reach an involution
 return steals,max(lengths),loops,sum(x<i for i,x in enumerate(A)),sum(x<i for i,x in enumerate(B))
rows=[]
for j in range(10):
 paths=[list(map(int,x.split()[2:])) for x in (p/f'artifact/recdata/{j}.log').read_text().splitlines() if x.startswith('REC ')]
 last=list(map(int,(p/f'artifact/recdata/{j}.out').read_text().split()))
 if paths[-1]!=last:paths.append(last)
 for t,(a,b) in enumerate(zip(paths,paths[1:]),1):rows.append((j,t,*decomposition(a,b)))
with (p/'raw/two_layer_oracle.csv').open('w') as f:
 w=csv.writer(f);w.writerow('graph transition individual_steals_needed maxgroup middle_rings blue_pairs red_pairs'.split());w.writerows(rows)
stats={'pairs':len(rows),'single_layer':sum(x[2]==0 for x in rows),'two_layer':len(rows),'middle_is_multiple':sum(x[4]>1 for x in rows),'steals_median':sorted(x[2] for x in rows)[len(rows)//2],'steals_maximum':max(x[2] for x in rows),'middle_rings_median':sorted(x[4] for x in rows)[len(rows)//2],'note':'Target-known prescribed factorization, no blind success implied. Other factorizations may have different physical rings.'}
print(json.dumps(stats));(p/'raw/two_layer_oracle.json').write_text(json.dumps(stats,indent=2)+'\n')
