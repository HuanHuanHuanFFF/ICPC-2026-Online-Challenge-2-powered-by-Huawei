"""Replay independently reviewed budget witnesses on the real scorer, default deadline."""
import sys,ctypes,subprocess as sp, json,shutil,hashlib
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    for f in ['base','reserve']:
        sp.run(['g++','-O2','-std=gnu++23',f+'.cpp','-o',f+'.exe'],check=True)
    for j,x in enumerate(sorted(Path('.').glob('*.in'))):
        for f in (['base','reserve'] if j%2 else ['reserve','base']):
            dest=x.stem+f+'.out'
            with x.open('rb') as i,open(dest,'wb') as o:sp.run(['./'+f+'.exe'],stdin=i,stdout=o,check=True,timeout=8)
            out=sp.check_output(['./score.exe',str(x),dest],text=True)
            assert 'valid: yes' in out
            print(json.dumps(dict(case=x.name,version=f,score=float(out.split('points:')[1]),out=Path(dest).read_text().strip())),flush=True)
    sys.exit()
from prepare import a,r,d,sha,source
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def prep(w):
    shutil.copyfile(source('166'),w/'base.cpp')
    shutil.copyfile(r/'main/Reserve166.cpp',w/'reserve.cpp')
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
    shutil.copyfile(__file__,w/'reserve.py')
    for x in (r/'main').glob('q3*.in'):shutil.copyfile(x,w/x.name)
i,o,p=launch(sys.argv[1],['reserve.py','child'],prep)
for line in o:
    x=json.loads(line)
    print(x['case'],x['version'],x['score'],flush=True)
    with (a/'reserve166.jsonl').open('a') as g:print(json.dumps(x),file=g)
assert wait(p)==0
