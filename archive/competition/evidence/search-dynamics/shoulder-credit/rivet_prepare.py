from pathlib import Path
import sys,subprocess,json,argparse
from fixed_panel import gen,FAMILIES,parse_seed,sha,Instance
a=argparse.ArgumentParser();a.add_argument('warm',type=Path);a.add_argument('batches',nargs='+');a.add_argument('--cache',type=Path,default=Path('/tmp/cf-shoulder-1219'));p=a.parse_args();g=p.cache/'gen';r=p.cache/'roots';g.mkdir(exist_ok=True,parents=True);r.mkdir(exist_ok=True,parents=True)
for batch in p.batches:
 for j,a0 in enumerate(FAMILIES):
  case=f'shoulder-{a0}-{batch}-0';n=(448,500,384,500,426,478)[j];ip=g/(case+'.in');mp=g/(case+'.json');sd=parse_seed('shoulder-credit-fresh-3c5de2f7-v1',a0,batch)
  if not ip.exists()or not mp.exists():mp.write_text(json.dumps(gen(a0,sd,n,ip),sort_keys=True)+'\n')
  assert sha(ip.read_bytes())==json.loads(mp.read_text())['sha256'];rt=r/(case+'.nativewarm')
  if not rt.exists():
   q=subprocess.run([str(p.warm.resolve()),'937184511','128'],input=ip.read_bytes(),capture_output=True,timeout=80);assert q.returncode==0,(case,q.stderr);rt.write_bytes(q.stdout)
  assert Instance.read(ip).judge(rt,True)['legal'];print(case,flush=True)
