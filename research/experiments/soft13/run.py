"""From repo root: python -B research/experiments/soft13/run.py base base 01
Single-core local runner. Each case gets its own process and a fresh .out and .err.
"""
import os,sys,ctypes,time,re,subprocess as sp
from pathlib import Path

src=Path('research/experiments/soft13')
data=Path('build/cf2291')
build=data/'soft13'
build.mkdir(exist_ok=True)
for k in ['TMP','TEMP','TMPDIR']:os.environ[k]=str(build.resolve())
if os.name=='nt':
    kernel=ctypes.windll.kernel32
    mask=ctypes.c_size_t(); sysmask=ctypes.c_size_t()
    handle=ctypes.c_void_p(-1)
    assert kernel.GetProcessAffinityMask(handle,ctypes.byref(mask),ctypes.byref(sysmask))
    bits=[1<<i for i in range(64) if mask.value>>i & 1]
    bit=bits[min(4,len(bits)-1)]
    assert kernel.SetProcessAffinityMask(handle,ctypes.c_size_t(bit))
else:os.sched_setaffinity(0,{min(os.sched_getaffinity(0))})

code,tag,ids,*families=sys.argv[1:]
for s in [code,tag]+families:assert re.fullmatch(r'[a-zA-Z0-9_]+',s)
assert ids in ('0','1','01','-')
if code=='base': cpp=Path('research/solvers/CF2291A-Legacy-Start-Unknown-V5.cpp')
elif code=='packed':
    from pack import pack
    cpp=pack()
else: cpp=src/'soft13.cpp'
exe=build/(code+'.exe')
deps=[cpp,Path('research/solvers/CF2291A-Legacy-Start-Unknown-V5.cpp')]
if code!='base':
    deps.extend(src.glob('*.h'))
    deps.extend(src.glob('*.inc'))
if not exe.exists() or exe.stat().st_mtime < max(x.stat().st_mtime for x in deps):
    flags=['-std=c++23','-O2']
    if code not in ('base','final','packed'):flags+=['-DLOCAL']
    if code=='check':flags+=['-DAUDIT']
    sp.check_call(['g++',*flags,str(cpp),'-o',str(exe)])
if ids=='-':sys.exit()
args=os.environ.get('PARAM','').split()
total=0
with (build/(tag+'.tsv')).open('w',encoding='utf-8') as log:
    print('input\tcode\tparams\tseconds\tvalid\tpoints\tcost\tbudget\tgain\trisk\tpeak_kib',file=log)
    for id in ids:
        for path in sorted(data.glob('bench'+id+'-*.in')):
            if families and path.stem.split('-')[1] not in families:continue
            prefix=build/(tag+'_'+path.stem)
            out=prefix.with_suffix('.out')
            with path.open('rb') as f, out.open('wb') as o,prefix.with_suffix('.err').open('wb') as e:
                t=time.perf_counter()
                cmd=[str(exe),*[s.replace('{}',path.stem) for s in args]]
                proc=sp.Popen(cmd,stdin=f,stdout=o,stderr=e)
                try:
                    rc=proc.wait(timeout=10)
                except sp.TimeoutExpired:
                    proc.kill()
                    proc.wait()
                    raise
                tm=time.perf_counter()-t
                if rc:raise sp.CalledProcessError(rc,cmd)
                peak='-'
                if os.name=='nt':
                    pm=(ctypes.c_size_t*9)()
                    size=ctypes.sizeof(pm)
                    pm[0]=size
                    if ctypes.windll.psapi.GetProcessMemoryInfo(ctypes.c_void_p(int(proc._handle)),ctypes.byref(pm),size):
                        peak=int(pm[1]//1024)
            res=sp.run([str(data/'score.exe'),str(path),str(out)],text=True,capture_output=True)
            row=dict(line.split(': ',1) for line in res.stdout.strip().splitlines())
            score=float(row['points']);total+=score
            print(path.stem,code,' '.join(args),f'{tm:.4f}',row['valid'],row['points'],*row.get('cost','- / -').split(' / '),row.get('gain','-'),row.get('risk','-'),peak,sep='\t',file=log,flush=True)
            print(path.stem,f'{score:.7f}',f'{tm:.3f}',row.get('reason',''),flush=True)
print(tag,'TOTAL',f'{total:.8f}')
