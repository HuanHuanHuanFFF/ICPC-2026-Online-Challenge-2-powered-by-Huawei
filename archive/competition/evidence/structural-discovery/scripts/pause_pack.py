# Administrative freeze only: no experiment or evaluation.
from pathlib import Path
import hashlib,tarfile,os
r=Path(__file__).resolve().parents[1]
paths=[]
for d in ('notes','raw','src','tests','scripts','cutprice','trailbank'):
 paths.extend(x for x in (r/d).rglob('*')if x.is_file() and '__pycache__' not in x.parts and not x.is_symlink())
for x in (r/'handoff').iterdir():
 if x.is_file() and x.name not in ('pause-kit.tgz','evidence-sha256.tsv','pause-digests.txt','benchmark.lock'):paths.append(x)
paths=sorted(set(paths))
manifest=r/'handoff/evidence-sha256.tsv';manifest.write_text('path\tbytes\tsha256\n'+''.join(f'{p.relative_to(r)}\t{p.stat().st_size}\t{hashlib.sha256(p.read_bytes()).hexdigest()}\n' for p in paths))
pack=r/'handoff/pause-kit.tgz'
include=[p for p in paths if p.stat().st_size<=256*1024 and 'artifact' not in p.parts and 'inputs' not in p.parts and 'verifier' not in p.parts and 'frozen-prefix' not in p.parts and p.suffix not in ('.bin','.in')]
with tarfile.open(pack,'w:gz',compresslevel=6)as z:
 for p in include+[manifest]:z.add(p,arcname=str(p.relative_to(r)),recursive=False)
assert pack.stat().st_size<=5*1024**2
dig=r/'handoff/pause-digests.txt';dig.write_text(''.join(f'{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}\n'for p in [manifest,pack,r/'src/ForestBridge.cpp']))
print('manifest files',len(paths),'kit files',len(include)+1,'bytes',pack.stat().st_size);print(dig.read_text())
