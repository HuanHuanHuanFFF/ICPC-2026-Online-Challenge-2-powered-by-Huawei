"""Check single-task zero denominator, all-zero quality in larger instance, strict hard budget 1-unit sensitivity, and trivial known unique n=500. Own completely constructive fixtures, no official cases."""
from portage_replay import *
import itertools,resource,os,time
E=X/'evidence/boundary-sweep';E.mkdir(exist_ok=True);rd=lambda f:[json.loads(s)for s in f.read_text().splitlines()]if f.exists()else[]
small=[('one-zero',1,0),('one-max',1,1),('two-zero',2,0),('eight-plusone',8,2),('seven-exact',7,3),('pinned-500',500,4)]
def case(n,tag):
 L=200000 if tag in(1,4)else 1;V=[(0 if tag in(0,2,3)else 100,0 if tag==0 else 50000 if tag in(1,4)else (i*71+7)%14,10000 if tag in(1,4)else 1+i%11,10000 if tag in(1,4)else 1)for i in range(n)];P=list(range(1,n+1));Q=sum(q[0]for q in V);G=[[0 if tag==0 else (27*i+11*j+i*j)%101 for j in P]for i in P];R=[[format(((31*i+57*j)%1001)/1000,'.3f')for j in P]for i in P]
 O=lambda q:sum((L+sum(V[j-1][1]for j in q[:i]))*V[x-1][2]+V[x-1][3]*V[x-1][1]for i,x in enumerate(q));o=min((O(q),q)for q in itertools.permutations(P))[0] if tag in (2,3)else O(P);B=o+(tag==2);win=[(i,i)for i in P]if tag==4 else[(1,n)]*n;edges=list(zip(P,P[1:])) if tag==4 else []
 return b''.join([word([n,L,B])]+[word(a)for a in V]+[word(t)for t in G]+[word(t)for t in R]+[word([len(edges)])]+[word(t)for t in edges]+[word(t)for t in win])
def run(arm,c):
 import datetime,tempfile
 os.sched_setaffinity(0,{c});z=json.loads((X/'evidence/fastcompile'/(arm+'-gnu++23.json')).read_text());b=X/'bin'/('fast-'+arm+'-gnupp23');assert z['binarySHA']==H(b.read_bytes())and H((D/z['source']).read_bytes())==z['sha'];rows=[]
 for nm,n,t in small:
  raw=case(n,t)
  with tempfile.NamedTemporaryFile()as f:
   f.write(raw);f.flush();I=Case(f.name)
   Oracle=max(I.score(word(p))['score']for p in itertools.permutations(range(1,n+1)))if n<=8 else I.score(word(range(1,n+1)))['score'];o=E/(arm+'-'+nm+'.out')
   def hard():resource.setrlimit(resource.RLIMIT_CPU,(5,5));resource.setrlimit(resource.RLIMIT_AS,(256<<20,256<<20));resource.setrlimit(resource.RLIMIT_CORE,(0,0))
   if datetime.datetime.now(datetime.timezone.utc)>=datetime.datetime.fromisoformat('2026-12-18T11:34:30+00:00'):break
   start=time.monotonic();f.seek(0)
   with o.open('wb')as f0:p=subprocess.Popen([b],stdin=f,stdout=f0,stderr=subprocess.PIPE,preexec_fn=hard);err=p.stderr.read();_,v,r=os.wait4(p.pid,0);p.returncode=os.waitstatus_to_exitcode(v)
   j=I.score(o.read_bytes());rows.append(dict(name=nm,n=n,source=z['sha'],input=I.sha,order=H(o.read_bytes()),cpu=r.ru_utime+r.ru_stime,wall=time.monotonic()-start,ret=p.returncode,result=j,oracle=Oracle,strict=j['valid']and abs(j['score']-Oracle)<1e-9));(E/(arm+'.jsonl')).write_text(''.join(json.dumps(t)+'\n'for t in rows));print(arm,nm,p.returncode,j['valid'],flush=True)
def report():
 z={f.stem:rd(f)for f in E.glob('*.jsonl')};z={n:dict(n=len(v),valid=sum(q['result']['valid']for q in v),oracleHit=sum(q['strict']for q in v),meanMaxCPU=max(q['cpu']for q in v),fail=[q['name']for q in v if not q['strict']])for n,v in z.items()if v};(E/'summary.json').write_text(json.dumps(z,indent=2)+'\n')
if sys.argv[1]=='run':run(sys.argv[2],int(sys.argv[3]))
report()
