"""Resumable local runs. One controller at a time per run label."""
import argparse, ctypes as ct, datetime as dt, json, os, subprocess, sys, random
import shutil, time, re, zlib, concurrent.futures as futures, functools
from pathlib import Path
from cases import bench, np, OUT, HERE, WORK, spec, casefile, sha
from build import BIN,original
WIN=os.name=='nt'
PRIO=subprocess.BELOW_NORMAL_PRIORITY_CLASS | subprocess.CREATE_NO_WINDOW if WIN else 0
if WIN:
    k32=ct.windll.kernel32
    class PM(ct.Structure):
        _fields_=[('cb',ct.c_uint32),('fault',ct.c_uint32)]+[(f'f{i}',ct.c_size_t) for i in range(8)]
    class MEM(ct.Structure):
        _fields_=[('size',ct.c_uint32),('load',ct.c_uint32)]+[(f'm{i}',ct.c_uint64) for i in range(7)]
def memory():
    if WIN:
        m=MEM();m.size=ct.sizeof(m)
        if not k32.GlobalMemoryStatusEx(ct.byref(m)):raise OSError('memory status')
        return m.m1//2**20
    return 4000
def ticks():
    a,b,c=[ct.c_uint64() for _ in range(3)]
    if WIN and k32.GetSystemTimes(ct.byref(a),ct.byref(b),ct.byref(c)):return (a.value,b.value+c.value)
    return 0,0
def telemetry(p):
    if not WIN:return None,None
    h=ct.c_void_p(int(p._handle))
    a,b,c,d=[ct.c_uint64() for _ in range(4)]
    ok=k32.GetProcessTimes(h,ct.byref(a),ct.byref(b),ct.byref(c),ct.byref(d))
    t=(d.value+c.value)*1.e-7 if ok else None
    m=PM();m.cb=ct.sizeof(m)
    ok=ct.windll.psapi.GetProcessMemoryInfo(h,ct.byref(m),m.cb)
    return t,m.f0 if ok else None
def now():return dt.datetime.now(dt.timezone.utc).isoformat(timespec='milliseconds')
def dump(p,r):
    t=p.with_suffix('.tmp')
    t.write_text(json.dumps(r,ensure_ascii=True,separators=(',',':'))+'\n')
    t.replace(p)
def typed(n): return np.dtype([('t','<f8'),('loops','<i8'),('work','<i8'),('phase','<u2'),('a','<u2',n)])
def loadtrace(data,n):return np.frombuffer(zlib.decompress(data),dtype=typed(n))
def tname(label):return WORK/'runs'/label
def tracefile(path):return path.with_suffix('.trz')
def inputfile(case):return original('n48') if case=='n48' else casefile(case)
@functools.lru_cache(maxsize=8)
def readcase(case):
    inp=inputfile(case)
    h=sha(inp)
    if case!='n48':
        assert h==json.loads(inp.with_suffix('.json').read_text())['sha256']
    return bench.parse(inp),h
def key(job):
    v,case,sec,seed=job
    return f'{case}__{v}__{sec:g}__{seed}'
def point(job,folder,trace=True,extra=None,timeout=None):
    name,case,sec,seed=job
    path=folder/(key(job)+'.json')
    z,h=readcase(case)
    exe=BIN/(name+'.exe')
    target=json.loads(exe.with_suffix('.json').read_text())
    if sha(exe)!=target['exe_sha']:raise ValueError('binary mismatch '+name)
    info=dict(version=name,case=case,seconds=sec,seed=seed,input_sha=h,exe_sha=target['exe_sha'],
              source_sha=target['source_sha'],trace=trace,extra=extra)
    if path.exists():
        old=json.loads(path.read_text())
        if any(old[k]!=v for k,v in info.items()):raise ValueError('result collision '+str(path))
        if trace and old.get('events') and sha(tracefile(path))!=old['trace_sha']:raise ValueError('trace mismatch')
        return None
    part=path.with_suffix('.bin')
    raw=name.endswith('-raw')
    env=os.environ.copy()
    if raw:
        assert not trace and seed==0
    else:
        env['OFF_SECONDS']=str(sec)
        env['OFF_VARIANT']=name
        if seed:env['OFF_SEED']=str(seed)
        if trace:env['OFF_TRACE']=str(part)
    if extra:env.update({k:v.replace('%CASE%',case) for k,v in extra.items()})
    info.update(start=now(),mem_mib=memory())
    with inputfile(case).open('rb') as f:
        t=time.perf_counter()
        p=subprocess.Popen([str(exe)],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.PIPE,env=env,creationflags=PRIO)
        try:out,err=p.communicate(timeout=timeout or sec*1.25+4.)
        except subprocess.TimeoutExpired:
            p.kill()
            out,err=p.communicate()
            info['timeout']=True
        wall=time.perf_counter()-t
        cpu,rss=telemetry(p)
        if WIN:
            a,b,c,d=[ct.c_uint64() for _ in range(4)]
            if k32.GetProcessTimes(ct.c_void_p(int(p._handle)),ct.byref(a),ct.byref(b),ct.byref(c),ct.byref(d)):
                info['os_lifetime']=(b.value-a.value)*1.e-7
    info.update(stop=now(),pid=p.pid,exit=p.returncode,wall=wall,cpu=cpu,peak_ws=rss)
    msg=err.decode(errors='replace').strip()
    stats=re.search(r'^OFF ([0-9.]+) (\d+) (\d+) (\d+) (\d+)$',msg,re.M)
    if stats:
        info.update(internal=float(stats[1]),loops=int(stats[2]),steps=int(stats[3]),work=int(stats[4]),events=int(stats[5]))
    if msg and (not stats or msg!=stats[0]):info['diagnostics']=msg[:2000]
    if p.returncode or info.get('timeout'):
        info.update(status='timeout' if info.get('timeout') else 'exit',score=0)
    else:
        info.update(bench.inspect(z,out))
        if info['status']!='token':info['order']=list(map(int,out.split()))
        if trace:
            if not stats or not part.is_file():raise ValueError('no trace '+str(path))
            if part.stat().st_size!=typed(z.n).itemsize*int(stats[5]):raise ValueError('incomplete trace '+str(path))
            arr=np.fromfile(part,dtype=typed(z.n))
            if len(arr):
                if not np.array_equal(arr['a'][-1],info['order']):raise ValueError('trajectory end '+str(path))
                if (np.diff(arr['t'])<0).any():raise ValueError('clock order')
                info.update(first=float(arr['t'][0]),last=float(arr['t'][-1]),phases=np.bincount(arr['phase'],minlength=5).tolist())
            compressed=zlib.compress(arr.tobytes(),1)
            part.write_bytes(compressed)
            part.replace(tracefile(path))
            info['trace_sha']=sha(tracefile(path))
    dump(path,info)
    return info
SEED=[7189214737,3824050781,9143200423,3204478057,6182327167,9277374001,3307131779,6067990547,1130997403]
BASE=['AL262','A299','Probe']
def reference(specs,solvers=BASE):
    # Early balanced groups give full profiles while later ones are still in flight.
    # Paired seeds across solvers, separate draws between duration classes.
    rng=random.Random(9000421)
    jobs=[]
    for j in range(0,len(specs),4):
        cases=[s[0] for s in specs[j:j+4]]
        for index,sec in enumerate([5,5,25,5,5,5,25,100]):
            stage=[(v,f,sec,SEED[index]) for v in solvers for f in cases]
            rng.shuffle(stage); jobs.extend(stage)
    return jobs
def execute(label,jobs,cap,cutoff=None,trace=True,extra=None,timeout=None):
    assert len(set(key(j) for j in jobs))==len(jobs)
    folder=tname(label);folder.mkdir(parents=True,exist_ok=True)
    queue=list(reversed(jobs))
    running={}
    slots=cap
    control=WORK/(label+'.slots')
    logfile=folder/'load.tsv'
    tick=ticks();t0=time.monotonic();last=t0;streak=0
    print('START',label,len(jobs),now(),cap,trace,flush=True)
    with futures.ThreadPoolExecutor(max_workers=cap) as pool,logfile.open('a',buffering=1) as log:
        while queue or running:
            t=time.monotonic();mem=memory()
            if t-last>=5:
                a,b=ticks()
                util=100*(1-(a-tick[0])/(b-tick[1])) if b>tick[1] else -1
                tick=a,b;last=t
                if mem<1500 or util>=76:
                    slots=max(1,slots-1);streak=0
                elif mem>=1950 and util<63:
                    streak+=1
                    if streak>=3: slots=min(cap,slots+1);streak=0
                else:streak=0
                free=shutil.disk_usage(WORK).free//2**20
                print(now(),round(util,1),mem,free,slots,len(running),len(queue),sep='\t',file=log)
                if free<2400:queue.clear();print('DISK STOP',flush=True)
            requested=cap
            if control.exists():
                try:requested=int(control.read_text(encoding='utf-8-sig'))
                except ValueError:requested=1
            if requested<0 or (cutoff and time.time()>=cutoff):
                if queue:print('DRAIN',len(queue),now(),flush=True)
                queue.clear()
            while queue and len(running)<min(slots,requested) and mem>1000:
                j=queue.pop()
                if cutoff and time.time()+j[2]*1.25+6>cutoff:
                    print('DEFER',key(j),flush=True);continue
                future=pool.submit(point,j,folder,trace,extra,timeout)
                running[future]=j
            if not running:time.sleep(1);continue
            done,_=futures.wait(list(running),timeout=1,return_when=futures.FIRST_COMPLETED)
            for f in done:
                j=running.pop(f)
                r=f.result()
                if r is not None:print(key(j),r['status'],round(r['score'],7),round(r['wall'],3),r.get('cpu'),r.get('work'),r.get('events'),len(queue),flush=True)
    print('DONE',label,now(),round(time.monotonic()-t0,1),flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('mode',choices=['test','ref','pressure','deep','focus','repeat100'])
    p.add_argument('--slots',type=int,default=5)
    p.add_argument('--until',help='UTC ISO 8601 with explicit timezone')
    p.add_argument('--count',type=int,default=64)
    opt=p.parse_args()
    jobs=reference(list(spec('dev'))[:opt.count])
    raw=opt.mode=='pressure'
    if opt.mode=='test':
        jobs=[(v,c,t,SEED[i]) for i,t in enumerate([.45,2.]) for c in ['dev0-chains8480','dev0-sparse500'] for v in BASE]
    if raw:jobs=[(v+'-raw','n48',4.43 if v in ('Probe','Area') else 4.52,0) for v in BASE+['Area']]
    if opt.mode=='deep':
        jobs=[(v,f,300,SEED[8]) for f,*_ in list(spec('dev'))[:opt.count] for v in BASE]
    if opt.mode=='focus':
        cases=[list(spec('dev'))[i][0] for i in [1,3,6,9,11,13]]
        jobs=[(BASE[(j+i)%3],f,300,SEED[8]) for i,f in enumerate(cases) for j in range(3)]
    if opt.mode=='repeat100':
        jobs=[(v,f,100,153170119629) for f,*_ in list(spec('dev'))[:opt.count] for v in BASE]
        random.Random(260092).shuffle(jobs)
    execute(opt.mode,jobs,opt.slots,dt.datetime.fromisoformat(opt.until).timestamp() if opt.until else None,not raw)
