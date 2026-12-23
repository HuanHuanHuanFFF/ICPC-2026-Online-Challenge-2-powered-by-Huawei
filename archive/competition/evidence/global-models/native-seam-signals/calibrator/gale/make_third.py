#!/usr/bin/env python3
"""Private precommit for a disjoint fresh strong-solver panel; no evaluator data/outputs consulted."""
import argparse,hashlib,json,secrets,sys
from pathlib import Path
H=Path(__file__).resolve().parent;C=H.parent;V=C.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from generator import gen
p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);p.add_argument('--release',action='store_true');a=p.parse_args();D=a.tmp/'third';D.mkdir(exist_ok=True,parents=True);f=a.tmp/'strong-private.json';sc=H/'third-commitment.json';sha=lambda a:hashlib.sha256(a).hexdigest()
if a.release:
    assert sha(f.read_bytes())==json.loads(sc.read_text())['manifest_sha256'];(H/'third-release.json').write_bytes(f.read_bytes());raise SystemExit
if sc.exists():
    if not (H/'third-release.json').exists():raise SystemExit('already frozen; await release')
    m=json.loads((H/'third-release.json').read_text());assert sha((H/'third-release.json').read_bytes())==json.loads(sc.read_text())['manifest_sha256'];cases=m['cases']
    for r in cases:assert gen(r['family'],int(r['seed']),r['n'],D/(r['id']+'.in'))['sha256']==r['input_sha256']
    f.write_bytes((H/'third-release.json').read_bytes());raise SystemExit
fam=['wide-mesh','chain-braid','window-pins','fee-front','directed-affinity','risk-coupled'];sizes=[455,485,402,493,441,454];nonce=secrets.token_hex(24);cases=[]
for ix,fa in enumerate(fam):
    for j in range(2):
        tag=f'third-{fa}-{j}';nums=[str(int.from_bytes(hashlib.sha256(f'{nonce}:{tag}:{x}'.encode()).digest()[:8],'big')or 2)for x in ['graph','native0','native1']];size=sizes[ix]-j*11;gs=gen(fa,int(nums[0]),size,D/(tag+'.in'));cases.append(dict(id=tag,family=fa,n=size,seed=nums[0],teacher_seeds=nums[1:],input_sha256=gs['sha256']))
f.write_text(json.dumps(dict(nonce=nonce,cases=cases),sort_keys=True,indent=1)+'\n');f.chmod(0o600);sc.write_text(json.dumps(dict(protocol_sha256=sha((H/'STRONG-PROTOCOL.md').read_bytes()),generator_sha256=sha((V/'generator.py').read_bytes()),manifest_sha256=sha(f.read_bytes()),input_sha256=[s['input_sha256']for s in cases],prior_chart_sha256=sha((C/'aux-evaluation.json.gz').read_bytes())),sort_keys=True,indent=1)+'\n')
print('fresh third',len(cases),sha(sc.read_bytes()))
