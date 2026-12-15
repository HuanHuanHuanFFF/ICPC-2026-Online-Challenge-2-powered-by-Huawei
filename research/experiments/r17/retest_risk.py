"""Isolated timing rerun of a flagged development input without changing its threshold."""
import sys,ctypes,json,subprocess as sp,shutil
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    from native_score import NativeScore
    sp.run(['g++','-std=gnu++23','-O2','test.cpp','-o','solve.exe'],check=True)
    w=Path.cwd()
    f=next(w.glob('*.in'))
    m=NativeScore(w,[f],'full',scorer=w/'score.exe')
    for i in range(4):
        z=m._run(w/'solve.exe',f,w/('test'+str(i)+'.out'),5.0)
        print(json.dumps(z),flush=True)
    sys.exit()
from prepare import a,r,d,sha
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
label,who,job,file=sys.argv[1:]
src=d/('R17'+who)/'run'/job/'candidate.cpp'
def prep(w):
    shutil.copyfile(__file__,w/'retest.py')
    shutil.copyfile(src,w/'test.cpp')
    shutil.copyfile(r.parent/'rescue13'/file,w/file)
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
i,o,p=launch('R17'+label,['retest.py','child'],prep)
with (a/(label+'-replay.jsonl')).open('x') as g:
    for line in o:
        z=dict(json.loads(line),sha=sha(src));print(json.dumps(z),file=g,flush=True)
assert wait(p)==0
