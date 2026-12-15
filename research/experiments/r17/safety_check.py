"""Preserve official scorer diagnostics, including invalid entries, for all budget witnesses."""
import sys,ctypes,subprocess as sp,shutil,json,time
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    import native_score
    w=Path.cwd()
    names=['base','keep','safe']
    for name in names:
        sp.run(['g++','-O2','-std=gnu++23',name+'.cpp','-o',name+'.exe'],check=True)
    files=sorted(w.glob('q*.in'))
    engine=native_score.NativeScore(w,files,'full',scorer=w/'score.exe')
    for rep in range(3):
        for x in sorted(files,reverse=True):
            for name in names[rep:]+names[:rep]:
                if x.name.startswith('q3') and (rep or name!='safe'):continue
                out=w/(name+str(rep)+x.stem+'.out')
                z=engine._run(w/(name+'.exe'),x,out,5.)
                print(json.dumps(dict(rep=rep,name=name,**z)),flush=True)
    sys.exit()
from prepare import a,r,d,sha,source
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def prep(w):
    for name,x in [('base',source('166')),('keep',r/'main/KeepOnly.cpp'),('safe',r/'main/Safe166.cpp')]:
        shutil.copyfile(x,w/(name+'.cpp'))
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
    shutil.copyfile(__file__,w/'safety_check.py')
    for f in (r/'main').glob('q[35]*.in'):shutil.copyfile(f,w/f.name)
i,o,p=launch('R17Safety',['safety_check.py','child'],prep)
with (a/'safety.jsonl').open('x') as g:
    for line in o:print(json.dumps(json.loads(line)),file=g,flush=True)
assert wait(p)==0
