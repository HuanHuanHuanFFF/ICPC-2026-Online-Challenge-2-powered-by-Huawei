#!/usr/bin/env python3
"""Regenerate owned public-rule synthetic inputs after release; verify every original input byte.
No teacher/target orders or official data are used to create any input."""
import argparse,hashlib,json,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from generator import gen
p=argparse.ArgumentParser();p.add_argument('split',choices=('train','aux'));p.add_argument('--tmp',type=Path,required=True);a=p.parse_args();s=json.loads((H/'split-commitment.json').read_text());sha=lambda b:hashlib.sha256(b).hexdigest();assert sha((V/'generator.py').read_bytes())==s['generator_sha256'];f=H/('train-manifest.json'if a.split=='train'else 'aux-release.json');assert sha(f.read_bytes())==s[a.split+'_manifest_sha256'];meta=json.loads(f.read_text());rows=meta if a.split=='train'else meta['cases']
root=a.tmp/a.split;root.mkdir(parents=True,exist_ok=True)
for r in rows:
    o=root/(r['id']+'.in');tmp=gen(r['family'],int(r['seed']),r['n'],o);assert sha(o.read_bytes())==r['input_sha256']==tmp['sha256'];print(r['id'],r['input_sha256'])
if a.split=='aux':(a.tmp/'private-split.json').write_bytes(f.read_bytes())
