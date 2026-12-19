"""Fixed-work mechanistic replay, not a five-second paid end-to-end claim."""
import argparse,csv,json,hashlib,gzip,subprocess,tempfile,itertools
from pathlib import Path
from decimal import Decimal as D
import sys
H=Path(__file__).resolve().parent;V=H.parents[1]/'validation/paired-continuations';sys.path.insert(0,str(V));from checker import Instance
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 p=argparse.ArgumentParser();p.add_argument('replay',type=Path);p.add_argument('graphs',type=Path);a=p.parse_args();E=a.replay.resolve();G=a.graphs.resolve()
 ir=H.parents[1]/'global-models/diverse-parent-corridors/early-roots'
 out=H/'raw-bundle-replay';out.mkdir(exist_ok=True)
 for idx,dirs in itertools.groupby(sorted((H/'raw-bundle').glob('seed*.perm/*.json')),key=lambda p:p.parent.name):
  for mp in dirs:
   name=mp.stem;meta=json.loads(mp.read_bytes());m=meta['best'];ip=G/(name+'.in');pp=ir/name/idx;rp=out/(name+'-'+idx+'.json.gz')
   if rp.exists():continue
   assert sha(ip)==meta['input'];g=Instance.read(ip);src=g.judge(pp,True);assert src['legal']and src['order_sha256']==meta['parent'];orig=pp.read_bytes().strip();val=orig
   if m:
    for ln in gzip.decompress(mp.with_suffix('.words.gz').read_bytes()).splitlines():
     k=ln.split(maxsplit=3)
     if [s.decode() for s in k[:3]]==m[1:4]:
      val=k[3];break
    z=g.judge(val+b'\n',True);assert z['order_sha256']==m[-1]
   with tempfile.TemporaryDirectory() as t:
    entries=[]
    for b in (3000000,15000000):
     for s in (0,1):
      seed=int.from_bytes(hashlib.sha256(f'consensus-joins/replay-v1/{name}/{idx}/{s}'.encode()).digest()[:7],'big')
      cache={}
      for arm,start in [('discard',orig),('adopt',val)]:
       if start in cache:r=dict(cache[start]);r['alias']=True
       else:
        pf=Path(t)/'past';pf.write_bytes(b'root '+start+b'\ndonor '+start+b'\n')
        z=subprocess.run([E,pf,'0',str(b),str(seed)],input=ip.read_bytes(),capture_output=True,check=True);w=dict(x.split('=') for l in z.stderr.decode().splitlines() if l.startswith('FIXED arm=') for x in l.split()[1:]);assert int(w['actual'])==b
        chk=g.judge(z.stdout,True);assert chk['legal'];r=dict(checked=chk,word=z.stdout.decode().strip(),alias=False,counters=w);cache[start]=r
       entries.append(dict(arm=arm,seed=seed,quota=b,**r))
    content=dict(replay_sha=sha(E),input=meta['input'],parent=src['order_sha256'],adopted=m is not None,stage=idx,source=name,one_parent_cpu_generator=meta['cpu'],gain=0 if not m else m[0],runs=entries)
    tmp=rp.with_suffix('.tmp');tmp.write_bytes(gzip.compress(json.dumps(content,separators=(',',':')).encode(),mtime=0));tmp.replace(rp)
   print(name,idx,len(entries),flush=True)
if __name__=='__main__':main()
