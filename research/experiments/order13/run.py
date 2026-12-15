import os,subprocess as sub,time,sys
from pathlib import Path
os.environ['OMP_NUM_THREADS']=os.environ['OPENBLAS_NUM_THREADS']='1'
base=Path('build/cf2291')
out=base/'order13'
out.mkdir(parents=True,exist_ok=True)
os.environ['TMP']=os.environ['TEMP']=str(out.resolve())
src=Path('research/experiments/order13')
def build(name,path,flags=()):
    sub.run(['g++','-march=native','-O3','-std=c++23',str(path),*flags,'-o',str(out/(name+'.exe'))],check=True)
def run(tag,exe,glob='bench[01]-*.in',args=[],rerun=False):
    (out/tag).mkdir(exist_ok=True)
    for f in sorted(base.glob(glob)):
        assert f.name.startswith(('bench0-','bench1-')) and f.suffix=='.in'
        dst=out/tag/(f.stem+'.out')
        if not rerun and dst.exists() and dst.stat().st_size>0:continue
        start=time.time()
        with f.open('rb') as g,dst.open('wb') as h:
            r=sub.run([str(out/(exe+'.exe'))]+[str(s).replace('%',f.stem) for s in args],stdin=g,stdout=h,stderr=sub.PIPE,check=True)
        print(tag,f.stem,'%.3f'%(time.time()-start),r.stderr.decode().strip(),flush=True)
        dst.with_suffix('.err').write_bytes(r.stderr)
if __name__=='__main__':
    if sys.argv[1]=='baseline':
        build('v7',Path('research/solvers/CF2291A-Direct-Budget-Astra-V7.cpp'))
        run('v7','v7')
    else:
        name,exe,pattern,*args=sys.argv[1:]
        if exe[0]=='+':
            exe=exe[1:]
            build(exe,src/(exe+'.cpp'))
        run(name,exe,pattern,args)
