"""Read only 100 archived records. This phase does not open any subsequent/final route."""
from pathlib import Path
import struct,json,hashlib
b=Path(__file__).resolve().parents[1];m=json.loads((b.parent/'inputs/h10-independent/manifest.json').read_text());files=[]
for i,c in enumerate(m['cases'][:10]):
 n=c['n'];fmt=struct.Struct('<d'+'i'*(2*n));old=set();low={};rec=set()
 with (b.parent/'artifact/lossdata'/f'{i}.bin').open('rb') as f:
  for j in range(100):
   v=fmt.unpack(f.read(fmt.size));a=v[1:n+1];don=v[n+1:]
   old.update(zip(a,a[1:]));e=set(zip(don,don[1:]));rec=e
   for l in e:low[l]=low.get(l,0)+1
 fr=b/'frozen'/f'{i}.root';fr.write_text(' '.join(map(str,a))+'\n')
 file=b/'frozen'/f'{i}.supply';file.write_text(''.join(f'{x} {y} {int((x,y) in old)} {low.get((x,y),0)} {int((x,y)in rec)}\n'for x,y in sorted(old|set(low))))
 files.append(dict(i=i,n=n,family=c['family'],graph=Path(c['path']).name,time=v[0],read_bytes=fmt.size*100,
                   root_sha256=hashlib.sha256(fr.read_bytes()).hexdigest(),bank_sha256=hashlib.sha256(file.read_bytes()).hexdigest(),support=len(old|set(low))))
(b/'frozen/dev_index.json').write_text(json.dumps(files,indent=2));print('prefixes, hashes',len(files),sum(r['read_bytes'] for r in files))
