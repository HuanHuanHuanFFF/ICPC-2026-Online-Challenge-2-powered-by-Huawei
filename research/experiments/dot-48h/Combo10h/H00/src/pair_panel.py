#!/usr/bin/env python3
"""Paid same-input comparison. Does not know any targets or test outcomes until scoring."""
import argparse,hashlib,json,os,re,resource,subprocess,time,sys
from datetime import datetime,timezone
from pathlib import Path

args=argparse.ArgumentParser()
args.add_argument('--out',type=Path,required=True)
args.add_argument('--core',type=int,default=6)
args.add_argument('--take',type=int,default=24)
args.add_argument('--deadline',default='2026-12-18T05:04:18+00:00')
args.add_argument('--start',type=int,default=0)
a=args.parse_args()
dst=a.out.resolve();dst.mkdir(parents=True,exist_ok=False)
folder=Path(__file__).resolve().parent.parent
base=folder/'bench_evidence';sys.path.insert(0,str(base))
from judge import Instance
os.sched_setaffinity(0,{a.core});os.nice(12)
index=json.loads((base/'freeze.json').read_text())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def now():return datetime.now(timezone.utc).isoformat()
def errval(e,key,default=0):
    m=re.search(r'\b'+key+r' ([\d.]+)',e)
    return m[1] if m else str(default)
bins=('al262','donorA','donorB','replay-pair','replay-pair3')
hashes={p:sha(folder/'bin'/p) for p in bins}
sources={p.name:sha(p) for p in (folder/'src').glob('*') if p.suffix in {'.cpp','.inc'} and p.is_file()}
(dst/'manifest.json').write_text(json.dumps(dict(binaries=hashes,sources=sources,deadline=a.deadline,affinity=a.core,started=now()),indent=2))
def run(i,key,binary,path,extra):
    out=dst/f'{i}-{key}.stdout'; err=dst/f'{i}-{key}.stderr'
    t=time.monotonic()
    start=resource.getrusage(resource.RUSAGE_CHILDREN)
    with path.open('rb') as f,out.open('wb') as g,err.open('wb') as h:
        q=subprocess.run([str(folder/'bin'/binary),*map(str,extra)],stdin=f,stdout=g,stderr=h,check=False,timeout=8)
    s=resource.getrusage(resource.RUSAGE_CHILDREN)
    cpu=s.ru_utime+s.ru_stime-start.ru_utime-start.ru_stime
    report=Instance(path).judge(out.read_bytes()) if q.returncode==0 else dict(valid=False,score=0)
    stderr=err.read_text()
    return out,dict(**report,sha256=sha(out),exe=binary,cpu=cpu,wall=time.monotonic()-t,word=int(errval(stderr,'words')),
                    new_two=int(errval(stderr,'2c')),gains=int(errval(stderr,'gains')),new_three=int(errval(stderr,'ALT_THIRD')),
                    kernel_cpu=float(errval(stderr,'used')))
rep=(dst/'runs.jsonl').open('x')
for i in range(a.start,min(a.start+a.take,len(index))):
    if now()>=a.deadline:break
    f=index[i];path=base/'frozen'/f['file']
    if sha(path)!=f['sha256']:raise RuntimeError("changed frozen input "+str(path))
    keys=[('baseline','al262'),('a','donorA'),('b','donorB')]
    if i%2:keys.reverse()
    stdout={};stats={}
    for k,b in keys:stdout[k],stats[k]=run(i,k,b,path,[])
    if stats['a']['valid'] and stats['b']['valid']:
        pair=[stdout['a'],stdout['b']]
        for k,b in [('mix2','replay-pair'),('mix3','replay-pair3')]:
            stdout[k],stats[k]=run(i,k,b,path,[*pair,-1])
            stdout[k+'-rnd'],stats[k+'-rnd']=run(i,k+'-rnd',b,path,[*pair,stats[k]['word']])
    row=dict(frozen=f,stats=stats,utc=now());rep.write(json.dumps(row)+'\n');rep.flush()
    print(f['file'],*[(k,round(v['score'],8),v['gains'],v['word']) for k,v in stats.items()],flush=True)
