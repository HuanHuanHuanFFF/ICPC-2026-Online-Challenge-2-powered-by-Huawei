import sys,os,ctypes,subprocess as sp
from pathlib import Path
root=Path('build/cf2291')
dst=root/'soft13'
for k in ('TMP','TEMP','TMPDIR'):os.environ[k]=str(dst.resolve())
if os.name=='nt':
    kernel=ctypes.windll.kernel32
    handle=ctypes.c_void_p(-1)
    mask=ctypes.c_size_t();sysmask=ctypes.c_size_t()
    assert kernel.GetProcessAffinityMask(handle,ctypes.byref(mask),ctypes.byref(sysmask))
    bits=[1<<i for i in range(64) if mask.value>>i & 1]
    assert kernel.SetProcessAffinityMask(handle,ctypes.c_size_t(bits[min(4,len(bits)-1)]))
exe=dst/'paired.exe'
sp.check_call(['g++','-O2','-std=c++23','-DAUDIT','research/experiments/soft13/paired.cpp','-o',str(exe)])
with (dst/'paired.tsv').open('w') as log:
    print('case\ttrials\tcollision_instances\trepeated_cols\ton_better\toff_better\toff_hits\toff_gain\ton_hits\ton_gain\tconf_hits\tconf_gain',file=log)
    sums=[0]*11
    for group in '01':
        for file in sorted(root.glob('bench'+group+'-*.in')):
            with file.open('rb') as f:
                fields=sp.check_output([str(exe),str(dst/('pref_'+file.stem+'.out')),sys.argv[1]],text=True,stdin=f).strip()
            sums=[s+float(x) for s,x in zip(sums,fields.split())]
            print(file.stem,fields,sep='\t',file=log,flush=True)
print(sums)
