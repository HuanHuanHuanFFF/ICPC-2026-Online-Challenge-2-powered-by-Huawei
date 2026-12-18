from pathlib import Path
import itertools as T,random,json,subprocess,sys,statistics
sys.path.insert(0,'bench_evidence')
from judge import Instance

p=Path(sys.argv[1]if len(sys.argv)>1 else 'evidence/budget-scc-proof');p.mkdir();R=random.Random(768759147)
def word(a):return ' '.join(map(str,a))
def probe(f,a):
 raw=f.read_text();obj=Instance(f);assert obj.judge(word(a).encode())['valid'];n=obj.n
 v=subprocess.run(['bin/budgetscc-scope'],input=raw+word(a)+'\n400\n',text=True,capture_output=True,check=True,timeout=7)
 z=iter(v.stdout.splitlines());rows=[]
 for i in range(2):
  t=next(z);assert t!='INCOMPLETE';h=tuple(map(int,t.split()[:8]));wall=float(t.split()[-1]);b=[next(z).split()for _ in range(n)]
  layout=[(int(j[0]),int(j[1])) for j in b];mask=[frozenset(1+i for i,x in enumerate(j[2])if x=='1')for j in b]
  assert all(mask[x-1]for x in a)
  widest=max(sum(min(p)<=i<=max(p)for p in mask)for i in range(1,n+1))
  rows.append(dict(mode=h[0],windows=h[1],kept=h[2],groups=h[3],scatter=h[4],largest=h[5],budget_removed=h[6],ideal_removed=h[7],max_active=widest,cpu=wall,layout=layout,mask=mask))
 return rows

total=0;small=[];sh=0;lo=0
for t in range(209):
 n=R.randint(4,8);A=list(range(1,n+1));R.shuffle(A);ix={x:i+1 for i,x in enumerate(A)}
 win=[(R.randint(1,ix[x]),R.randint(ix[x],n))for x in range(1,n+1)];O=[0]+[R.randrange(50001)for _ in A];P=[0]+[R.randrange(1,10001)for _ in A]
 edges=[(x,y)for x in A for y in A if ix[x]<ix[y]and R.random()<.16];L=R.randrange(1,1000)
 def C(a):return L*sum(P)+sum(O)+sum(O[x]*P[y]for i,x in enumerate(a)for y in a[i+1:])
 B=C(A)+(0 if t%2 else R.randrange(60000000));rows=[(n,L,B)]+[(1,O[x],P[x],1)for x in range(1,n+1)]+[[11]*n]*n+[[0]*n]*n+[(len(edges),)]+edges+win
 f=p/'small.in';f.write_text('\n'.join(map(word,rows))+'\n');a,b=probe(f,A)
 W=[set()for _ in A];T1=[set()for _ in A]
 for z in T.permutations(A):
  if not all(a['layout'][x-1][0]<=j<=a['layout'][x-1][1]for j,x in enumerate(z,1)):continue
  for j,x in enumerate(z,1):W[x-1].add(j)
  if any(z.index(x)>z.index(y)for x,y in edges)or C(z)>B:continue
  for j,x in enumerate(z,1):T1[x-1].add(j)
  total+=1
 assert all(w==k for w,k in zip(W,a['mask'])),(t,A,a,W)
 assert all(w<=k for w,k in zip(T1,b['mask'])),(t,A,b,T1)
 sh+=b['budget_removed'];lo+=sum(len(k)-len(w)for k,w in zip(b['mask'],T1))
 small.append(dict(n=n,kept_window=a['kept'],kept_fee=b['kept'],true_support=sum(map(len,T1))))

n=500;A=list(range(1,n+1));large=[]
for cluster in (1,4,10):
 O=[0]+[(i-1)//cluster+1 for i in A];P=[0]+[1 for i in A];L=100
 B=L*sum(P)+sum(O)+sum(O[i]*(n-i)for i in A)
 rows=[(n,L,B)]+[(1,O[x],P[x],1)for x in A]+[[37]*n]*n+[[0]*n]*n+[(0,)]+[(1,n)]*n
 f=p/f'sorted-face-{cluster}.in';f.write_text('\n'.join(map(word,rows))+'\n');a,b=probe(f,A)
 assert a['kept']==n*n and b['largest']==cluster,(cluster,b)
 for x in A:assert b['mask'][x-1]==frozenset(range((x-1)//cluster*cluster+1,min(n,((x-1)//cluster+1)*cluster)+1)),x
 large.append({k:v for k,v in b.items()if k not in ('layout','mask')})

summary={'enumerated':len(small),'physical_legal_orders':total,'fee_pruned_small':sh,'not_pruned_but_unreachable_small':lo,'wide_face_witness':large,'small':small}
(p/'result.json').write_text(json.dumps(summary,indent=2)+'\n');del summary['small'];print(json.dumps(summary,indent=2))
