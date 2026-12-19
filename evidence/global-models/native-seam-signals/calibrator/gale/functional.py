"""Uncontended timing is not asserted. This checks production no-arg stdin/stdout and resource scale."""
import hashlib,json,subprocess,resource,time,sys
from pathlib import Path
H=Path(__file__).resolve().parent;C=H.parent;V=C.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
t=Path(sys.argv[1]);exe=t/'strong/ship-final';qs=[];src=H/'GaleArcModelFull.cpp'
for name,raw in [('n1',b'1 1 2\n0 0 1 1\n0\n0\n0\n1 1\n'),('train-chain-braid-0',(t/'train'/'train-chain-braid-0.in').read_bytes())]:
 b=resource.getrusage(resource.RUSAGE_CHILDREN);now=time.monotonic();r=subprocess.run([exe],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=45,check=True);wall=time.monotonic()-now;e=resource.getrusage(resource.RUSAGE_CHILDREN);import io
 j=Instance.read(io.BytesIO(raw)).judge(r.stdout,True);assert j['legal']and not r.stderr;q=dict(id=name,original_input_sha256=hashlib.sha256(raw).hexdigest(),judged=j,complete_order=list(map(int,r.stdout.split())),observed_cpu_s=(e.ru_utime+e.ru_stime-b.ru_utime-b.ru_stime),diagnostic_wall_s=wall,maxrss_KiB=e.ru_maxrss);qs.append(q);print(name,j['score'],q['observed_cpu_s'],flush=True)
(H/'functional.json').write_text(json.dumps(dict(source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),static_binary_sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),mode='exact fixed static no-arg artifact, only functional, not head-to-head or platform runtime',cases=qs),sort_keys=True,indent=1)+'\n')
