"""One foreground process at low priority. Ledger charges compiler trees at wall time."""
import datetime, ctypes, subprocess, time, os, sys, json
from pathlib import Path
here=Path(__file__).resolve().parent
root=here.parents[3]
out=root/'build/cf2291/offline10h/corridor'
out.mkdir(parents=True,exist_ok=True)
ledger=out/'cpu.jsonl'
for key in ('OMP_NUM_THREADS','OPENBLAS_NUM_THREADS','MKL_NUM_THREADS','NUMEXPR_NUM_THREADS'):
    os.environ[key]='1'

def usage():
    return sum(x['charged'] for x in map(json.loads,ledger.read_text().splitlines())) if ledger.exists() else 0.

def run(args,limit,stdin=None,dest=None):
    start=datetime.datetime.now(datetime.timezone.utc)
    t=time.perf_counter()
    if usage()+limit>4500: raise ValueError('shared CPU budget reserve')
    if (out/'PAUSE').exists():raise RuntimeError('paused by coordinator')
    if os.name=='nt':
        class Memory(ctypes.Structure):
            _fields_=[('size',ctypes.c_uint32),('percent',ctypes.c_uint32)]+[(f'm{i}',ctypes.c_uint64) for i in range(7)]
        mem=Memory();mem.size=ctypes.sizeof(mem)
        if ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(mem)) and mem.m1<2150*1024**2:
            raise RuntimeError('pause low memory')
    prio=subprocess.BELOW_NORMAL_PRIORITY_CLASS | subprocess.CREATE_NO_WINDOW if os.name=='nt' else 0
    cmd=[sys.executable,'-B',*args] if args[0].endswith('.py') else args
    if cmd[0].endswith('.exe') and not Path(cmd[0]).is_absolute():
        cmd=[str((here/cmd[0]).resolve()),*cmd[1:]]
    p=subprocess.Popen(cmd,cwd=here,creationflags=prio,stdin=stdin,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    try:
        data=p.communicate(timeout=limit)[0]
        if dest:dest.write_bytes(data)
        else:sys.stdout.buffer.write(data);sys.stdout.buffer.flush()
    except BaseException:
        p.kill()
        p.wait()
        raise
    finally:
        wall=time.perf_counter()-t
        cpu=wall
        rss=None
        if os.name=='nt':
            class PM(ctypes.Structure):
                _fields_=[('cb',ctypes.c_uint32),('fault',ctypes.c_uint32)]+[(f'f{i}',ctypes.c_size_t) for i in range(8)]
            pm=PM()
            pm.cb=ctypes.sizeof(pm)
            h=ctypes.c_void_p(int(p._handle))
            if ctypes.windll.psapi.GetProcessMemoryInfo(h,ctypes.byref(pm),pm.cb):
                rss=pm.f0
            times=[ctypes.c_ulonglong() for _ in range(4)]
            if ctypes.windll.kernel32.GetProcessTimes(h,*(ctypes.byref(v) for v in times)):
                cpu=sum(v.value for v in times[2:])*1e-7
        charged=max(wall,cpu) if args[0] in ('g++','clang++') else cpu
        detail=dict(start=start.isoformat(),args=args,rc=p.returncode,wall=wall,cpu=cpu,charged=charged,peak=rss)
        with ledger.open('a') as f:print(json.dumps(detail),file=f)
        print('C:',args[0],p.returncode,'wall',round(wall,3),'proc_cpu',round(cpu,3),'peak',rss,'ledger',round(usage(),3),flush=True)
    return p.returncode
if __name__=='__main__':
    sys.exit(run(sys.argv[2:],int(sys.argv[1])))
