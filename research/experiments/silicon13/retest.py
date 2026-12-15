"""Second language screen. Measure Windows process CPU as well as wall time."""
from lab import *
import ctypes,shutil
from ctypes import wintypes
gt=ctypes.WinDLL("kernel32",use_last_error=True).GetProcessTimes
gt.argtypes=[wintypes.HANDLE]+[ctypes.POINTER(ctypes.c_ulonglong)]*4
gt.restype=wintypes.BOOL
def cpu(p):
    t=[ctypes.c_ulonglong() for _ in range(4)]
    if not gt(p._handle,*map(ctypes.byref,t)):raise ctypes.WinError(ctypes.get_last_error())
    return (t[2].value+t[3].value)/1e4
jdk=Path(os.environ.get('PERF_JDK',Path(shutil.which('javac')).parents[1]))/'bin'
cfg={'cpp':[d/'cutpp.exe'],'c':[d/'cutc.exe'],'rs':[d/'cutrs.exe'],'go':[d/'cutgo.exe'],
     'java':[jdk/'java.exe','-XX:+UseSerialGC','-XX:TieredStopAtLevel=1','-cp',d,'Cut'],
     'node':['node',d/'cut.js'],'python':[sys.executable,d/'cut.py']}
with (here/'language2.csv').open('x',newline='')as f:
    w=csv.writer(f);w.writerow('name seed rounds wall_ms cpu_ms code score'.split())
    for seed in [199,5011,17933]:
        for n in (4096,262144):
            expected=None
            models=list(cfg)
            random.Random(1241+seed).shuffle(models)
            for tag in models:
                if n>4096 and tag=='python':continue
                t=time.perf_counter()
                with sp.Popen([*cfg[tag],str(seed),str(n)],cwd=d,stdout=sp.PIPE)as p:
                    out=p.communicate(timeout=28)[0].decode().strip()
                    wall=time.perf_counter()-t
                    assert p.returncode==0
                    used=cpu(p)
                if expected is None:expected=out
                assert out==expected
                w.writerow([tag,seed,n,wall*1000,used,*out.split()]);f.flush()
                print(tag,n,round(wall*1000),round(used),flush=True)

