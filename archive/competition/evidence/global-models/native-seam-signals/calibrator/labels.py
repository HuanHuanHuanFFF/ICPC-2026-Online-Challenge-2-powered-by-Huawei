#!/usr/bin/env python3
import argparse,gzip,hashlib,json,os,resource,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda b:hashlib.sha256(b).hexdigest();p=argparse.ArgumentParser();p.add_argument('split',choices=['train','aux']);p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();commit=json.loads((H/'split-commitment.json').read_text());bin=a.tmp/'fixed-teacher';record=json.loads((H/'teacher-build.json').read_text());assert sha(bin.read_bytes())==record['binary_sha256']
if a.split=='train':data=json.loads((H/'train-manifest.json').read_text())
else:
    gate=json.loads((H/'model-freeze.json').read_text())
    assert all(sha((H/name).read_bytes())==sig for name,sig in gate['files'].items())
    priv=a.tmp/'private-split.json';assert sha(priv.read_bytes())==commit['aux_manifest_sha256'];data=json.loads(priv.read_text())['cases']
out=H/(a.split+'-teacher.json.gz');rows=[]
def cpu():
    a=resource.getrusage(resource.RUSAGE_CHILDREN);return a.ru_utime+a.ru_stime
for g in data:
    ip=a.tmp/a.split/(g['id']+'.in');raw=ip.read_bytes();assert sha(raw)==g['input_sha256'];I=Instance.read(ip);arms=[]
    for arm,sd in enumerate(g['teacher_seeds']):
        env=dict(os.environ,CF_CAL_TEACHER_SEED=sd,OMP_NUM_THREADS='1',OPENBLAS_NUM_THREADS='1');b=cpu();u=subprocess.run([bin],input=raw,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=50);paid=cpu()-b
        line=u.stderr.decode().strip().split();assert len(line)==3 and line[0]=='CAL_TEACHER';j=I.judge(u.stdout,True);assert j['legal'],(g['id'],j)
        rr=dict(seed=sd,paid_cpu_seconds=paid,rng_ticks=int(line[1]),clock_queries=int(line[2]),judged=j,order=list(map(int,u.stdout.split())))
        if len(rows)==0 and arm==0:
            b=cpu();w=subprocess.run([bin],input=raw,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,timeout=50);rr['byte_identical_verification']=u.stdout==w.stdout and u.stderr==w.stderr;rr['extra_verify_cpu']=cpu()-b;assert rr['byte_identical_verification']
        arms.append(rr)
    rows.append(dict(id=g['id'],family=g['family'],input_sha256=sha(raw),arms=arms));print(a.split,g['id'],[(round(float(v['judged']['score']),2),round(v['paid_cpu_seconds'],2))for v in arms],flush=True)
    out.write_bytes(gzip.compress(json.dumps(dict(teacher_build=record,split_sha256=sha((H/'split-commitment.json').read_bytes()),rows=rows),sort_keys=True).encode(),mtime=0))
