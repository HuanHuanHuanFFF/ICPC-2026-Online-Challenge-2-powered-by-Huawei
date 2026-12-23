#!/usr/bin/env python3
"""Independently construct masked full-order micro cases + original own dev root proof runner."""
import argparse,hashlib,json,subprocess,time
from pathlib import Path
from fixtures import small,order_bytes
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';hh=lambda b:hashlib.sha256(b).hexdigest()
p=argparse.ArgumentParser();p.add_argument('mode',choices=['micro','dev']);p.add_argument('--binary',required=True,type=Path);p.add_argument('--tmp',required=True,type=Path);p.add_argument('--out',required=True,type=Path);p.add_argument('--dev',type=Path);p.add_argument('--filter',default='dev-');p.add_argument('--count',type=int,default=60);p.add_argument('--split',action='store_true');a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);bin=a.binary.resolve();out=[]
if a.mode=='dev':cases=json.loads((V/'dev-manifest.json').read_text())['cases']
else:cases=[dict(id=f'micro-{seed}',seed=seed)for seed in range(52188120,52188120+a.count)]
for case in cases:
    name=case['id'];args=[str(bin)]+(['--split']if a.split else[])
    if a.mode=='dev':
        if a.filter not in name:continue
        assert name.startswith('dev-')and '/' not in name
        root=V/'runs/native-gale-dev'/name/'b0-native.out';inp=a.dev/(name+'.in');raw=inp.read_bytes();assert hh(raw)==case['sha256']
    else:
        raw,w=small(case['seed']);root=a.tmp/'boundmicro.ord';root.write_bytes(order_bytes(w));args.append('--audit')
    res=subprocess.run(args+['--root',str(root)],input=raw,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    if res.returncode:raise RuntimeError((name,res.stderr))
    row=json.loads(res.stdout);out.append(dict(id=name,raw_sha=hh(raw),root_sha=hh(root.read_bytes()),**row))
    if a.mode=='dev':print(name,'d+',row['d_with_positive_upper'],'raw ub',row['upper_raw_gain'],'decoded',row['decoded_score']-row['root_score'],'splits',row['split_frames'],flush=True)
    a.out.write_text(json.dumps(dict(mode=a.mode,displacement_width='unlimited / any single anchored pair of equal-displacement separated strips',split=a.split,source_sha=hh((H/'fold_bound.cpp').read_bytes()),common_source_sha=hh((H/'duplex.cpp').read_bytes()),binary_sha=hh(bin.read_bytes()),cases=out),sort_keys=True,indent=1)+'\n')
