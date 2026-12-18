"""Controlled global width stress, not an internet/contest performance claim."""
from pathlib import Path
import itertools,resource,subprocess,hashlib,math,random,sys,json
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/quotient-width-stress');D.mkdir(exist_ok=True,parents=True)
def W(x):return ' '.join(map(str,x))
def cpu():
 q=resource.getrusage(resource.RUSAGE_CHILDREN);return q.ru_stime+q.ru_utime
R=random.Random(1562781452)
m=250;n=2*m;a=list(range(1,n+1));f=D/'rotating.in'
V=[(25,30000+R.randrange(-320,321),6980+R.randrange(-22,23),10000)for _ in a]
S=[[0]*n for _ in a]
def order(mask):
 p=a.copy()
 for i in range(m):
  if mask>>i&1:p[i],p[i+m]=p[i+m],p[i]
 return p
def C(w):
 h=1;t=0
 for x in w:
   _,o,p,q=V[x-1];t+=h*p+o*q;h+=o
 return t
root=C(a);target=order((1<<m)-1);last=C(target);B=max(root,last)
for q in (a,target):
 for x,y in zip(q,q[1:]):S[x-1][y-1]=70
S[n-1][0]=100
K=25*n+70*(n-1)
out=[]
for k in [3,6,9,12,14,16,18,19,22]:
 size=[m//k+(i<m%k)for i in range(k)];addr=1;A=[];masks=[]
 for z in size:
    A.extend((i,i+1)for i in range(addr,addr+z-1))
    A.append((addr+m,addr+z-1+m));masks.append(((1<<z)-1)<<(addr-1))
    addr+=z
 assert addr==m+1
 d=[C(order(p))-root for p in masks]
 dj=[C(order(masks[i]|masks[j]))-root-d[i]-d[j]for i,j in itertools.combinations(range(k),2)]
 lower=root+sum(min(0,z)for z in d)+sum(min(0,z)for z in dj)
 upper_proper=math.log((K-110)/K)+(root-lower)/B
 assert upper_proper< -0.0005,(k,upper_proper)
 assert root+sum(d)+sum(dj)==last
 f.write_text('\n'.join(map(W,[(n,1,B),*V,*S,*([[0]*n]*n),(len(A),),*A,*([(1,n)]*n)]))+'\n')
 I=Instance(f);r=I.judge(W(a).encode());q=I.judge(W(target).encode());assert q['valid'] and q['score']>r['score']
 for mode in ('direct','blind'):
  seed=(W(a)+'\n'+ ('1 251 1 250 0' if mode=='direct' else'0 0 0 0 0')+'\n').encode()
  t=cpu()
  p=subprocess.run(['bin/quotientclosure-replay'],input=f.read_bytes()+seed,capture_output=True,check=True,timeout=4)
  z=cpu()-t
  v=I.judge(p.stdout);b=list(map(int,p.stdout.split()));trace=p.stderr.decode().splitlines()
  marks={p[0]:list(map(int,p[1:]))for p in [trace[0].split()]}
  assert v['valid'] and b in (a,target)
  if k<=18 and mode=='direct' and marks['QUOTEXACT'][1]:
   assert b==target and marks['QUOTEXACT'][3]==k and marks['QUOTEXACT'][4]==(1<<k)-1
  out.append(dict(k=k,mode=mode,exact_closed=marks['QUOTEXACT'][1],actual=b==target,cpu=z,size=size,
     must_lose_upper=upper_proper,expected=q['score'],base=r['score'],trace=trace,sha256=hashlib.sha256(f.read_bytes()).hexdigest()))
s=dict(n=n,tests=out,meaning='Each admissible set is a union of K strongly connected components; all proper nonempty subsets strictly lose in this family.')
(D/'summary.json').write_text(json.dumps(s,indent=2)+'\n')
print([(x['k'],x['mode'],x['exact_closed'],x['actual'],x['cpu'])for x in out],flush=True)
