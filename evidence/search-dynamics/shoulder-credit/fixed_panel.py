"""Fixed original-input runs from earlier native roots; no official data, timing, or future words."""
from pathlib import Path
import sys,json,os,hashlib,gzip,subprocess,tempfile,argparse,itertools,random
here=Path(__file__).resolve().parent;repo=here.parents[2];v=repo/'evidence/validation/paired-continuations';sys.path.insert(0,str(v));from checker import Instance;from generator import gen,FAMILIES,parse_seed
sha=lambda b:hashlib.sha256(b).hexdigest()
def words():
 p=repo/'solvers/search-dynamics/protected-continuation/data/frozen-past.jsonl.gz';r={}
 for l in gzip.open(p,'rt'):
  d=json.loads(l);d0=d['past'].encode();assert sha(d0)==d['past_sha256'];r[d['case']]=next(l.partition(b' ')[2]+b'\n'for l in d0.splitlines()if l.startswith(b'root '))
 return r
def summary(info):
 def val(k):
  try:return int(k)
  except ValueError:return float(k)
 return {k:val(u) for k,u in [p.split('=',1)for p in info.strip().split()[1:]]}
def main():
 a=argparse.ArgumentParser();a.add_argument('bin',type=Path);a.add_argument('warm',type=Path);a.add_argument('output',type=Path);a.add_argument('--cache',type=Path,default=Path('/tmp/cf-shoulder-1219'));a.add_argument('--dev',type=Path,default=Path('/tmp/cf2291a-validation-1219/dev'));a.add_argument('--panel',choices=['fresh','old'],default='fresh');a.add_argument('--budget',default='1500000,7500000');a.add_argument('--seed',default='71837799,2678325991');a.add_argument('--arm',default='0,1,2,3');a.add_argument('--root-improve',type=int,default=0);a.add_argument('--size',type=int,default=0);a.add_argument('--fresh-batch',default='01');args=a.parse_args();fixed=args.bin.resolve();warm=args.warm.resolve();cache=args.cache.resolve();cache.mkdir(exist_ok=True,parents=True);rootcache=cache/'roots';rootcache.mkdir(exist_ok=True);incache=cache/'gen';incache.mkdir(exist_ok=True);opts=lambda t:list(map(int,t.split(',')));units=opts(args.budget);seeds=opts(args.seed);arms=opts(args.arm);historic=words() if args.panel=='old' else {};cases=list(sorted(historic))if historic else list(FAMILIES)
 rng=random.Random(810771);rng.shuffle(cases);working=Path(tempfile.mkdtemp(prefix='shoulder-panel-',dir='/tmp'));capt=working/'capture';args.output.parent.mkdir(parents=True,exist_ok=True);full=sha(fixed.read_bytes());oldmanifest=json.loads((v/'dev-manifest.json').read_text())['cases'] if historic else []
 with gzip.open(args.output,'wt',compresslevel=7)as out:
  for a in cases:
   if historic:
    case=a;root=historic[case];inp=args.dev/(case+'.in');manifest=next(x for x in oldmanifest if x['id']==case);data=inp.read_bytes();assert sha(data)==manifest['sha256']
   else:
    case='shoulder-'+a+'-'+args.fresh_batch+'-'+str(args.size);inp=incache/(case+'.in');sd=parse_seed('shoulder-credit-fresh-3c5de2f7-v1',a,args.fresh_batch);n=args.size or (448,500,384,500,426,478)[FAMILIES.index(a)];mp=incache/(case+'.json')
    if not inp.exists()or not mp.exists():d=gen(a,sd,n,inp);mp.write_text(json.dumps(d,sort_keys=True)+'\n')
    manifest=json.loads(mp.read_text());data=inp.read_bytes();assert sha(data)==manifest['sha256'];
    rp=rootcache/(case+'.nativewarm');
    if not rp.exists():
     y=subprocess.run([str(warm),'937184511','128'],input=data,capture_output=True,timeout=28)
     if y.returncode:
      out.write(json.dumps(dict(case=case,scope='root-construction-failure',returncode=y.returncode,stderr=y.stderr.decode(),manifest=manifest))+'\n');out.flush();print('root failure',case,y.returncode,flush=True);continue
     rp.write_bytes(y.stdout)
    root=rp.read_bytes()
   if args.root_improve:
    name=(rootcache/(case+'.'+str(args.root_improve)+'.'+full[:10]+'.native'));base=working/'base.txt';base.write_bytes(root)
    if not name.exists():
     p=subprocess.run([str(fixed),str(base),'0',str(args.root_improve),'528187654'],input=data,capture_output=True,timeout=80);assert p.returncode==0,p.stderr.decode();name.write_bytes(p.stdout)
    root=name.read_bytes()
   rootfile=working/'root.txt';rootfile.write_bytes(root);instance=Instance.read(inp);rverify=instance.judge(root,True);assert rverify['legal'],(case,rverify);rnd=random.Random(224401);jobs=list(itertools.product(units,seeds,arms));rnd.shuffle(jobs);print('case',case,'root',rverify['score'],flush=True)
   for work,seed,arm in jobs:
    capt.write_text('');p=subprocess.run([str(fixed),str(rootfile),str(arm),str(work),str(seed)],input=data,capture_output=True,env=dict(os.environ,SHOULDER_CAPTURE=str(capt)),timeout=80);assert p.returncode==0,(case,p.returncode,p.stderr[-1000:]);lines=p.stderr.decode().splitlines();sh=summary(next(x for x in lines if x.startswith('SHOULDER ')));na=summary(next(x for x in lines if x.startswith('NATIVE ')));assert na['evaluations']==work and not sh['guard'];captured={k.decode():w+b'\n' for l in capt.read_bytes().splitlines() for k,sp,w in [l.partition(b' ')]};assert captured['root']==root and captured['final']==p.stdout;c={k:instance.judge(b,True)for k,b in captured.items()};assert all(q['legal']for q in c.values());w={k:b.decode().strip()for k,b in captured.items()};row=dict(case=case,scope='historical-frozen-ordinary'if historic else'fresh-development',manifest=manifest,root_improve=args.root_improve,source_hint='ShoulderCredit fixed original-input build',fixed_binary_sha256=full,seed=seed,work=work,arm=arm,shoulder=sh,native=na,check=c,words=w);out.write(json.dumps(row,separators=(',',':'))+'\n');out.flush()
if __name__=='__main__':main()
