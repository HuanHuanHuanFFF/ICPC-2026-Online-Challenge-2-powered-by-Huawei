"""CPU-pinned, 5 CPU s / 256 MiB official-format probes; one solver child at a time.
Commit/source and binary fingerprints, not executable names, determine identity.
Audited charts must read only observations whose graph/binary hashes match the
frozen design. Live machine wall time is NOT an official Codeforces result.
"""
import argparse,os,sys,subprocess,time,resource,json,hashlib,fcntl,random,pathlib,datetime,signal,math,statistics
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
from judge import Instance
R=pathlib.Path(__file__).resolve().parents[1];STOP=datetime.datetime.fromisoformat('2026-12-19T06:00:00+00:00').timestamp()
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def iso():return datetime.datetime.now(datetime.timezone.utc).isoformat(timespec='seconds')
def limited(cpu):
 os.sched_setaffinity(0,{cpu})
 resource.setrlimit(resource.RLIMIT_CPU,(5,5));resource.setrlimit(resource.RLIMIT_AS,(256<<20,256<<20));resource.setrlimit(resource.RLIMIT_CORE,(0,0))
def run(path,case,out,env,core):
 t=time.monotonic()
 with path.open('rb')as f, out.with_suffix('.out').open('wb')as g,out.with_suffix('.log').open('wb')as h:
  pp=subprocess.Popen([str(case)],stdin=f,stdout=g,stderr=h,env=env,preexec_fn=lambda:limited(core),close_fds=True)
  while True:
   pid,status,ru=os.wait4(pp.pid,os.WNOHANG)
   if pid:
    pp.returncode=os.waitstatus_to_exitcode(status);break
   if time.monotonic()-t>90 or time.time()>=STOP:
    pp.kill();_,status,ru=os.wait4(pp.pid,0);pp.returncode=os.waitstatus_to_exitcode(status);break
   time.sleep(.035)
 dur=time.monotonic()-t;return {'rc':pp.returncode,'u':ru.ru_utime,'s':ru.ru_stime,'cpu':ru.ru_utime+ru.ru_stime,'wall':dur,'rss_kib':ru.ru_maxrss}
def main():
 p=argparse.ArgumentParser();p.add_argument('--label',required=True);p.add_argument('--split',default='h10-independent');p.add_argument('--ids',default='0,1,2,3,4,5,6,7,8,9');p.add_argument('--seeds',default='14536031621304249141');p.add_argument('--limit',type=float,default=4.52);p.add_argument('--cpu',type=int,default=7);p.add_argument('--arms',default='base,shadow,take,repeat');p.add_argument('--candidate',default='bin/tree');p.add_argument('--modes');p.add_argument('--formal',action='store_true');p.add_argument('--seed-offset',type=int,default=0)
 a=p.parse_args();d=R/'runs'/a.label;d.mkdir(exist_ok=True,parents=True);m=json.loads((R/'inputs'/a.split/'manifest.json').read_text());m=m['cases'] if isinstance(m,dict)else m
 ids=list(range(len(m))) if a.ids=='all' else list(map(int,a.ids.split(',')))
 modes={'base':('bin/base',{}),'repeat':('bin/base',{}),
 'take':(a.candidate,{'PF_MODE':'2'}),'shadow':(a.candidate,{'PF_MODE':'1'}),
 'single':(a.candidate,{'PF_MODE':'2','PF_LAYERS':'1'}),'noadapt':(a.candidate,{'PF_MODE':'2','PF_ADAPT':'0'}),
 'nohist':(a.candidate,{'PF_MODE':'2','PF_HIST':'0'}),'two':(a.candidate,{'PF_MODE':'2','PF_LAYERS':'2'}),'selfbase':(a.candidate,{'PF_MODE':'0'})}
 if a.modes:modes.update(json.loads((R/a.modes).read_text()))
 arms=a.arms.split(',');info={z:dict(path=modes[z][0],sha256=sha(R/modes[z][0]),env=modes[z][1])for z in arms}
 seeds=list(map(int,a.seeds.split(',')));plan=dict(split=a.split,ids=ids,inputs=[(m[i]['path'],m[i]['sha256']) for i in ids],arms=info,seeds=seeds,limit=a.limit,cpu=a.cpu,formal=a.formal,order_offset=a.seed_offset)
 design=d/'design.json';buf=json.dumps(plan,indent=2,sort_keys=True)+'\n'
 if design.exists():assert design.read_text()==buf,'do not overwrite a changed frozen design'
 else:design.write_text(buf)
 todo=[]
 for j,i in enumerate(ids):
  for k,seed in enumerate(seeds):
   # Latin rotation, not a result-dependent order; also rotate round two backwards.
   h=(j+k+a.seed_offset)%len(arms);zz=arms[h:]+arms[:h];zz=zz[::-1]if k%2 else zz
   todo.extend((i,seed,z)for z in zz)
 seen={};result=d/'runs.jsonl'
 if result.exists():
  for line in result.read_text().splitlines():
   row=json.loads(line);seen[(row['id'],row['seed'],row['arm'])]=row
 loaded={};fl=open(R/'handoff/benchmark.lock','a')
 start=time.time()
 for count,(i,seed,z) in enumerate(todo):
  if (i,seed,z)in seen:continue
  if time.time()+95>=STOP:print('hard stop drain');break
  c=m[i];path=R/c['path']
  if i not in loaded:
   assert sha(path)==c['sha256'];loaded[i]=Instance(path)
  stem=d/f'{i:02d}_{seed}_{z}';state=info[z]
  env=dict(os.environ,CF_SEED=str(seed),CF_LIMIT=str(a.limit),PF_PRINT='1',**state['env'])
  # Whole host token: formal 5s paired runs NEVER overlap any approved scoped
  # background compiler/search (which uses a shared non-formal lock).
  fcntl.flock(fl,fcntl.LOCK_EX if a.formal else fcntl.LOCK_SH)
  data=run(path,R/state['path'],stem,env,a.cpu)
  fcntl.flock(fl,fcntl.LOCK_UN)
  sc=loaded[i].judge(stem.with_suffix('.out').read_bytes())
  if data['rc']!=0:sc=dict(valid=False,reason='exit '+str(data['rc']),score=0.,judged=sc)
  lines=stem.with_suffix('.log').read_text(errors='replace').splitlines();tags=[l for l in lines if l.startswith(('PF','CUT','TRAIL','HINGE','EVI','VOLT','PORT','GLOBAL'))]
  row={'time':iso(),'id':i,'seed':seed,'arm':z,'case':c['path'],'source_input_sha256':c['sha256'],'binary_sha256':state['sha256'],'output_sha256':sha(stem.with_suffix('.out')),'telemetry':tags,'official':False,'formal':a.formal,**data,**sc}
  with result.open('a')as f:f.write(json.dumps(row,separators=(',',':'))+'\n');f.flush()
  seen[i,seed,z]=row
  print(f"{count+1}/{len(todo)} {c['family']} {seed} {z} {sc['score']:.7f} legal={sc['valid']} cpu={data['cpu']:.3f} rss={data['rss_kib']}KiB",flush=True)
  if len(loaded)>2:loaded.pop(next(iter(loaded)))
 print('recorded',len(seen),'elapsed',time.time()-start)
if __name__=='__main__':main()
