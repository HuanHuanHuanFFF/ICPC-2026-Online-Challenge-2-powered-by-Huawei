"""Compare untouched short solvers against a genuinely independent longer own-input run.
Long results are diagnostics, never supplied to candidate code or used for test-specific tuning.
"""
from pathlib import Path
import os,sys,hashlib,subprocess,json,resource,time,statistics
sys.path.insert(0,'bench_evidence')
from judge import Instance
root=Path('evidence/own-long-shape');root.mkdir(parents=True,exist_ok=True)
os.sched_setaffinity(0,{7});os.nice(17)
def digest(x):return hashlib.sha256(Path(x).read_bytes()).hexdigest()
P=[('flex','bin/cycleweirflex-release',4.52),('new','bin/newidealsweepv2-release',4.52),('pin','bin/pincrossideal-release',4.52),('long','bin/flexownreference25',25.0)]
IDs={a:dict(path=b,sha256=digest(b),limit=c) for a,b,c in P}
fs=json.loads(Path('inputs/freeze4.json').read_text())
selected=[x for i,x in enumerate(fs)if i%5==2]
def run(f,name,path,t):
 def lim():
    a=5 if t<5 else 27
    resource.setrlimit(resource.RLIMIT_CPU,(a,a+1));resource.setrlimit(resource.RLIMIT_AS,(256*2**20,256*2**20))
 r=resource.getrusage(resource.RUSAGE_CHILDREN);start=time.monotonic()
 z=subprocess.run([path],input=f.read_bytes(),capture_output=True,timeout=72,preexec_fn=lim)
 u=resource.getrusage(resource.RUSAGE_CHILDREN);cpu=(u.ru_utime-r.ru_utime)+(u.ru_stime-r.ru_stime)
 I=Instance(f);stats=I.judge(z.stdout)if z.returncode==0 else {'valid':False,'reason':str(z.returncode)}
 assert stats['valid'],(f,name,z.returncode,z.stderr[-300:],stats,cpu)
 q=root/(f.stem+'-'+name+'.order');q.write_bytes(z.stdout)
 return dict(cputime=cpu,wall=time.monotonic()-start,metrics=stats,order=q.name,order_sha=digest(q),source=IDs[name])
def shape(a,b):
 a,b=[list(map(int,(root/x['order']).read_text().split()))for x in (a,b)]
 A=set(zip(a,a[1:]));B=set(zip(b,b[1:]))
 am=set();bm=set();mean=0;zero=0
 for x,y in zip(a,b):am.add(x);bm.add(y);mean+=len(am^bm)//2;zero+=am==bm
 n=len(a)
 return dict(n=n,edge_overlap=len(A&B),prefix_mean_exchange=mean/n,identical_prefix_count=zero,changed_slots=sum(x!=y for x,y in zip(a,b)))
logs=root/'records.jsonl';done=[json.loads(q)for q in logs.read_text().splitlines()]if logs.exists()else []
for i,old in enumerate(done):
 f=Path('inputs/frozen4')/selected[i]['file']
 assert old['frozen']==selected[i] and digest(f)==selected[i]['sha256']
 for k,o in old['arms'].items():assert o['source']==IDs[k] and digest(root/o['order'])==o['order_sha']
with logs.open('a')as out:
 for i,x in enumerate(selected):
    if i<len(done):continue
    f=Path('inputs/frozen4')/x['file'];assert digest(f)==x['sha256']
    t={}
    for k,path,b in P[i%len(P):]+P[:i%len(P)]:
       t[k]=run(f,k,path,b)
    d=dict(frozen=x,arms=t,against_long={k:shape(t[k],t['long']) for k in ['flex','new','pin']})
    out.write(json.dumps(d)+'\n');out.flush();done.append(d)
    print(x['file'],{k:round(v['metrics']['score'],8)for k,v in t.items()},d['against_long'],flush=True)
summary={}
for name in ['new','pin']:
 D=[];G=[];W=[]
 for x in done:
    o=x['arms'];s=x['against_long'];G.append(o[name]['metrics']['score']-o['flex']['metrics']['score'])
    D.append(s[name]['prefix_mean_exchange']-s['flex']['prefix_mean_exchange'])
    W.append(s[name]['edge_overlap']-s['flex']['edge_overlap'])
 summary[name]=dict(mean_prefix_exchange_to_long_minus_flex=statistics.mean(D),closer_prefix_count=sum(z<0 for z in D),
                    mean_common_directed_edges_to_long_minus_flex=statistics.mean(W),more_edges_count=sum(z>0 for z in W),mean_score_minus_flex=statistics.mean(G))
good=sum(q['arms']['long']['metrics']['score']>q['arms']['flex']['metrics']['score']+1e-10 for q in done)
(root/'summary.json').write_text(json.dumps(dict(cases=len(done),long_beats_flex=good,candidates=summary,baseline_ids=IDs),indent=2)+'\n')
