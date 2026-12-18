"""Verify all Gray-code joint words and build n=500-scale witnesses where every proper switch set loses."""
from pathlib import Path
from statistics import mean
import hashlib,json,random,subprocess,sys,math
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/band-switch-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(9871812997)
word=lambda x:' '.join(map(str,x))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def fee(a,V):
 z=1;c=0
 for x in a:
    _,o,p,q=V[x-1];c+=z*p+o*q;z+=o
 return c
def data(f,n,B,V,G,Ri,A,W):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(A),),*A,*W]))+'\n');return Instance(f)
def toggle(a,l,r,k,m,s):
 b=a.copy()
 for u in range(m):
    if s>>u&1:
       p=l+u*k-1;q=r+u*k-1
       b[p:p+k],b[q:q+k]=a[q:q+k],a[p:p+k]
 return b
def run(f,I,a,h=None):
 raw=f.read_bytes()+(word(a)+'\n'+(word(h)if h else '0')+'\n').encode()
 z=subprocess.run(['bin/bandswitch-replay'],input=raw,capture_output=True,timeout=5,check=True)
 q=I.judge(z.stdout);assert q['valid'],(f,q,z.stderr)
 return q,list(map(int,z.stdout.split())),z.stderr.decode().split()
counts=valid=cert=both=exact=0
for num in range(260):
 k=R.randrange(1,3);m=R.randrange(2,8);l=R.randrange(1,5);r=l+k*m+R.randrange(0,5);n=r+k*m+R.randrange(0,5)
 a=list(range(1,n+1))
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 G=[[R.randrange(101)for _ in a]for _ in a]
 Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 A=[(x,y)for x in a for y in a[x:]if R.random()<.025]
 W=[(1,n)]*n
 for i in a:
    if num%4:W[i-1]=(R.randint(1,i),R.randint(i,n))
 f=D/'last.in';I=data(f,n,fee(a,V)+R.randrange(1,5000000),V,G,Ri,A,W)
 allw=[I.judge(word(toggle(a,l,r,k,m,s)).encode())for s in range(1<<m)]
 options=[q for q in allw if q['valid']];assert options
 q,p,v=run(f,I,a,(l,r,k,m))
 assert abs(q['score']-max(q['score']for q in options))<2e-10,(num,q,p,v)
 counts+=len(allw);valid+=len(options);exact+=int(v[3])>0
 both+=int(v[9])>0 and int(v[8])>0
wide=[]
for hard,n,l,r,m in [(False,160,15,103,14),(True,498,21,310,18)]:
 k=1;a=list(range(1,n+1));goal=toggle(a,l,r,k,m,(1<<m)-1)
 V=[(1,100,1,1000)for x in a]
 if hard:
    for j in range(m):
       V[r+j-1]=(1,101 if j&1 else 99,1,1000)
 P={x:i for i,x in enumerate(goal,1)}
 W=[(min(i,P[i]),max(i,P[i]))for i in a];B=fee(a,V)
 assert fee(goal,V)==B
 G=[[0]*n for _ in a];Ri=[[0]*n for _ in a]
 for x,y in zip(a,a[1:]):G[x-1][y-1]=70
 for x,y in zip(goal,goal[1:]):
    G[x-1][y-1]=100 if (x,y)not in set(zip(a,a[1:])) and (
     x in (a[l-2],a[r-2],a[l+m-1],a[r+m-1]))else 70
 f=D/('hard-all-498.in'if hard else 'all-160.in')
 I=data(f,n,B,V,G,Ri,[],W)
 old=I.judge(word(a).encode());end=I.judge(word(goal).encode())
 singles=[I.judge(word(toggle(a,l,r,k,m,1<<i)).encode())for i in range(m)]
 assert old['valid']and end['valid']and end['score']>old['score']
 # For all nonempty proper subsets at least one bond crosses switch states; both bands lose its 70 reward.
 # A maximum of four endpoint edges earn +30; hard fee savings are bounded by m*(r-l).
 # Independently enumerate all layouts inside the binary scope on each physical word.
 hits=legal=0
 best=-1e90
 for b in range(1,(1<<m)-1):
    q=toggle(a,l,r,k,m,b)
    C=fee(q,V)
    gg=n+sum(G[x-1][y-1]for x,y in zip(q,q[1:]))
    if C>B:continue
    legal+=1;value=math.log(gg)-C/B
    best=max(best,value)
    base=math.log(n+70*(n-1))-1
    if value>=base:hits+=1
 assert not hits,(n,hits,best)
 z,u,st=run(f,I,a,(l,r,k,m));assert u==goal and z['cost']==B
 v,p,st2=run(f,I,a)
 wide.append(dict(n=n,aligned=[l,r,k,m],root=old['score'],true=end['score'],certified_scoped=bool(int(st[3])),
       physical_proper_sets=(1<<m)-2,fitting_budget_proper=legal,improving_proper=hits,
       actual=z['score'],blind=v['score'],blind_hit=p==goal,actual_trace=st,blind_trace=st2,file_sha256=sha(f)))
ordinary=[]
for row in map(json.loads,Path('bench_evidence/shadow-early/roots.jsonl').read_text().splitlines()):
 f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
 a=list(map(int,row['roots'][0]['order'].split()));I=Instance(f);old=I.judge(word(a).encode())
 v,p,t=run(f,I,a)
 ordinary.append(dict(file=f.name,phase=row['seconds'],base=old['score'],actual=v['score'],delta=v['score']-old['score'],
                      shift=sum(x!=y for x,y in zip(a,p)),trace=t))
j=dict(tiny=260,permuted_modes=counts,covered_budget=valid,windows_and_budget_rejects=both,
       actual_complete=exact,wide=wide,ordinary_direct=sum(a['delta']>1e-10 for a in ordinary),ordinary=ordinary)
(D/'summary.json').write_text(json.dumps(j,indent=2)+'\n');print(json.dumps({k:v for k,v in j.items()if k!='ordinary'}),flush=True)
