#!/usr/bin/env python3
import argparse,hashlib,json,secrets,sys
from pathlib import Path
H=Path(__file__).resolve().parent;V=H.parents[2]/'validation/paired-continuations';sys.path.insert(0,str(V));from generator import gen
hash_=lambda b:hashlib.sha256(b).hexdigest()
p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);p.add_argument('--release',action='store_true');a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);priv=a.tmp/'private-split.json';commit=H/'split-commitment.json'
if a.release:
    m=json.loads(priv.read_text());c=json.loads(commit.read_text());assert hash_(priv.read_bytes())==c['aux_manifest_sha256'];(H/'aux-release.json').write_bytes(priv.read_bytes());raise SystemExit
if commit.exists():raise SystemExit('split already frozen; regenerate with regen.py after release')
fam=['wide-mesh','chain-braid','window-pins','fee-front','directed-affinity','risk-coupled'];sz=[448,480,384,478,426,452];nonce=secrets.token_hex(24)
train=[];test=[]
for split,fs,num in [('train',fam[:4],3),('aux',fam,2)]:
    for f in fs:
        for draw in range(num):
            D=f'{split}-{f}-{draw}';salt='calibrator-v1-selftrain'if split=='train'else nonce
            seed=int.from_bytes(hashlib.sha256(f'{salt}/{D}/graph'.encode()).digest()[:8],'big');rr=[int.from_bytes(hashlib.sha256(f'{salt}/{D}/teacher/{i}'.encode()).digest()[:8],'big') or 1 for i in range(2)]
            root=a.tmp/split;root.mkdir(exist_ok=True);n=sz[fam.index(f)]-draw*13
            info=gen(f,seed,n,root/(D+'.in'));row={'id':D,'family':f,'n':n,'seed':str(seed),'teacher_seeds':list(map(str,rr)),'input_sha256':info['sha256'],'draw':draw,'ood_family':f not in fam[:4]}
            (train if split=='train'else test).append(row)
(H/'train-manifest.json').write_text(json.dumps(train,sort_keys=True,indent=1)+'\n');priv.write_text(json.dumps({'aux_nonce':nonce,'cases':test},sort_keys=True,indent=1)+'\n');priv.chmod(0o600)
commit.write_text(json.dumps({'design_sha256':hash_((H/'FROZEN-DESIGN.md').read_bytes()),'generator_sha256':hash_((V/'generator.py').read_bytes()),'train_manifest_sha256':hash_((H/'train-manifest.json').read_bytes()),'aux_manifest_sha256':hash_(priv.read_bytes()),'aux_input_sha256':[r['input_sha256'] for r in test],'n_train':len(train),'n_aux':len(test),'scope':'private independent synthetic calibration panel; no real hidden or validator datasets'},sort_keys=True,indent=1)+'\n')
print('fresh split committed',len(train),len(test),hash_(commit.read_bytes()))
