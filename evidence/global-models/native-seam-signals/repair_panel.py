#!/usr/bin/env python3
"""Independent original-input checks of every forced schedule, not merely the portfolio winner."""
import argparse,gzip,hashlib,json,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
sha=lambda x:hashlib.sha256(x).hexdigest()
p=argparse.ArgumentParser();p.add_argument('--binary',required=True,type=Path);p.add_argument('--dev',required=True,type=Path);p.add_argument('--tmp',required=True,type=Path);p.add_argument('--out',required=True,type=Path);p.add_argument('--filter',default='dev-');p.add_argument('--sweeps',type=int,default=8);a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);rows=[];bin=a.binary.resolve()
for spec in json.loads((V/'dev-manifest.json').read_text())['cases']:
    name=spec['id'];assert name.startswith('dev-')and '/'not in name
    if a.filter not in name:continue
    ip=a.dev/(name+'.in');raw=ip.read_bytes();assert sha(raw)==spec['sha256'];root=V/'runs/native-gale-dev'/name/'b0-native.out';I=Instance.read(ip);rp=I.judge(root,True);dump=a.tmp/(name+'-repairs')
    z=subprocess.run([bin,'--root',root,'--sweeps',str(a.sweeps),'--dump',dump],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);log=json.loads(z.stderr);final=I.judge(z.stdout,True);base=I.judge(dump/'baseline.ord',True);assert abs(float(final['score'])-log['best_including_native'])<1e-10 and abs(float(base['score'])-log['root_repaired'])<1e-10
    orders={'baseline':list(map(int,(dump/'baseline.ord').read_bytes().split()))}
    for sample in log['alternatives']:
        idx=sample['idx'];sample['verified']={}
        for field in ('initial','free','lock'):
            f=dump/(str(idx)+'-'+field+'.ord');vb=f.read_bytes();v=I.judge(vb);assert v['legal'] and abs(float(v['score'])-sample[field])<1e-10
            sample['verified'][field]={'C':v['C'],'Gm':v['G_milli'],'Rm':v['R_milli'],'sha':v['order_sha256']}
            orders[str(idx)+'-'+field]=list(map(int,vb.split()))
    row=dict(id=name,input_sha=spec['sha256'],root_sha=rp['order_sha256'],endpoint=final,raw=log,orders=orders);rows.append(row)
    delta=[max(q['free'],q['lock'])-log['root_repaired'] for q in log['alternatives']];print(name,'orig_repair',round(log['root_repaired']-log['base_score'],8),'alternatives',len(delta),'best_forced_minus_control',round(max(delta),8)if delta else None,flush=True)
    a.out.write_bytes(gzip.compress(json.dumps(dict(mode='forced alternative plus 8 exhaustive single-insertion sweeps, no equal wall time',binary_sha=sha(bin.read_bytes()),concat_sha=sha(bin.with_suffix('.cpp').read_bytes()),raw=rows),sort_keys=True).encode(),mtime=0))
