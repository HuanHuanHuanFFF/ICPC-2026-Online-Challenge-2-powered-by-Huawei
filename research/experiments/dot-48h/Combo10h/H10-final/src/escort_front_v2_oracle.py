"""Check every intermediate whole-word escort independently and compare actual matching-budget continuations."""
from pathlib import Path
import hashlib,json,os,random,subprocess,sys
from statistics import mean
sys.path.insert(0,'bench_evidence')
from judge import Instance
D=Path('evidence/escort-front-v2-proof');D.mkdir(exist_ok=True,parents=True)
R=random.Random(902439923)
word=lambda a:' '.join(map(str,a))
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def pay(a,V):
 z=1;c=0
 for i in a:
    _,o,p,q=V[i-1];c+=p*z+o*q;z+=o
 return c
def put(f,n,B,V,G,Ri,W,A):
 f.write_text('\n'.join(map(word,[(n,1,B),*V,*G,*Ri,(len(A),),*A,*W]))+'\n');return Instance(f)
def run(f,I,a,mode,time=.246):
 r=subprocess.run(['bin/escortfront-v2-'+mode],input=f.read_bytes()+(word(a)+'\n').encode(),
  capture_output=True,check=True,timeout=5,env={**os.environ,'ESCORT_TEST_SECONDS':str(time)})
 if mode=='paid':
    arr=[s.encode()for s in r.stdout.decode().strip().splitlines()]
 else:arr=[r.stdout]
 z=[I.judge(s)for s in arr];assert all(s['valid']for s in z),(f,r.stderr,z)
 return z,[list(map(int,w.split()))for w in arr],r.stderr.decode().strip().split()
micro=[]
for f0 in range(45):
 n=R.randrange(34,112);a=list(range(1,n+1));R.shuffle(a)
 G=[[R.randrange(101)for _ in a]for _ in a];Ri=[[f'{R.randrange(1001)/1000:.3f}'for _ in a]for _ in a]
 V=[(R.randrange(101),R.randrange(50001),R.randrange(1,10001),R.randrange(1,10001))for _ in a]
 W=[(1,n)]*n
 for i,x in enumerate(a,1):
    if f0%3:W[x-1]=(R.randint(1,i),R.randint(i,n))
 A=[(x,y)for i,x in enumerate(a)for y in a[i+1:]if R.random()<.024]
 B=pay(a,V);f=D/'last.in';I=put(f,n,B,V,G,Ri,W,A)
 z,p,m=run(f,I,a,'audit')
 micro.append(dict(active=m[1]=='1',plans=int(m[2]),max_diff=int(m[3]),shift=int(m[5]),swaps=int(m[6]),span=int(m[4])))
w=[]
for f in sorted(Path('evidence/shadow-frontier-proof').glob('*.in'))+sorted(Path('evidence/two-front-seed-v2-proof').glob('*.in')):
 n=int(f.read_text().split(maxsplit=1)[0]);a=list(range(1,n+1));I=Instance(f)
 old=I.judge(word(a).encode());z,words,m=run(f,I,a,'replay')
 w.append(dict(file=f.name,actual=z[0]['score'],changes=sum(x!=y for x,y in zip(a,words[0])),delta=z[0]['score']-old['score'],trace=m,sha256=sha(f)))
ordinary=[]
for row in map(json.loads,Path('bench_evidence/shadow-early/roots.jsonl').read_text().splitlines()):
 f=Path('bench_evidence/post-H07/inputs')/row['case']['file'];assert sha(f)==row['case']['sha256']
 I=Instance(f);a=list(map(int,row['roots'][0]['order'].split()));b=I.judge(word(a).encode())
 for t in (.246,.71):
    z,p,m=run(f,I,a,'paid',t)
    outer,control,result=z
    ordinary.append(dict(name=f.name,phase=row['seconds'],seconds=t,made=m[1]=='1',raw=b['score'],seed=outer['score'],
      control=control['score'],final=result['score'],delta=result['score']-control['score'],span=int(m[4]),
      slot_changes=sum(x!=y for x,y in zip(a,p[0])),trace=m))
report=dict(micro_count=len(micro),drawn=sum(z['active']for z in micro),plans=sum(z['plans']for z in micro),
            checked_rotations=sum(z['shift']for z in micro),checked_swaps=sum(z['swaps']for z in micro),
            max_span=max(z['span']for z in micro),synthetic=w,ordinary=ordinary,paid=[])
for s in (.246,.71):
 pool=[x for x in ordinary if x['seconds']==s and x['made']]
 report['paid'].append(dict(s=s,drawn=len(pool),win=sum(z['delta']>1e-10 for z in pool),loss=sum(z['delta']<-1e-10 for z in pool),
       mean=mean(z['delta']for z in pool)if pool else None,max_span=max((z['span']for z in pool),default=None),
       best_gain=max((z['delta']for z in pool),default=None)))
(D/'summary.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({k:v for k,v in report.items()if k!='ordinary'}),flush=True)
