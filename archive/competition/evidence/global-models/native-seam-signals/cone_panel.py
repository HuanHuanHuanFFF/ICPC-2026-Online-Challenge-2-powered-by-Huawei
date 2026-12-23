#!/usr/bin/env python3
import argparse,gzip,hashlib,io,json,subprocess,sys,statistics
from pathlib import Path
from fixtures import small,order_bytes
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda x:hashlib.sha256(x).hexdigest()
p=argparse.ArgumentParser();p.add_argument('mode',choices=['micro','strong','blind']);p.add_argument('--binary',type=Path,required=True);p.add_argument('--tmp',type=Path,required=True);p.add_argument('--out',type=Path,required=True);p.add_argument('--dev',type=Path);p.add_argument('--count',type=int,default=80);p.add_argument('--filter',default='dev-');p.add_argument('--settings',nargs=argparse.REMAINDER);a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);rows=[];bin=a.binary.resolve();settings=a.settings or []
cases=json.loads((V/'dev-manifest.json').read_text())['cases']if a.mode!='micro'else[dict(id=f'micro-{i}',seed=i)for i in range(88205230,88205230+a.count)]
for spec in cases:
    name=spec['id'];args=[bin]+settings
    if a.mode=='micro':
        raw,seq=small(spec['seed']);root=a.tmp/'cone-micro.ord';root.write_bytes(order_bytes(seq));args+=['--root',root,'--audit']
    else:
        if a.filter not in name:continue
        assert name.startswith('dev-')and '/' not in name
        inp=a.dev/(name+'.in');raw=inp.read_bytes();assert sha(raw)==spec['sha256'];I=Instance.read(inp)
        if a.mode=='strong':root=V/'runs/native-gale-dev'/name/'b0-native.out';args+=['--root',root]
    z=subprocess.run(args,input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);v=json.loads(z.stderr);row=dict(id=name,input_sha=sha(raw),log=v)
    if a.mode!='micro':
        j=I.judge(z.stdout,True);assert j['reason'] in ('ok','budget')and abs(float(j['score'])-v['best']['score'])<1e-10;row|={'independent':j,'order':list(map(int,z.stdout.split()))}
        if a.mode=='strong':
            rb=I.judge(root,True);assert abs(float(rb['score'])-v['root_score'])<1e-10;row['strong_root_sha']=rb['order_sha256']
        print(name,round(v['best']['score']-v['root_score'],8),round(v['hetero_k3_best']['score']-v['root_score'],8),v['geom'],v['heterogeneous_k3'],flush=True)
    rows.append(row)
    out=dict(mode=a.mode,settings=settings,n=len(rows),source_sha=sha((H/'cones.cpp').read_bytes()),base_source_sha=sha((H/'duplex.cpp').read_bytes()),binary_sha=sha(bin.read_bytes()),cases=rows)
    a.out.write_bytes(gzip.compress(json.dumps(out,sort_keys=True).encode(),mtime=0))
