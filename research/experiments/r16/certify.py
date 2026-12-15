import ctypes,subprocess as sp,sys,csv,time
from prepare import r,d,a,sha
assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
exe=r/'main/verify3.exe'
sp.run(['g++','-std=gnu++23','-O3',a/'certify.cpp','-o',exe],check=True,timeout=100)
with (a/'ref/runs.csv').open() as f:
    [ref]=[x for x in csv.DictReader(f) if x['id']=='chains-0-21-5']
out=d/'R16Ref1/chains-0-21-5.out'
assert sha(out)==ref['output']
clock=time.time()
with (r.parent/'bench0-chains.in').open('rb') as inp,(a/'certificate.csv').open('xb') as dest:
    sp.run([exe,out],stdin=inp,stdout=dest,check=True,timeout=720)
with (a/'certificate.csv').open() as inp: rows=list(csv.DictReader(inp))
print(len(rows),sum(int(x['gap_zero']) for x in rows),sum(int(x['cells'])for x in rows),time.time()-clock)

