from pathlib import Path
import hashlib, shutil, json
r=Path('build/cf2291/r17')
d=Path((r.parent/'r15/runtime.txt').read_text().strip())
a=Path('research/experiments/r17')
cp=a.parents[1]
e=a.parent/'evox'
fixed=a.parent/'round14/official'
def source(id):return next((cp/'solvers').glob(f'CF2291A-*-V{id}.cpp'))
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
assert sha(source(29))=='047c8644abf48f39dc6bbec0aa259d6919ef28c26be9a80700d30798a34f541d'
