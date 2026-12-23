#!/usr/bin/env python3
"""Cross-check original-input rankings from independently ported Gale table against frozen standalone C++.
No primary auxiliary or validator input."""
import argparse,hashlib,json,os,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent;C=H.parent;sys.path.insert(0,str(C));from features import Instance
sha=lambda b:hashlib.sha256(b).hexdigest();p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();x=a.tmp/'strong/strong-fixed';c=a.tmp/'calibrator';trs=json.loads((C/'train-manifest.json').read_text());rows=[]
for t in trs:
    raw=(a.tmp/'train'/(t['id']+'.in')).read_bytes();assert sha(raw)==t['input_sha256'];g=subprocess.run([x],input=raw,env=dict(os.environ,CF_CAL_DUMP='1',CF_CAL_MODE='3',CF_CAL_TEACHER_SEED='1'),stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);j=subprocess.run([c,'--arm','4','--k','500','--ranks'],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);lo=g.stdout.splitlines();lh=j.stdout.splitlines();assert len(lo)==len(lh)==t['n'];A=nall=0
    for u,(rs,os_)in enumerate(zip(lo,lh)):
        new=list(map(int,rs.split()));old=list(map(int,os_.split()));assert set(new)==set(old),(t['id'],u,'different allowed set');A+=sum(a!=b for a,b in zip(new,old));nall+=len(new)
    assert A==0,(t['id'],A,nall)
    rows.append(dict(id=t['id'],input_sha256=t['input_sha256'],admissible=nall,rank_disagreements=A,ranking_sha256=sha(g.stdout)));print(t['id'],nall,A,flush=True)
(H/'rank-port-check.json').write_text(json.dumps({'source':sha((a.tmp/'strong/strong-fixed.cpp').read_bytes()),'reference':sha((C/'native-edge-calibrator.cpp').read_bytes()),'graphs':rows,'total_admissible':sum(r['admissible']for r in rows),'disagreements':sum(r['rank_disagreements']for r in rows)},sort_keys=True,indent=1)+'\n')
