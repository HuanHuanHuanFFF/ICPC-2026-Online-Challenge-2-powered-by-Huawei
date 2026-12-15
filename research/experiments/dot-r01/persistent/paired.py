"""Interleave deterministic evaluation blocks to reduce local host load bias.
python3 paired.py --suite dev --seed 13 --repeat 2,3,4 --seconds 1.0 d7 d11
Optionally use tag:binary:environment with comma-separated overrides."""
import os
os.environ['OPENBLAS_NUM_THREADS']='1'
import bench
from pathlib import Path
import argparse,itertools,random,json,statistics,math,concurrent.futures,time
def worker(item):
 seq,solvers,p,seed,tm,out=item
 rng=random.Random(seq*867+jitter(p)+seed*789)
 order=list(range(len(solvers)));rng.shuffle(order)
 res=[None]*len(solvers)
 for i in order:
  name,binary,opts=solvers[i]
  subdir=Path(out,name);subdir.mkdir(exist_ok=True,parents=True)
  res[i]=bench.trial((binary,p,tm,seed,subdir,opts))
 return p.stem,seed,res
def jitter(p):
 return sum((i+17)*(ord(c)%71) for i,c in enumerate(p.stem))
def summary(data,solvers):
 labels=[a[0] for a in solvers]
 print('name'.ljust(23),' '.join(l.rjust(12) for l in labels))
 byname={}
 for k,seed,r in data:
  if k not in byname:byname[k]=[]
  byname[k].append([z['score']-(r[0]['score'] if i else 0) for i,z in enumerate(r)])
 for k,v in sorted(byname.items()):
  print(k.ljust(23),' '.join('%12.5f'%statistics.mean(s) for s in zip(*v)))
 for i,l in enumerate(labels):
  vals=[v[i] for k in byname for v in byname[k]]
  casevals=[statistics.mean(v[i] for v in byname[k]) for k in byname]
  print(l,'sum','%.5f'%sum(casevals),'mean','%.5f'%statistics.mean(vals),'median','%.5f'%statistics.median(vals),'95% across cases','%.5f'%(1.96*statistics.stdev(casevals)/math.sqrt(len(casevals)) if len(casevals)>1 else 0),'wins',sum(v>1e-8 for v in vals),'/',len(vals),'legal',sum(r[i]['status']=='ok' for k,seed,r in data))
def main():
 p=argparse.ArgumentParser()
 p.add_argument('--suite',default='dev');p.add_argument('--seed',dest='seeds',default='13');p.add_argument('--repeat',default='2,3');p.add_argument('--seconds',type=float,default=1.0);p.add_argument('--jobs',type=int,default=5);p.add_argument('--tag',default='')
 p.add_argument('solvers',nargs='+');a=p.parse_args()
 solvers=[]
 for spec in a.solvers:
  vals=spec.split(':')
  name=vals[0];binary='bin/'+(vals[1] if len(vals)>1 else name);opts=vals[2].replace(',',' ') if len(vals)>2 else ''
  assert Path(binary).exists(),binary
  solvers.append((name,binary,opts))
 directory=Path('results',a.tag if a.tag else 'P-'+'-'.join(s[0] for s in solvers));directory.mkdir(exist_ok=True,parents=True)
 paths=[p for p in bench.paths(a) if not p.stem.startswith('example')]
 seq=[(p,int(s)) for s in a.repeat.split(',') for p in paths];random.Random(37).shuffle(seq)
 jobs=[(i,solvers,p,seed,a.seconds,directory) for i,(p,seed) in enumerate(seq)];data=[]
 with concurrent.futures.ProcessPoolExecutor(a.jobs) as pool:
  list(pool.map(bench.prep,paths))
  for x in pool.map(worker,jobs):
   data.append(x)
   if len(data)%10==0:print(len(data),'/',len(seq),'done',flush=True)
   Path(directory,'pairs.json').write_text(json.dumps({'args':vars(a),'solvers':solvers,'pairs':data}))
 summary(data,solvers)
if __name__=='__main__':main()
