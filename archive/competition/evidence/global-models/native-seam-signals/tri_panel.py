#!/usr/bin/env python3
import argparse,gzip,hashlib,json,subprocess,sys
from pathlib import Path
from fixtures import small,order_bytes
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda b:hashlib.sha256(b).hexdigest()
p=argparse.ArgumentParser();p.add_argument('mode',choices=['micro','strong','blind','early']);p.add_argument('--binary',type=Path,required=True);p.add_argument('--tmp',type=Path,required=True);p.add_argument('--dev',type=Path);p.add_argument('--out',type=Path,required=True);p.add_argument('--count',type=int,default=50);p.add_argument('--filter',default='dev-');a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);rows=[]
cases=json.loads((V/'dev-manifest.json').read_text())['cases']if a.mode!='micro'else[dict(id=f'micro-{i}',seed=i)for i in range(41036100,41036100+a.count)]
for spec in cases:
    name=spec['id'];rp=None
    if a.mode=='micro':raw,seq=small(spec['seed']);rp=a.tmp/'tri-micro.ord';rp.write_bytes(order_bytes(seq));opts=['--root',rp,'--audit']
    else:
        if a.filter not in name:continue
        if a.mode=='early':
            rp=H.parent/'diverse-parent-corridors'/'early-roots'/name/'seedA.0.perm'
            if not rp.is_file():continue
        assert name.startswith('dev-')and '/' not in name
        ip=a.dev/(name+'.in');raw=ip.read_bytes();assert sha(raw)==spec['sha256'];I=Instance.read(ip)
        if a.mode=='strong':rp=V/'runs/native-gale-dev'/name/'b0-native.out'
        opts=['--root',rp]if rp else []
    z=subprocess.run([a.binary.resolve(),*opts],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    if z.returncode:raise RuntimeError((name,z.stderr))
    v=json.loads(z.stderr);row=dict(id=name,input_sha=sha(raw),log=v)
    if a.mode!='micro':
        final=I.judge(z.stdout,True);assert final['reason']in('ok','budget')and abs(float(final['score'])-v['best']['score'])<1e-10;row|={'final':final,'order':list(map(int,z.stdout.split()))}
        if rp:
            root=I.judge(rp,True);assert abs(float(root['score'])-v['root_score'])<1e-10;row['root_sha']=root['order_sha256']
        print(name,round(v['best']['score']-v['root_score'],8),round(v['multi']['score']-v['root_score'],8),v['geometry'],v['at_least_two_triples'],flush=True)
    rows.append(row);a.out.write_bytes(gzip.compress(json.dumps(dict(mode=a.mode,source_sha=sha((H/'tri.cpp').read_bytes()),binary_sha=sha(a.binary.resolve().read_bytes()),raw=rows),sort_keys=True).encode(),mtime=0))
