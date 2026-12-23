from pathlib import Path
import hashlib,json,struct,numpy as np,sys
D=Path(__file__).resolve().parents[1];A=D.parent/'artifact';H=D.parents[1]/'combo-10h';M=json.loads((H/'inputs/h10-independent/manifest.json').read_text())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
assert sha(H/'inputs/h10-independent/manifest.json')=='d37a808287c515f93f26041f0aff27895dbd4aeb90fae3c8f25d53764bf06ee8'
entries=[]
for i,c in enumerate(M['cases'][:10]):
 f=H/c['path'];n=c['n']; assert sha(f)==c['sha256']
 # Read only the chronological prefix, not the suffix even for validation.
 raw=A/f'lossdata/{i}.bin';N=100;z=(2*n+2)*4
 with raw.open('rb') as inp: b=inp.read(N*z)
 assert len(b)==N*z
 dt=np.dtype([('t','<f8'),('a','<i4',n),('b','<i4',n)]);v=np.frombuffer(b,dtype=dt)
 assert v.size==N and np.all(np.diff(v['t'])>=0) and all(np.array_equal(np.sort(arr),np.arange(n)+1)for y in v for arr in [y['a'],y['b']])
 ff=D/f'prefix/{i}.pre';ff.write_bytes(b);(D/f'prefix/{i}.root').write_text(' '.join(map(str,v[-1]['a']))+'\n')
 entries.append(dict(id=i,graph=str(f),graph_sha=c['sha256'],family=c['family'],n=n,prefix_sha=sha(ff),samples=N,t_final=float(v[-1]['t']),root_sha=sha(D/f'prefix/{i}.root')))
(D/'raw/prefix_manifest.json').write_text(json.dumps(entries,indent=2)+'\n')
print('frozen',[(x['id'],x['samples'],x['n']) for x in entries])
