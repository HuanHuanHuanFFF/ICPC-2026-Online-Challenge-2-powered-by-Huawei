"""Exhaust projection truth and verify a 250-switch nonparallel obligation cycle."""
from pathlib import Path
import functools,hashlib,itertools,json,random,subprocess,sys
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/implication-closure-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(91374201782)
def W(q):return ' '.join(map(str,q))
def fee(a,V):
 h=1;c=0
 for x in a:
  _,o,p,q=V[x-1];c+=h*p+o*q;h+=o
 return c
def put(f,n,V,G,E,A,T,B):
 f.write_text('\n'.join(map(W,[(n,1,B),*V,*G,*E,(len(A),),*A,*T]))+'\n')
 return Instance(f)
def word(a,geom,mask):
 b=a.copy();l,r,k,m=geom
 for i in range(m):
  if mask>>i&1:
   x=l+i*k-1;y=r+i*k-1
   b[x:x+k],b[y:y+k]=a[y:y+k],a[x:x+k]
 return b
def run(f,a,I,g=None,check=False,exe='implicationclosure'):
 s=W(a)+'\n'+(W(g)+' '+str(int(check))if g else'0 0 0 0 0')+'\n'
 z=subprocess.run(['bin/'+exe+'-replay'],input=f.read_bytes()+s.encode(),
     capture_output=True,check=True,timeout=5)
 lines=z.stdout.decode().splitlines();v=I.judge(lines[-1].encode())
 assert v['valid'],(v,z.stderr)
 return (v,list(map(int,lines[-1].split())),z.stderr.decode().split(),lines[0]if check else'')
cnt=valid=seen=proper=uncovered=nonlinux=0
for trial in range(190):
 k=R.randrange(1,4);m=R.randrange(4,9);l=R.randrange(1,5);r=l+k*m+R.randrange(4);n=r+k*m+R.randrange(5)
 a=list(range(1,n+1));geom=(l,r,k,m)
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 S=[[R.randrange(101)for _ in a]for _ in a]
 E=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 A=[(x,y)for x,y in itertools.combinations(a,2)if R.random()<.056]
 T=[(R.randint(1,x),R.randint(x,n))if trial%3==0 else (1,n)for x in a]
 B=fee(a,V)+R.randrange(1231249891)
 f=D/'last.in';I=put(f,n,V,S,E,A,T,B)
 masks=[];raw={}
 for i in range(1<<m):
  w=word(a,geom,i);pos={x:y for y,x in enumerate(w,1)}
  ok=all(pos[x]<pos[y]for x,y in A)and all(t[0]<=pos[x]<=t[1]for x,t in enumerate(T,1))
  if ok:masks.append(i);raw[i]=I.judge(W(w).encode())
 q,b,trace,t=run(f,a,I,geom,True)
 test=''.join('1'if i in raw else '0'for i in range(1<<m))
 assert t==test,(trial,trace,t,test)
 closures=[]
 for j in range(m):
  ss=[i for i in masks if i>>j&1]
  if ss:closures.append(functools.reduce(int.__and__,ss))
 domain={0,*closures,*(x|y for x,y in itertools.combinations(closures,2))}&set(masks)
 truth=max(raw[i]['score']for i in domain if raw[i]['valid'])
 max_true=max(raw[i]['score']for i in masks if raw[i]['valid'])
 assert abs(q['score']-truth)<3e-10 and int(trace[3])==1,(trial,q,trace,truth)
 uncovered+=max_true-truth>1.e-10
 nonlinux+=len(set(closures))
 cnt+=1<<m;valid+=len(masks);seen+=len(domain);proper+=int(trace[7])+int(trace[8])
m=250;n=500;l=1;r=m+1;k=1;a=list(range(1,n+1));g=l,r,k,m
top=word(a,g,(1<<m)-1)
V=[(24,30000+R.randrange(-100,101),7000+R.randrange(-15,16),10000)for _ in a]
S=[[0]*n for _ in a];P=[[0]*n]*n
for w in (a,top):
 for x,y in zip(w,w[1:]):S[x-1][y-1]=75
S[n-1][0]=100
A=[(i,i+1)for i in range(1,m)]+[(m+1,n)]
B=max(fee(a,V),fee(top,V));f=D/'cyclic250.in';I=put(f,n,V,S,P,A,[(1,n)]*n,B)
z,b,t,_=run(f,a,I,g);u,c,t1,_=run(f,a,I)
old,d,ot,_=run(f,a,I,exe='dependentswap')
base=I.judge(W(a).encode())
assert z['score']>base['score']and b==c==top and d!=top and int(t[5])>0 and int(t[9])==250,(t,t1,ot)
xy=[(V[i+m][1]-V[i][1],V[i+m][2]-V[i][2])for i in range(m)]
inter=sum(x[0]*y[1]!=x[1]*y[0]for x,y in itertools.combinations(xy,2))
assert inter>1000
result=dict(tiny=190,projected_words=cnt,legal_before_budget=valid,checked_domain=seen,
 scope_not_global_optimal_count=uncovered,witnessed_improvement_every_step=proper,unique_principal_total=nonlinux,
 wide=dict(n=n,flip=m,math_legal_masks=2,strict_DAG_rejected_masks=str((1<<m)-2),nonparallel_pair_terms=inter,
   base=base['score'],joint=z['score'],old_two_swap_baseline=old['score'],
   fee=[base['cost'],z['cost'],B],direct=t,blind=t1,old=ot,
   sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
(D/'summary.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result),flush=True)
