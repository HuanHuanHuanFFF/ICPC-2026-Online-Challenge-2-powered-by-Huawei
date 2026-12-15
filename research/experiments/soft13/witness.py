"""Run single-core exhaustive local-optimum checks using existing outputs only."""
import sys,os,ctypes,subprocess as sp,re
from pathlib import Path
root=Path('build/cf2291')
out=root/'soft13'
for name in ('TMP','TEMP','TMPDIR'):os.environ[name]=str(out.resolve())
if os.name=='nt':
    kernel=ctypes.windll.kernel32
    handle=ctypes.c_void_p(-1)
    mask=ctypes.c_size_t();sysmask=ctypes.c_size_t()
    assert kernel.GetProcessAffinityMask(handle,ctypes.byref(mask),ctypes.byref(sysmask))
    bits=[1<<i for i in range(64) if mask.value>>i & 1]
    assert kernel.SetProcessAffinityMask(handle,ctypes.c_size_t(bits[min(4,len(bits)-1)]))
src=Path('research/experiments/soft13/cert.cpp')
exe=out/'cert.exe'
if not exe.exists() or exe.stat().st_mtime<src.stat().st_mtime:
    sp.check_call(['g++','-O2','-std=c++23',str(src),'-o',str(exe)])
for req in sys.argv[1:]:
    a,b,c=req.split(':')
    assert re.fullmatch('bench[01]-[a-z]+',c)
    assert all(re.fullmatch('[a-z0-9_]+',tag) for tag in (a,b))
    with (root/(c+'.in')).open('rb') as f:
        res=sp.check_output([str(exe),str(out/f'{a}_{c}.out'),str(out/f'{b}_{c}.out')],stdin=f,text=True)
    (out/f'cert_{a}_{b}_{c}.txt').write_text(res)
    print(res)
