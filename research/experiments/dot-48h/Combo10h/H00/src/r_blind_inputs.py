#!/usr/bin/env python3
"""Only reconstruct own previously registered dev3 graph sizes and verify full bytes."""
import argparse,hashlib,json,os,re,sys
from pathlib import Path
os.environ['OPENBLAS_NUM_THREADS']='1'
os.environ['OMP_NUM_THREADS']='1'
from r_generator import mkcase

a=argparse.ArgumentParser()
a.add_argument('--folder',type=Path,required=True)
a.add_argument('--core',type=int,default=7)
a=a.parse_args();os.sched_setaffinity(0,{a.core});os.nice(14)
base=Path(__file__).resolve().parent.parent
rows=[json.loads(l) for l in (base/'inputs'/'r-t105-blind.jsonl').read_text().splitlines()]
a.folder.mkdir(exist_ok=True,parents=True)
sys.path.insert(0,str(base/'bench_evidence'))
from judge import Instance
done={}
for r in rows:
    key=r['case'];m=re.fullmatch(r'dev3-([A-Za-z]+8?)([0-9]{3})',key)
    assert m,key
    kind,n=m.group(1),int(m.group(2))
    p=a.folder/(key+'.in')
    if key not in done:
        if not p.exists():mkcase(kind,n,1140611,p)
        sha=hashlib.sha256(p.read_bytes()).hexdigest()
        assert sha==r['sha'], (key,sha,r['sha'])
        inst=Instance(p)
        assert inst.judge(Path(str(p)+'.witness').read_bytes())['valid']
        done[key]=inst
    pos=r['root']
    assert len(pos)==n and min(pos)==1 and max(pos)==n
    roots=' '.join(map(str,pos))+'\n'
    assert done[key].judge(roots.encode())['valid']
    (a.folder/(key+'-'+r['key']+'.root')).write_text(roots)
    print(key,r['key'],r['sha'],len(r['bins']),flush=True)
