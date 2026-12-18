#!/usr/bin/env python3
"""Run focused legal root + coarse shape replays with no target order or score inputs."""
import argparse,json,os,resource,subprocess,time,math
from pathlib import Path

a=argparse.ArgumentParser()
a.add_argument('--out',type=Path,required=True)
a.add_argument('--core',type=int,default=7)
a=a.parse_args()
os.sched_setaffinity(0,{a.core});os.nice(14)
base=Path(__file__).resolve().parent.parent
a.out.mkdir(parents=True,exist_ok=False)
rr=[json.loads(l) for l in (base/'inputs'/'r-t105-blind.jsonl').read_text().splitlines()]
with (a.out/'replays.jsonl').open('x') as results:
    for r in rr:
        case,key=r['case'],r['key'];n=len(r['root'])
        assert r['width']==4
        domains=[]
        for first in (1,0):
            prev=first-1;cuts=[]
            for b in r['bins']:
                x=max(first,4*b,prev+1)
                if x>n or x//4!=b:break
                cuts.append(x);prev=x
            if len(cuts)!=len(r['bins']):continue
            full=[0,*cuts,n]
            valid=[j for j in range(len(full)-1) if full[j]!=full[j+1]]
            ren={j:i for i,j in enumerate(valid)}
            cs=[full[j] for j in valid]+[n];order=[ren[i] for i in r['order'] if i in ren]
            if (cs,order) not in domains:domains.append((cs,order))
        assert domains
        h=a.out/(case+'-'+key+'.shape')
        h.write_text(' '.join(map(str,r['root']))+'\n'+'\n'.join(' '.join(map(str,[len(order),*starts,*order])) for starts,order in domains)+'\n')
        inp=base/'inputs'/'r-blind'/(case+'.in')
        start=time.monotonic();rt=resource.getrusage(resource.RUSAGE_CHILDREN)
        with inp.open('rb') as f:
            rep=subprocess.run([base/'bin'/'replay-guide',h],stdin=f,check=True,capture_output=True,text=True,timeout=6)
        m=resource.getrusage(resource.RUSAGE_CHILDREN)
        (_,seed,best,df,wf,over)=max((list(map(float,l.split())) for l in rep.stdout.splitlines()),key=lambda x:x[2])
        with inp.open() as f:
            f.readline();q=sum(float(f.readline().split()[0]) for _ in range(n))
        vv=math.exp(best)/(q*1000+(n-1)*100000)*100
        result=dict(case=case,key=key,bin_count=len(r['bins']),seed=seed,best=best,score=vv,dag_fail=int(df),
            window_fail=int(wf),over=int(over),telemetry=rep.stderr.strip(),wall=time.monotonic()-start,
            cpu=m.ru_utime+m.ru_stime-rt.ru_utime-rt.ru_stime)
        results.write(json.dumps(result)+'\n');results.flush()
        print(case,key,len(r['bins']),vv,rep.stderr.strip(),flush=True)
