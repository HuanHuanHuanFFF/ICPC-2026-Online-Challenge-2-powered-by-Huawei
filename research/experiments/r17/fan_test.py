"""Verify 5 Q7 witnesses on both precursors and the new solver, plus all earlier Q3/Q5 cases on the latter."""
import sys,time,json,shutil,ctypes,subprocess as sp
from pathlib import Path
if 'child' in sys.argv:
    assert ctypes.windll.kernel32.SetProcessAffinityMask(ctypes.c_void_p(-1),0x3000)
    import native_score
    w=Path.cwd();files=sorted(w.glob('*.in'))
    for name in ('base','shared','fan'):
        sp.run(['g++','-std=gnu++23','-O2',name+'.cpp','-o',name+'.exe'],check=True)
    engine=native_score.NativeScore(w,files,'full',scorer=w/'score.exe')
    for x in files:
        for name in (('fan','base','shared') if x.name.startswith('gate') else ('fan',)):
            dest=w/(name+x.stem+'.out')
            rec=engine._run(w/(name+'.exe'),x,dest,5.)
            print(json.dumps(dict(method=name,**rec)),flush=True)
    sys.exit()
from prepare import a,r,d,source,sha
sys.path.insert(0,str(r.parent/'r15'))
from box import launch,wait
def prep(w):
    shutil.copyfile(__file__,w/'fan_test.py')
    shutil.copyfile(r.parent/'score.exe',w/'score.exe')
    for name,x in [('base',source('166.1')),('shared',source('166.2')),('fan',r/'main/FanIn166.cpp')]:
        shutil.copyfile(x,w/(name+'.cpp'))
        assert sha(w/(name+'.cpp'))==sha(x)
    for f in [*(r/'main/q7').glob('gate*.in'),*(r/'main').glob('q[35]*.in')]:shutil.copyfile(f,w/f.name)
lab=sys.argv[1]
i,o,p=launch(lab,['fan_test.py','child'],prep)
with (a/(lab+'.jsonl')).open('x') as fh:
    for line in o:
        z=json.loads(line);x=d/lab/z['case']
        rows=x.read_text().splitlines()
        n,length,B=map(int,rows[0].split())
        order=list(map(int,(x.with_name(z['method']+x.stem+'.out')).read_bytes().split()))
        assert sorted(order)==list(range(1,n+1))
        pos=[0]*(n+1)
        cost=0
        for j,k in enumerate(order,1):
            pos[k]=j;_,out,pin,pout=rows[k].split()
            l,h=map(int,rows[-n+k-1].split())
            assert l<=j<=h
            cost+=length*int(pin)+int(out)*int(pout)
            length+=int(out)
        for e in rows[3*n+2:-n]:
            u,v=map(int,e.split());assert pos[u]<pos[v]
        assert (cost<=B)==(z['status']=='valid')
        z.update(cost=cost,budget=B,excess=cost-B)
        print(json.dumps(z),file=fh,flush=True)
# The process handle is intentionally named separately from input fields.
assert wait(p)==0
