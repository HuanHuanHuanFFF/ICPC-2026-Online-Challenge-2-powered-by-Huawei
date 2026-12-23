#!/usr/bin/env python3
"""Apply both probes on every available pre-existing real early frame, without rerunning the native solver."""
import argparse,gzip,hashlib,json,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';F=H.parent/'diverse-parent-corridors'/'early-roots';sys.path.insert(0,str(V));from checker import Instance
sha=lambda x:hashlib.sha256(x).hexdigest()
p=argparse.ArgumentParser();p.add_argument('--cones',type=Path,required=True);p.add_argument('--bound',type=Path,required=True);p.add_argument('--dev',type=Path,required=True);p.add_argument('--out',type=Path,required=True);a=p.parse_args();rows=[]
for info in json.loads((V/'dev-manifest.json').read_text())['cases']:
    name=info['id'];assert name.startswith('dev-')and '/'not in name
    if not(F/name).is_dir():continue
    ip=a.dev/(name+'.in');raw=ip.read_bytes();assert sha(raw)==info['sha256'];I=Instance.read(ip)
    for arm in ['seedA','seedB']:
        mp=F/name/(arm+'.json')
        if not mp.is_file():continue
        meta=json.loads(mp.read_text());assert meta['input_sha']==sha(raw);last=None
        for snap in meta['frames']:
            st=snap['stage'];rp=F/name/f'{arm}.{st}.perm';rb=rp.read_bytes();assert sha(rb)==snap['order_sha256'];r0=I.judge(rb,True);assert r0['legal']
            rat=subprocess.run([a.bound.resolve(),'--root',rp],input=raw,stdout=subprocess.PIPE,check=True);upper=json.loads(rat.stdout)
            z=subprocess.run([a.cones.resolve(),'--root',rp],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True);v=json.loads(z.stderr);t=I.judge(z.stdout,True);assert t['legal']and abs(float(t['score'])-v['best']['score'])<1e-10
            row=dict(id=name,arm=arm,stage=st,age_cpu=snap['actual_cpu'],root=r0,equal_d_bound=upper,variable=v,variable_checked=t,permutation=list(map(int,z.stdout.split())))
            if st==1 and last is not None:last['actual_native_next_gain']=float(r0['score'])-float(last['root']['score'])
            rows.append(row);last=row
            print(name,arm,st,'eqUB',round(upper['upper_raw_gain'],5),'var',round(float(t['score'])-float(r0['score']),5),flush=True)
        a.out.write_bytes(gzip.compress(json.dumps(dict(scope='every archived own dev stage available in shared early-root index at run start; no wall-time score comparison',proof_binary=sha(a.bound.resolve().read_bytes()),cone_binary=sha(a.cones.resolve().read_bytes()),data=rows),sort_keys=True).encode(),mtime=0))
