#!/usr/bin/env python3
import argparse,hashlib,itertools,json,os,random,resource,subprocess,time
from pathlib import Path
from judge import Instance
BASE=Path(__file__).resolve().parent
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def limits():
    resource.setrlimit(resource.RLIMIT_CPU,(5,6))
def main():
    p=argparse.ArgumentParser()
    p.add_argument('binaries',nargs='+',type=Path)
    p.add_argument('--core',type=int,default=5)
    p.add_argument('--repeat',type=int,default=1)
    p.add_argument('--include',default='')
    p.add_argument('--manifest',type=Path,default=BASE/'freeze.json')
    p.add_argument('--inputs',type=Path,default=BASE/'frozen')
    p.add_argument('--out',type=Path,required=True)
    a=p.parse_args()
    os.sched_setaffinity(0,{a.core})
    os.nice(12)
    programs=[x.resolve(strict=True) for x in a.binaries]
    files=[x for x in json.loads(a.manifest.read_text()) if a.include in x['file']]
    cases=[(x,a.inputs/x['file']) for x in files]
    a.out.mkdir(parents=True,exist_ok=False)
    fingerprints={str(x):sha(x) for x in programs}
    f=(a.out/'runs.jsonl').open('x')
    for i,(data,inp) in enumerate(cases):
        if sha(inp)!=data['sha256']:raise RuntimeError('modified frozen input')
        ins=Instance(inp)
        for rep in range(a.repeat):
            for j in ((range(len(programs))) if (i+rep)%2==0 else reversed(range(len(programs)))):
                exe=programs[j]; path=a.out/f'{i}-{rep}-{j}.stdout'
                before=resource.getrusage(resource.RUSAGE_CHILDREN)
                start=time.monotonic()
                rc=None; timed=False
                with inp.open('rb') as feed,path.open('wb') as stdout,path.with_suffix('.stderr').open('wb') as stderr:
                    try:rc=subprocess.run([exe],stdin=feed,stdout=stdout,stderr=stderr,timeout=9,preexec_fn=limits).returncode
                    except subprocess.TimeoutExpired:timed=True
                elapsed=time.monotonic()-start; after=resource.getrusage(resource.RUSAGE_CHILDREN)
                cpu=after.ru_utime-before.ru_utime+after.ru_stime-before.ru_stime
                result=ins.judge(path.read_bytes()) if rc==0 and cpu<=5 else dict(valid=False,score=0.0,reason='time limit' if timed or cpu>5 else 'process failed')
                f.write(json.dumps(dict(frozen=data,program=str(exe),program_sha256=fingerprints[str(exe)],output=str(path),sha256=sha(path),rep=rep,rc=rc,wall_s=elapsed,cpu_s=cpu,**result))+'\n');f.flush()
if __name__=='__main__':main()
