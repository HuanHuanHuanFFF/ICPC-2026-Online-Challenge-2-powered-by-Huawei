"""Paired CPU-time synthetic benchmark; no official instances. Each record writes immediately. Env parameters only active under LOCAL builds.
python3 study.py R1hold hold 740041 - ref MAX1
python3 study.py trace1 dev 740031 77,89 base:trace feed:trace:FEED=.1
"""
import os
os.environ['OPENBLAS_NUM_THREADS']='1'
import argparse,time,random,pathlib,hashlib,json,sys,math,statistics,re,subprocess,concurrent.futures
from pathlib import Path
import numpy as np
import bench
def digest(path):
 return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def prep(path):
 if not path.exists():
  kind,n,seed=path.stem.split('-')
  if kind.startswith(('tile','perturb','chainsopt')):
   import hard;hard.make(kind,int(n),int(seed))
  else:bench.prep(path)
 return str(path)
def trial(t):
 tag,binary,label,case,algoseed,opts,seconds=t
 path=Path(case);name=path.stem+('_'+str(algoseed) if algoseed!=None else '')
 rd=Path('results',tag,label);rd.mkdir(parents=True,exist_ok=True);rec=rd/(name+'.json')
 z=bench.parse(path)
 env=os.environ.copy()
 if algoseed is not None:env['SEED_OVERRIDE']=str(algoseed)
 if seconds:env['SECONDS_OVERRIDE']=str(seconds)
 env.update(opts)
 tm=time.perf_counter()
 with open(path,'rb') as f:
  p=subprocess.run(['bin/monitor',binary],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=45,env=env)
 wall=time.perf_counter()-tm
 out=bench.inspect(z,p.stdout) if p.returncode==0 else dict(score=0.,status='exit'+str(p.returncode))
 diag=p.stderr.decode('utf8','replace'); rs=re.search(r'RUSAGE ([.0-9]+) ([.0-9]+) ([0-9]+)',diag)
 out.update(seed=algoseed,case=path.stem,label=label,opts=opts,seconds=seconds,wall=wall,cpu=float(rs[1])+float(rs[2]) if rs else None,rss=int(rs[3]) if rs else None,diag=diag,input_sha=digest(path),binary_sha=digest(binary))
 (rd/(name+'.out')).write_bytes(p.stdout);(rd/(name+'.log')).write_text(diag)
 tmp=rec.with_suffix('.tmp');tmp.write_text(json.dumps(out,indent=2));tmp.replace(rec)
 return out
def load(tag):
 root=Path('results',tag);args=json.loads((root/'args.json').read_text());lab=[s.split(':')[0] for s in args['solvers']]; rows={}
 for k in lab:
  for p in (root/k).glob('*.json'):
   r=json.loads(p.read_text());rows.setdefault((r['case'],r['seed']),{})[k]=r
 return args,lab,{k:v for k,v in rows.items() if len(v)==len(lab)}
def compare(tag):
 args,lab,rows=load(tag)
 print('======',tag,len(rows),len(lab),'======')
 if not rows:return
 print('case'.ljust(26),*(k.rjust(12) for k in lab))
 for k,v in sorted(rows.items(),key=lambda q:str(q[0])):
  print((k[0]+':'+str(k[1])).ljust(26),*('%+12.6f'%(v[l]['score']-(v[lab[0]]['score'] if i else 0)) for i,l in enumerate(lab)))
 for i,l in enumerate(lab):
  vals=np.array([v[l]['score']-(v[lab[0]]['score'] if i else 0) for v in rows.values()])
  fam={}
  for k,x in zip(rows,vals):fam.setdefault(k[0].split('-')[0],[]).append(x)
  y=np.array([np.mean(arr) for arr in fam.values()]);rng=np.random.default_rng(19865);ci=np.quantile(rng.choice(y,(10000,len(y)),replace=True).mean(axis=1),[.025,.975])
  vs=[v[l] for v in rows.values()]; col=lambda k:max(r.get(k) or 0 for r in vs)
  print('%s sum %+.6f mean %+.6f median %+.6f W/T/L %d/%d/%d trimmed1 %+.6f family_mean %+.6f 95%% family bootstrap [%.6f,%.6f] OK %d/%d CPU %.5f RSS %d KiB WALL %.5f'%(l,vals.sum(),vals.mean(),np.median(vals),(vals>1.e-8).sum(),(abs(vals)<=1.e-8).sum(),(vals<-1.e-8).sum(),np.sort(vals)[1:-1].sum(),y.mean(),*ci,sum(r['status']=='ok' for r in vs),len(vs),col('cpu'),col('rss'),col('wall')))
def main():
 if sys.argv[1]=='show':
  for tag in sys.argv[2:]:compare(tag)
  return
 ap=argparse.ArgumentParser()
 ap.add_argument('tag');ap.add_argument('suite');ap.add_argument('seeds');ap.add_argument('repeat');ap.add_argument('solvers',nargs='+');ap.add_argument('--jobs',type=int,default=3);ap.add_argument('--seconds',type=float,default=0);ap.add_argument('--planseed',type=int,default=31772)
 a=ap.parse_args()
 root=Path('results',a.tag);root.mkdir(exist_ok=True,parents=True);cfg=root/'args.json'
 args=vars(a).copy();args.pop('jobs')
 jobs=[];rng=random.Random(a.planseed);solvers=[]
 for spec in a.solvers:
  u=spec.split(':');binary='bin/'+(u[1] if len(u)>1 else u[0]);opts=dict(t.split('=') for t in u[2].split(',')) if len(u)>2 else {}
  solvers.append((u[0],binary,opts))
 args['sha']={b:digest(b) for k,b,_ in solvers}
 if cfg.exists():assert args==json.loads(cfg.read_text()),'configuration changed'
 else:cfg.write_text(json.dumps(args,indent=2))
 if a.suite=='stress': a.suite=Path('hard.suite').read_text().strip()+' '+bench.SUITES['smoke']
 paths=[p for p in bench.paths(a) if not p.stem.startswith('example')]
 seeds=[None] if a.repeat=='-' else list(map(int,a.repeat.split(',')));seq=[(p,s) for p in paths for s in seeds];rng.shuffle(seq)
 for p,s in seq:
  name=p.stem+('_'+str(s) if s!=None else '')
  rng.shuffle(solvers)
  for label,b,opts in solvers:
   if (root/label/(name+'.json')).exists(): continue
   jobs.append((a.tag,b,label,p,s,opts,a.seconds))
 with concurrent.futures.ProcessPoolExecutor(a.jobs) as pool:
  list(pool.map(prep,paths))
  for i,z in enumerate(pool.map(trial,jobs)):
   if z['status']!='ok' or i%10==0:print('%d/%d %s %s %.6f %s'%(i+1,len(jobs),z['label'],z['case'],z['score'],z['status']),flush=True)
 compare(a.tag)
if __name__=='__main__':main()
